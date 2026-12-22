#pragma once
#include <array>
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class FilthyRichAudioProcessor : public juce::AudioProcessor {
public:
  static constexpr int scopeSize = 512;
  static constexpr int scopeBufferSize = scopeSize * 2;

  FilthyRichAudioProcessor();
  ~FilthyRichAudioProcessor() override = default;

  void prepareToPlay(double sampleRate, int samplesPerBlock) override;
  void releaseResources() override;
  bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
  void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

  juce::AudioProcessorEditor *createEditor() override;
  bool hasEditor() const override { return true; }

  const juce::String getName() const override { return JucePlugin_Name; }
  bool acceptsMidi() const override { return false; }
  bool producesMidi() const override { return false; }
  bool isMidiEffect() const override { return false; }
  double getTailLengthSeconds() const override { return 0.0; }

  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int) override { return {}; }
  void changeProgramName(int, const juce::String &) override {}

  juce::AudioProcessorValueTreeState apvts;

  void getStateInformation (juce::MemoryBlock& destData) override;
  void setStateInformation (const void* data, int sizeInBytes) override;

  void copyScopeData (float* dryDest, float* wetDest, int numPoints) const;
  float getInputMeterRms() const noexcept { return inputMeterRms.load (std::memory_order_relaxed); }
  float getOutputMeterRms() const noexcept { return outputMeterRms.load (std::memory_order_relaxed); }
  float getTubeGlow() const noexcept { return tubeGlowLevel.load (std::memory_order_relaxed); }
  float computeTransferSample (float x) const noexcept;
  int getActiveOversamplingFactor() const noexcept;
  double getCurrentSampleRateHz() const noexcept { return static_cast<double> (currentSampleRate); }
  void copyFftWindow (float* dryDest, float* wetDest, int numPoints) const;

private:
  float processNonlinearSample (float x, float drive, float bias, float shape, float tube, int ch) noexcept;
  void updateOversamplingLatency (int modeIndex) noexcept;

  juce::SmoothedValue<float> inputGainSmoothed;
  juce::SmoothedValue<float> driveSmoothed;
  juce::SmoothedValue<float> mixSmoothed;
  juce::SmoothedValue<float> outputGainSmoothed;
  juce::SmoothedValue<float> biasSmoothed;
  juce::SmoothedValue<float> shapeSmoothed;
  juce::SmoothedValue<float> tubeSmoothed;
  juce::SmoothedValue<float> toneSmoothed;
  juce::SmoothedValue<float> matchGainSmoothed;
  juce::SmoothedValue<float> powerSmoothed;
  juce::SmoothedValue<float> cleanSubSmoothed;

  float dcPrevIn[2]  = { 0.0f, 0.0f };
  float dcPrevOut[2] = { 0.0f, 0.0f };
  float dcCoeff      = 0.995f;
  float toneState[2] = { 0.0f, 0.0f };
  juce::dsp::LinkwitzRileyFilter<float> subCrossover;
  float currentSampleRate = 44100.0f;

  float inEnv    = 0.0f;
  float outEnv   = 0.0f;
  float envCoeff = 0.999f;

  juce::dsp::Oversampling<float> oversampler2x { 2, 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true };
  juce::dsp::Oversampling<float> oversampler4x { 2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true };
  int lastOversamplingMode = 1;
  int preparedBlockSize = 512;

  juce::AudioBuffer<float> dryInputBuffer;
  juce::AudioBuffer<float> dryPreBypassBuffer;
  juce::AudioBuffer<float> subLowBuffer;

  std::array<float, scopeBufferSize> dryScopeBuffer {};
  std::array<float, scopeBufferSize> wetScopeBuffer {};
  std::atomic<int> scopeWritePos { 0 };
  std::atomic<float> inputMeterRms { 0.0f };
  std::atomic<float> outputMeterRms { 0.0f };
  std::atomic<float> tubeGlowLevel { 0.0f };

  static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FilthyRichAudioProcessor)
};
