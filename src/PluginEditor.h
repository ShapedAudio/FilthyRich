#pragma once
#include <array>
#include "PluginProcessor.h"

class FilthyRichLookAndFeel : public juce::LookAndFeel_V4
{
public:
    FilthyRichLookAndFeel() = default;

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawToggleButton (juce::Graphics& g,
                           juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted,
                           bool shouldDrawButtonAsDown) override;
};

class FilthyRichAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    static constexpr int fftOrder = 10;
    static constexpr int fftSize  = 1 << fftOrder;

    explicit FilthyRichAudioProcessorEditor (FilthyRichAudioProcessor&);
    ~FilthyRichAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    enum class MonitorMode { Wave, Curve, Spectrum };

    void timerCallback() override;
    void applyPreset (int index);
    void switchAbSlot (bool selectB);
    void updateSpectrumData();

    void drawWoodPanel (juce::Graphics& g, juce::Rectangle<float> area, bool isLeft) const;
    void drawChassisScrew (juce::Graphics& g, float cx, float cy, float radius) const;
    void drawBayFrame (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawTubeBay (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawVacuumTube (juce::Graphics& g, juce::Rectangle<float> area, float glow) const;
    void drawVuBay (juce::Graphics& g, juce::Rectangle<float> area, float needleNorm, float dbValue, const juce::String& title) const;
    void drawCrtBay (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawControlDeck (juce::Graphics& g, juce::Rectangle<float> area) const;
    void drawKnobMeta (juce::Graphics& g, const juce::Slider& slider, const juce::String& label, const juce::String& paramId) const;

    static float rmsToVuNormalized (float rms) noexcept;
    static juce::String formatDb (float db);
    juce::String formatReadout (const juce::String& paramId) const;

    FilthyRichAudioProcessor& audioProcessor;
    FilthyRichLookAndFeel lookAndFeel;

    juce::Slider inputSlider;
    juce::Slider outputSlider;
    juce::Slider driveSlider;
    juce::Slider shapeSlider;
    juce::Slider biasSlider;
    juce::Slider tubeSlider;
    juce::Slider toneSlider;
    juce::Slider mixSlider;

    juce::ToggleButton gainMatchButton;
    juce::ToggleButton cleanSubButton;
    juce::ToggleButton powerButton;

    juce::TextButton waveModeButton  { "WAVE" };
    juce::TextButton curveModeButton { "CURVE" };
    juce::TextButton specModeButton  { "SPEC" };

    juce::TextButton slotAButton { "A" };
    juce::TextButton slotBButton { "B" };

    juce::TextButton presetTapeButton   { "WARM TAPE" };
    juce::TextButton presetTriodeButton { "TRIODE CRUNCH" };
    juce::TextButton presetFoldButton   { "WAVEFOLD" };
    juce::TextButton presetCleanButton  { "CLEAN" };

    juce::TextButton os1xButton { "1X" };
    juce::TextButton os2xButton { "2X" };
    juce::TextButton os4xButton { "4X" };

    juce::TextButton zoomButton { "100%" };
    int zoomIndex = 1;

    MonitorMode monitorMode = MonitorMode::Curve;
    int activePreset = 0;

    bool slotBActive = false;
    bool slotBInitialized = false;
    juce::ValueTree stateA;
    juce::ValueTree stateB;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> inputAttachment;
    std::unique_ptr<SliderAttachment> outputAttachment;
    std::unique_ptr<SliderAttachment> driveAttachment;
    std::unique_ptr<SliderAttachment> shapeAttachment;
    std::unique_ptr<SliderAttachment> biasAttachment;
    std::unique_ptr<SliderAttachment> tubeAttachment;
    std::unique_ptr<SliderAttachment> toneAttachment;
    std::unique_ptr<SliderAttachment> mixAttachment;
    std::unique_ptr<ButtonAttachment> gainMatchAttachment;
    std::unique_ptr<ButtonAttachment> cleanSubAttachment;
    std::unique_ptr<ButtonAttachment> powerAttachment;

    juce::Rectangle<float> leftWoodBounds;
    juce::Rectangle<float> rightWoodBounds;
    juce::Rectangle<float> chassisBounds;
    juce::Rectangle<float> inputVuBayBounds;
    juce::Rectangle<float> crtBayBounds;
    juce::Rectangle<float> tubeBayBounds;
    juce::Rectangle<float> outputVuBayBounds;
    juce::Rectangle<float> deckBounds;
    juce::Rectangle<float> gainMatchCardBounds;
    juce::Rectangle<float> cleanSubCardBounds;
    juce::Rectangle<float> gainStagingBounds;
    juce::Rectangle<float> engineBounds;
    juce::Rectangle<float> voicingBounds;

    std::array<float, FilthyRichAudioProcessor::scopeSize> dryTrace {};
    std::array<float, FilthyRichAudioProcessor::scopeSize> wetTrace {};

    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> fftWindow { fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, fftSize * 2> dryFftData {};
    std::array<float, fftSize * 2> wetFftData {};
    std::array<float, fftSize / 2> drySpectrumDb {};
    std::array<float, fftSize / 2> wetSpectrumDb {};

    float inputVuDisplay  = 0.0f;
    float outputVuDisplay = 0.0f;
    float inputDbDisplay  = -60.0f;
    float outputDbDisplay = -60.0f;
    float tubeGlowDisplay = 0.35f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilthyRichAudioProcessorEditor)
};
