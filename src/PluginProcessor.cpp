#include <cmath>
#include "PluginProcessor.h"
#include "PluginEditor.h"

FilthyRichAudioProcessor::FilthyRichAudioProcessor()
    : AudioProcessor(
          BusesProperties()
              .withInput("Input", juce::AudioChannelSet::stereo(), true)
              .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
              apvts (*this, nullptr, "Parameters", createParameterLayout())
{}

juce::AudioProcessorValueTreeState::ParameterLayout FilthyRichAudioProcessor::createParameterLayout()
{
  std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "input", "Input",
      juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "drive", "Drive",
      juce::NormalisableRange<float> (1.0f, 20.0f, 0.01f), 4.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "mix", "Mix",
      juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 1.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "output", "Output",
      juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f), 0.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "shape", "Shape / Fold",
      juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "bias", "Bias",
      juce::NormalisableRange<float> (-0.5f, 0.5f, 0.001f), 0.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "tube", "Tube / Stage",
      juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.0f));

  params.push_back (std::make_unique<juce::AudioParameterFloat> (
      "tone", "Tone",
      juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 1.0f));

  params.push_back (std::make_unique<juce::AudioParameterBool> (
      "gainMatch", "Gain Match", false));

  params.push_back (std::make_unique<juce::AudioParameterBool> (
      "power", "Power", true));

  params.push_back (std::make_unique<juce::AudioParameterChoice> (
      "oversampling", "Oversampling",
      juce::StringArray { "1x", "2x", "4x" }, 1));

  params.push_back (std::make_unique<juce::AudioParameterBool> (
      "cleanSub", "Clean Sub", false));

  return { params.begin(), params.end() };
}

void FilthyRichAudioProcessor::updateOversamplingLatency (int modeIndex) noexcept
{
  if (modeIndex == 1)
    setLatencySamples (static_cast<int> (std::round (oversampler2x.getLatencyInSamples())));
  else if (modeIndex == 2)
    setLatencySamples (static_cast<int> (std::round (oversampler4x.getLatencyInSamples())));
  else
    setLatencySamples (0);
}

int FilthyRichAudioProcessor::getActiveOversamplingFactor() const noexcept
{
  const int mode = static_cast<int> (std::round (apvts.getRawParameterValue ("oversampling")->load()));
  if (mode == 2)
    return 4;
  if (mode == 1)
    return 2;
  return 1;
}

void FilthyRichAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
  currentSampleRate = static_cast<float> (sampleRate);

  const double rampSeconds = 0.02;
  inputGainSmoothed.reset  (sampleRate, rampSeconds);
  driveSmoothed.reset      (sampleRate, rampSeconds);
  mixSmoothed.reset        (sampleRate, rampSeconds);
  outputGainSmoothed.reset (sampleRate, rampSeconds);
  biasSmoothed.reset       (sampleRate, rampSeconds);
  shapeSmoothed.reset      (sampleRate, rampSeconds);
  tubeSmoothed.reset       (sampleRate, rampSeconds);
  toneSmoothed.reset       (sampleRate, rampSeconds);
  matchGainSmoothed.reset  (sampleRate, 0.05);
  powerSmoothed.reset      (sampleRate, 0.015);
  cleanSubSmoothed.reset   (sampleRate, 0.015);

  inputGainSmoothed.setCurrentAndTargetValue  (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("input")->load()));
  driveSmoothed.setCurrentAndTargetValue      (apvts.getRawParameterValue ("drive")->load());
  mixSmoothed.setCurrentAndTargetValue        (apvts.getRawParameterValue ("mix")->load());
  outputGainSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load()));
  biasSmoothed.setCurrentAndTargetValue       (apvts.getRawParameterValue ("bias")->load());
  shapeSmoothed.setCurrentAndTargetValue      (apvts.getRawParameterValue ("shape")->load());
  tubeSmoothed.setCurrentAndTargetValue       (apvts.getRawParameterValue ("tube")->load());
  toneSmoothed.setCurrentAndTargetValue       (apvts.getRawParameterValue ("tone")->load());
  matchGainSmoothed.setCurrentAndTargetValue  (1.0f);
  powerSmoothed.setCurrentAndTargetValue      (apvts.getRawParameterValue ("power")->load() > 0.5f ? 1.0f : 0.0f);
  cleanSubSmoothed.setCurrentAndTargetValue   (apvts.getRawParameterValue ("cleanSub")->load() > 0.5f ? 1.0f : 0.0f);

  const int maxBlock = juce::jmax (1, samplesPerBlock);
  preparedBlockSize = maxBlock;
  oversampler2x.initProcessing (static_cast<size_t> (maxBlock));
  oversampler4x.initProcessing (static_cast<size_t> (maxBlock));
  oversampler2x.reset();
  oversampler4x.reset();

  lastOversamplingMode = static_cast<int> (std::round (apvts.getRawParameterValue ("oversampling")->load()));
  updateOversamplingLatency (lastOversamplingMode);

  const float activeFactor = static_cast<float> (lastOversamplingMode == 2 ? 4 : (lastOversamplingMode == 1 ? 2 : 1));
  dcCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * 20.0f / (currentSampleRate * activeFactor));
  dcPrevIn[0]  = dcPrevIn[1]  = 0.0f;
  dcPrevOut[0] = dcPrevOut[1] = 0.0f;
  toneState[0] = toneState[1] = 0.0f;
  juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (maxBlock), 2 };
  subCrossover.prepare (spec);
  subCrossover.setType (juce::dsp::LinkwitzRileyFilterType::lowpass);
  subCrossover.setCutoffFrequency (120.0f);
  subCrossover.reset();

  envCoeff = std::exp (-1.0f / (0.15f * currentSampleRate));
  inEnv  = 0.0f;
  outEnv = 0.0f;

  dryInputBuffer.setSize (2, maxBlock, false, true, true);
  dryPreBypassBuffer.setSize (2, maxBlock, false, true, true);
  subLowBuffer.setSize (2, maxBlock, false, true, true);

  dryScopeBuffer.fill (0.0f);
  wetScopeBuffer.fill (0.0f);
  scopeWritePos.store (0, std::memory_order_relaxed);
  inputMeterRms.store (0.0f, std::memory_order_relaxed);
  outputMeterRms.store (0.0f, std::memory_order_relaxed);
  tubeGlowLevel.store (0.0f, std::memory_order_relaxed);
}

void FilthyRichAudioProcessor::releaseResources()
{
  oversampler2x.reset();
  oversampler4x.reset();
}

bool FilthyRichAudioProcessor::isBusesLayoutSupported(
    const BusesLayout &layouts) const {
  const auto out = layouts.getMainOutputChannelSet();
  if (out != juce::AudioChannelSet::mono() &&
      out != juce::AudioChannelSet::stereo())
    return false;

  return layouts.getMainInputChannelSet() == out;
}

float FilthyRichAudioProcessor::processNonlinearSample (float x, float drive, float bias,
                                                        float shape, float tube, int ch) noexcept
{
  const float driven = x * drive + bias;

  const float softClip = std::tanh (driven);
  const float hardClip = juce::jlimit (-1.0f, 1.0f, driven);
  const float waveFold = std::sin (driven * juce::MathConstants<float>::halfPi);

  float shaped = 0.0f;
  if (shape <= 0.5f)
  {
    const float t = shape * 2.0f;
    shaped = softClip * (1.0f - t) + hardClip * t;
  }
  else
  {
    const float t = (shape - 0.5f) * 2.0f;
    shaped = hardClip * (1.0f - t) + waveFold * t;
  }

  float wet = shaped;
  if (ch < 2)
  {
    wet = shaped - dcPrevIn[ch] + dcCoeff * dcPrevOut[ch];
    dcPrevIn[ch]  = shaped;
    dcPrevOut[ch] = wet;
  }

  const float stage2In = wet * (1.0f + tube * 2.5f);
  const float stage2   = std::tanh (stage2In + 0.15f * tube * stage2In * stage2In);
  return wet * (1.0f - tube) + stage2 * tube;
}

void FilthyRichAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
  juce::ignoreUnused (midiMessages);
  juce::ScopedNoDenormals noDenormals;

  for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
    buffer.clear (ch, 0, buffer.getNumSamples());

  const int numChannels = buffer.getNumChannels();
  const int numSamples  = buffer.getNumSamples();
  if (numChannels <= 0 || numSamples <= 0)
    return;

  if (dryInputBuffer.getNumChannels() < numChannels || dryInputBuffer.getNumSamples() < numSamples)
  {
    dryInputBuffer.setSize (numChannels, numSamples, false, false, true);
    dryPreBypassBuffer.setSize (numChannels, numSamples, false, false, true);
    subLowBuffer.setSize (numChannels, numSamples, false, false, true);
  }

  for (int ch = 0; ch < numChannels; ++ch)
    dryPreBypassBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);

  const int osMode = static_cast<int> (std::round (apvts.getRawParameterValue ("oversampling")->load()));
  if (osMode != lastOversamplingMode)
  {
    lastOversamplingMode = osMode;
    oversampler2x.reset();
    oversampler4x.reset();
    updateOversamplingLatency (osMode);
    const float activeFactor = static_cast<float> (osMode == 2 ? 4 : (osMode == 1 ? 2 : 1));
    dcCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * 20.0f / (currentSampleRate * activeFactor));
  }

  inputGainSmoothed.setTargetValue  (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("input")->load()));
  driveSmoothed.setTargetValue      (apvts.getRawParameterValue ("drive")->load());
  mixSmoothed.setTargetValue        (apvts.getRawParameterValue ("mix")->load());
  outputGainSmoothed.setTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load()));
  biasSmoothed.setTargetValue       (apvts.getRawParameterValue ("bias")->load());
  shapeSmoothed.setTargetValue      (apvts.getRawParameterValue ("shape")->load());
  tubeSmoothed.setTargetValue       (apvts.getRawParameterValue ("tube")->load());
  toneSmoothed.setTargetValue       (apvts.getRawParameterValue ("tone")->load());
  powerSmoothed.setTargetValue      (apvts.getRawParameterValue ("power")->load() > 0.5f ? 1.0f : 0.0f);

  const bool gainMatchOn = apvts.getRawParameterValue ("gainMatch")->load() > 0.5f;
  cleanSubSmoothed.setTargetValue (apvts.getRawParameterValue ("cleanSub")->load() > 0.5f ? 1.0f : 0.0f);

  for (int s = 0; s < numSamples; ++s)
  {
    const float inGain = inputGainSmoothed.getNextValue();
    const float subBlend = cleanSubSmoothed.getNextValue();
    for (int ch = 0; ch < numChannels; ++ch)
    {
      const float dry = buffer.getReadPointer (ch)[s] * inGain;
      dryInputBuffer.getWritePointer (ch)[s] = dry;

      float low = 0.0f;
      float high = dry;
      if (ch < 2)
        subCrossover.processSample (ch, dry, low, high);
      subLowBuffer.getWritePointer (ch)[s] = low * subBlend;

      buffer.getWritePointer (ch)[s] = dry * (1.0f - subBlend) + high * subBlend;
    }
  }

  const float startDrive = driveSmoothed.getCurrentValue();
  const float startBias  = biasSmoothed.getCurrentValue();
  const float startShape = shapeSmoothed.getCurrentValue();
  const float startTube  = tubeSmoothed.getCurrentValue();

  const float endDrive = driveSmoothed.skip (numSamples);
  const float endBias  = biasSmoothed.skip (numSamples);
  const float endShape = shapeSmoothed.skip (numSamples);
  const float endTube  = tubeSmoothed.skip (numSamples);

  auto runNonlinearBlock = [&] (juce::dsp::AudioBlock<float>& block)
  {
    const size_t totalSamples = block.getNumSamples();
    const size_t totalCh = block.getNumChannels();
    const float invTotal = totalSamples > 1 ? 1.0f / static_cast<float> (totalSamples - 1) : 0.0f;

    for (size_t s = 0; s < totalSamples; ++s)
    {
      const float frac = static_cast<float> (s) * invTotal;
      const float drive = startDrive + (endDrive - startDrive) * frac;
      const float bias  = startBias  + (endBias  - startBias)  * frac;
      const float shape = startShape + (endShape - startShape) * frac;
      const float tube  = startTube  + (endTube  - startTube)  * frac;

      for (size_t ch = 0; ch < totalCh; ++ch)
      {
        float& sample = block.getChannelPointer (ch)[s];
        sample = processNonlinearSample (sample, drive, bias, shape, tube, static_cast<int> (ch));
      }
    }
  };

  juce::dsp::AudioBlock<float> mainBlock (buffer);
  const int chunkSize = juce::jmax (1, preparedBlockSize);
  for (int offset = 0; offset < numSamples; offset += chunkSize)
  {
    const int thisChunk = juce::jmin (chunkSize, numSamples - offset);
    auto subBlock = mainBlock.getSubBlock (static_cast<size_t> (offset), static_cast<size_t> (thisChunk));
    if (osMode == 1 && numChannels <= 2)
    {
      auto osBlock = oversampler2x.processSamplesUp (subBlock);
      runNonlinearBlock (osBlock);
      oversampler2x.processSamplesDown (subBlock);
    }
    else if (osMode == 2 && numChannels <= 2)
    {
      auto osBlock = oversampler4x.processSamplesUp (subBlock);
      runNonlinearBlock (osBlock);
      oversampler4x.processSamplesDown (subBlock);
    }
    else
    {
      runNonlinearBlock (subBlock);
    }
  }

  float blockInSq = 0.0f;
  float blockOutSq = 0.0f;
  const float invCh = 1.0f / static_cast<float> (juce::jmax (1, numChannels));

  for (int s = 0; s < numSamples; ++s)
  {
    const float mix        = mixSmoothed.getNextValue();
    const float outputGain = outputGainSmoothed.getNextValue();
    const float tone       = toneSmoothed.getNextValue();
    const float power      = powerSmoothed.getNextValue();
    const float cutoffHz   = 400.0f * std::pow (45.0f, tone);
    const float toneCoeff  = std::exp (-2.0f * juce::MathConstants<float>::pi * cutoffHz / currentSampleRate);

    float drySumSq = 0.0f;
    float wetSumSq = 0.0f;

    for (int ch = 0; ch < numChannels; ++ch)
    {
      const float dry = dryInputBuffer.getReadPointer (ch)[s];
      float wet = buffer.getReadPointer (ch)[s];

      if (ch < 2)
      {
        toneState[ch] = wet * (1.0f - toneCoeff) + toneState[ch] * toneCoeff;
        wet = toneState[ch];
      }

      wet += subLowBuffer.getReadPointer (ch)[s];

      const float blended = dry * (1.0f - mix) + wet * mix;
      drySumSq += dry * dry;
      wetSumSq += blended * blended;
      buffer.getWritePointer (ch)[s] = blended;
    }

    inEnv  = envCoeff * inEnv  + (1.0f - envCoeff) * (drySumSq * invCh);
    outEnv = envCoeff * outEnv + (1.0f - envCoeff) * (wetSumSq * invCh);

    float targetMatch = 1.0f;
    if (gainMatchOn && outEnv > 1e-6f && inEnv > 1e-6f)
      targetMatch = juce::jlimit (0.1f, 4.0f, std::sqrt (inEnv / outEnv));

    matchGainSmoothed.setTargetValue (targetMatch);
    const float finalGain = matchGainSmoothed.getNextValue() * outputGain;

    float outSumSq = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
    {
      const float bypassSample = dryPreBypassBuffer.getReadPointer (ch)[s];
      float& outSample = buffer.getWritePointer (ch)[s];
      const float processed = outSample * finalGain;
      outSample = bypassSample * (1.0f - power) + processed * power;
      outSumSq += outSample * outSample;
    }

    const int wp = scopeWritePos.load (std::memory_order_relaxed);
    dryScopeBuffer[static_cast<size_t> (wp)] = dryInputBuffer.getReadPointer (0)[s];
    wetScopeBuffer[static_cast<size_t> (wp)] = buffer.getReadPointer (0)[s];
    scopeWritePos.store ((wp + 1) % scopeBufferSize, std::memory_order_relaxed);

    blockInSq += drySumSq * invCh;
    blockOutSq += outSumSq * invCh;
  }

  const float inRms  = std::sqrt (blockInSq / static_cast<float> (numSamples));
  const float outRms = std::sqrt (blockOutSq / static_cast<float> (numSamples));
  inputMeterRms.store (inRms, std::memory_order_relaxed);
  outputMeterRms.store (outRms, std::memory_order_relaxed);

  const bool powered = apvts.getRawParameterValue ("power")->load() > 0.5f;
  const float driveNorm = (apvts.getRawParameterValue ("drive")->load() - 1.0f) / 19.0f;
  const float tubeNorm  = apvts.getRawParameterValue ("tube")->load();
  const float levelNorm = juce::jlimit (0.0f, 1.0f, inRms * 2.2f);
  const float glow = powered
      ? juce::jlimit (0.0f, 1.0f, 0.22f + 0.38f * driveNorm + 0.22f * tubeNorm + 0.32f * levelNorm)
      : 0.04f;
  tubeGlowLevel.store (glow, std::memory_order_relaxed);
}

void FilthyRichAudioProcessor::copyScopeData (float* dryDest, float* wetDest, int numPoints) const
{
  const int count = juce::jlimit (0, scopeSize, numPoints);
  const int wp = scopeWritePos.load (std::memory_order_relaxed);

  int start = (wp - count + scopeBufferSize) % scopeBufferSize;

  const int maxSearch = scopeBufferSize - count - 1;
  for (int offset = 0; offset < maxSearch; ++offset)
  {
    const int idxCurr = (wp - count - offset + scopeBufferSize) % scopeBufferSize;
    const int idxPrev = (idxCurr - 1 + scopeBufferSize) % scopeBufferSize;
    const float prev = dryScopeBuffer[static_cast<size_t> (idxPrev)];
    const float curr = dryScopeBuffer[static_cast<size_t> (idxCurr)];
    if (prev <= 0.0f && curr > 0.002f)
    {
      start = idxCurr;
      break;
    }
  }

  for (int i = 0; i < count; ++i)
  {
    const int idx = (start + i) % scopeBufferSize;
    dryDest[i] = dryScopeBuffer[static_cast<size_t> (idx)];
    wetDest[i] = wetScopeBuffer[static_cast<size_t> (idx)];
  }
}

void FilthyRichAudioProcessor::copyFftWindow (float* dryDest, float* wetDest, int numPoints) const
{
  const int count = juce::jlimit (0, scopeBufferSize, numPoints);
  const int wp = scopeWritePos.load (std::memory_order_relaxed);
  const int start = (wp - count + scopeBufferSize) % scopeBufferSize;

  for (int i = 0; i < count; ++i)
  {
    const int idx = (start + i) % scopeBufferSize;
    dryDest[i] = dryScopeBuffer[static_cast<size_t> (idx)];
    wetDest[i] = wetScopeBuffer[static_cast<size_t> (idx)];
  }
}

float FilthyRichAudioProcessor::computeTransferSample (float x) const noexcept
{
  const float drive = apvts.getRawParameterValue ("drive")->load();
  const float shape = apvts.getRawParameterValue ("shape")->load();
  const float bias  = apvts.getRawParameterValue ("bias")->load();
  const float tube  = apvts.getRawParameterValue ("tube")->load();
  const float mix   = apvts.getRawParameterValue ("mix")->load();

  const float driven = x * drive + bias;
  const float softClip = std::tanh (driven);
  const float hardClip = juce::jlimit (-1.0f, 1.0f, driven);
  const float waveFold = std::sin (driven * juce::MathConstants<float>::halfPi);

  float wet = 0.0f;
  if (shape <= 0.5f)
  {
    const float t = shape * 2.0f;
    wet = softClip * (1.0f - t) + hardClip * t;
  }
  else
  {
    const float t = (shape - 0.5f) * 2.0f;
    wet = hardClip * (1.0f - t) + waveFold * t;
  }

  const float stage2In = wet * (1.0f + tube * 2.5f);
  const float stage2   = std::tanh (stage2In + 0.15f * tube * stage2In * stage2In);
  wet = wet * (1.0f - tube) + stage2 * tube;

  return x * (1.0f - mix) + wet * mix;
}

juce::AudioProcessorEditor *FilthyRichAudioProcessor::createEditor() {
  return new FilthyRichAudioProcessorEditor(*this);
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter() {
  return new FilthyRichAudioProcessor();
}

void FilthyRichAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
  auto state = apvts.copyState();
  std::unique_ptr<juce::XmlElement> xml (state.createXml());
  copyXmlToBinary (*xml, destData);
}

void FilthyRichAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
  std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
  if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
    apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}
