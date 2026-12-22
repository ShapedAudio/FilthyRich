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

  return { params.begin(), params.end() };
}

void FilthyRichAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
  juce::ignoreUnused (samplesPerBlock);

  const double rampSeconds = 0.02;
  inputGainSmoothed.reset  (sampleRate, rampSeconds);
  driveSmoothed.reset      (sampleRate, rampSeconds);
  mixSmoothed.reset        (sampleRate, rampSeconds);
  outputGainSmoothed.reset (sampleRate, rampSeconds);

  inputGainSmoothed.setCurrentAndTargetValue  (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("input")->load()));
  driveSmoothed.setCurrentAndTargetValue      (apvts.getRawParameterValue ("drive")->load());
  mixSmoothed.setCurrentAndTargetValue        (apvts.getRawParameterValue ("mix")->load());
  outputGainSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load()));

  biasSmoothed.reset  (sampleRate, rampSeconds);
  shapeSmoothed.reset (sampleRate, rampSeconds);

  biasSmoothed.setCurrentAndTargetValue  (apvts.getRawParameterValue ("bias")->load());
  shapeSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("shape")->load());

  dcCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * 20.0f / static_cast<float> (sampleRate));
  dcPrevIn[0]  = dcPrevIn[1]  = 0.0f;
  dcPrevOut[0] = dcPrevOut[1] = 0.0f;

  currentSampleRate = static_cast<float> (sampleRate);

  tubeSmoothed.reset (sampleRate, rampSeconds);
  toneSmoothed.reset (sampleRate, rampSeconds);

  tubeSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("tube")->load());
  toneSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("tone")->load());

  toneState[0] = toneState[1] = 0.0f;

  matchGainSmoothed.reset (sampleRate, 0.05);
  matchGainSmoothed.setCurrentAndTargetValue (1.0f);

  envCoeff = std::exp (-1.0f / (0.15f * static_cast<float> (sampleRate)));
  inEnv  = 0.0f;
  outEnv = 0.0f;

  dryScopeBuffer.fill (0.0f);
  wetScopeBuffer.fill (0.0f);
  scopeWritePos.store (0, std::memory_order_relaxed);
  inputMeterRms.store (0.0f, std::memory_order_relaxed);
  outputMeterRms.store (0.0f, std::memory_order_relaxed);
  tubeGlowLevel.store (0.0f, std::memory_order_relaxed);
}

void FilthyRichAudioProcessor::releaseResources() {}

bool FilthyRichAudioProcessor::isBusesLayoutSupported(
    const BusesLayout &layouts) const {
  const auto out = layouts.getMainOutputChannelSet();
  if (out != juce::AudioChannelSet::mono() &&
      out != juce::AudioChannelSet::stereo())
    return false;

  return layouts.getMainInputChannelSet() == out;
}

void FilthyRichAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
  juce::ignoreUnused (midiMessages);
  juce::ScopedNoDenormals noDenormals;

  biasSmoothed.setTargetValue  (apvts.getRawParameterValue ("bias")->load());
  shapeSmoothed.setTargetValue (apvts.getRawParameterValue ("shape")->load());
  tubeSmoothed.setTargetValue (apvts.getRawParameterValue ("tube")->load());
  toneSmoothed.setTargetValue (apvts.getRawParameterValue ("tone")->load());

  for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
    buffer.clear (ch, 0, buffer.getNumSamples());

  inputGainSmoothed.setTargetValue  (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("input")->load()));
  driveSmoothed.setTargetValue      (apvts.getRawParameterValue ("drive")->load());
  mixSmoothed.setTargetValue        (apvts.getRawParameterValue ("mix")->load());
  outputGainSmoothed.setTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load()));

  const bool gainMatchOn = apvts.getRawParameterValue ("gainMatch")->load() > 0.5f;

  const int numChannels = buffer.getNumChannels();
  const int numSamples  = buffer.getNumSamples();

  float blockInSq = 0.0f;
  float blockOutSq = 0.0f;

  for (int sample = 0; sample < numSamples; ++sample)
  {
    const float inputGain  = inputGainSmoothed.getNextValue();
    const float drive      = driveSmoothed.getNextValue();
    const float mix        = mixSmoothed.getNextValue();
    const float outputGain = outputGainSmoothed.getNextValue();
    const float bias  = biasSmoothed.getNextValue();
    const float shape = shapeSmoothed.getNextValue();
    const float tube = tubeSmoothed.getNextValue();
    const float tone = toneSmoothed.getNextValue();
    const float cutoffHz  = 400.0f * std::pow (45.0f, tone);
    const float toneCoeff = std::exp (-2.0f * juce::MathConstants<float>::pi * cutoffHz / currentSampleRate);

    float drySumSq = 0.0f;
    float wetSumSq = 0.0f;
    float dryFirst = 0.0f;

    for (int ch = 0; ch < numChannels; ++ch)
    {
      float* channelData = buffer.getWritePointer (ch);
      const float dry = channelData[sample] * inputGain;
      if (ch == 0)
        dryFirst = dry;
      const float driven = dry * drive + bias;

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
      wet = wet * (1.0f - tube) + stage2 * tube;

      if (ch < 2)
      {
        toneState[ch] = wet * (1.0f - toneCoeff) + toneState[ch] * toneCoeff;
        wet = toneState[ch];
      }

      const float blended = dry * (1.0f - mix) + wet * mix;
      drySumSq += dry * dry;
      wetSumSq += blended * blended;

      channelData[sample] = blended;
    }

    const float invCh = 1.0f / static_cast<float> (juce::jmax (1, numChannels));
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
      float& s = buffer.getWritePointer (ch)[sample];
      s *= finalGain;
      outSumSq += s * s;
    }

    const int wp = scopeWritePos.load (std::memory_order_relaxed);
    dryScopeBuffer[static_cast<size_t> (wp)] = dryFirst;
    wetScopeBuffer[static_cast<size_t> (wp)] = numChannels > 0 ? buffer.getReadPointer (0)[sample] : 0.0f;
    scopeWritePos.store ((wp + 1) % scopeSize, std::memory_order_relaxed);

    blockInSq += drySumSq * invCh;
    blockOutSq += outSumSq * invCh;
  }

  if (numSamples > 0)
  {
    const float inRms  = std::sqrt (blockInSq / static_cast<float> (numSamples));
    const float outRms = std::sqrt (blockOutSq / static_cast<float> (numSamples));
    inputMeterRms.store (inRms, std::memory_order_relaxed);
    outputMeterRms.store (outRms, std::memory_order_relaxed);

    const float driveNorm = (apvts.getRawParameterValue ("drive")->load() - 1.0f) / 19.0f;
    const float tubeNorm  = apvts.getRawParameterValue ("tube")->load();
    const float levelNorm = juce::jlimit (0.0f, 1.0f, inRms * 2.2f);
    const float glow = juce::jlimit (0.0f, 1.0f, 0.22f + 0.38f * driveNorm + 0.22f * tubeNorm + 0.32f * levelNorm);
    tubeGlowLevel.store (glow, std::memory_order_relaxed);
  }
}

void FilthyRichAudioProcessor::copyScopeData (float* dryDest, float* wetDest, int numPoints) const
{
  const int count = juce::jlimit (0, scopeSize, numPoints);
  const int wp = scopeWritePos.load (std::memory_order_relaxed);
  const int start = (wp - count + scopeSize) % scopeSize;

  for (int i = 0; i < count; ++i)
  {
    const int idx = (start + i) % scopeSize;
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