#include <cmath>
#include "PluginEditor.h"

namespace Palette
{
    const juce::Colour woodDark     (0xff261409);
    const juce::Colour woodMid      (0xff4a2d18);
    const juce::Colour woodWarm     (0xff5f3b21);
    const juce::Colour woodLight    (0xff784c2b);

    const juce::Colour chassisTop   (0xff1b1917);
    const juce::Colour chassisMid   (0xff151311);
    const juce::Colour chassisBot   (0xff0f0d0c);
    const juce::Colour bayFill      (0xff100f0e);
    const juce::Colour bayBorder    (0xff2d2925);
    const juce::Colour bezelDark    (0xff080706);

    const juce::Colour cream        (0xffeae2d3);
    const juce::Colour creamDim     (0xff9e9485);
    const juce::Colour creamMuted   (0xff6e665c);

    const juce::Colour amberBright  (0xfffff1cc);
    const juce::Colour amberGold    (0xfff5b041);
    const juce::Colour amberCore    (0xffffb347);
    const juce::Colour amberHot     (0xffff7a1a);
    const juce::Colour amberEdge    (0xffb5691d);
    const juce::Colour amberDeep    (0xff6e3706);
    const juce::Colour redZone      (0xffcc2b18);

    const juce::Colour crtDark      (0xff060c09);
    const juce::Colour crtInner     (0xff0d1c15);
    const juce::Colour dryTrace     (0xff86b8a2);
}

void FilthyRichLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                              int x, int y, int width, int height,
                                              float sliderPos,
                                              float startAngle,
                                              float endAngle,
                                              juce::Slider& slider)
{
    const auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                                static_cast<float> (width), static_cast<float> (height));
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.38f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);

    const bool isHero = slider.getComponentID() == "hero";
    const bool isTrim = slider.getComponentID() == "trim";

    const int tickCount = isTrim ? 11 : 17;
    for (int i = 0; i < tickCount; ++i)
    {
        const float norm = static_cast<float> (i) / static_cast<float> (tickCount - 1);
        const float a = startAngle + norm * (endAngle - startAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == tickCount / 2 || i == tickCount - 1);
        const float r1 = radius + (isTrim ? 5.0f : 6.0f);
        const float r2 = r1 + (major ? 6.0f : 3.5f);
        g.setColour (major ? Palette::creamDim.withAlpha (0.85f) : Palette::creamMuted.withAlpha (0.45f));
        g.drawLine (cx + std::cos (a) * r1, cy + std::sin (a) * r1,
                    cx + std::cos (a) * r2, cy + std::sin (a) * r2,
                    major ? 1.4f : 1.0f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.68f));
    g.fillEllipse (cx - radius + 1.5f, cy - radius + 5.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient outerGrad (juce::Colour (0xff3a3530), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff0a0908), cx + radius * 0.7f, cy + radius * 0.8f, true);
    g.setGradientFill (outerGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    const float skirtR = radius * 0.90f;
    const int flutes = isTrim ? 18 : 26;
    for (int i = 0; i < flutes; ++i)
    {
        const float a = static_cast<float> (i) * juce::MathConstants<float>::twoPi / static_cast<float> (flutes);
        g.setColour (juce::Colour (0x22ffffff));
        g.drawLine (cx + std::cos (a) * (skirtR * 0.82f), cy + std::sin (a) * (skirtR * 0.82f),
                    cx + std::cos (a) * (radius * 0.98f), cy + std::sin (a) * (radius * 0.98f),
                    1.0f);
    }

    const float capR = radius * 0.74f;
    juce::ColourGradient capGrad (juce::Colour (0xff2e2a26), cx - capR * 0.45f, cy - capR * 0.55f,
                                  juce::Colour (0xff12100e), cx + capR * 0.55f, cy + capR * 0.65f, true);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

    g.setColour (juce::Colour (0x38eae2d3));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 1.0f);

    if (isHero)
    {
        g.setColour (Palette::amberHot.withAlpha (0.28f));
        g.drawEllipse (cx - radius - 2.0f, cy - radius - 2.0f, (radius + 2.0f) * 2.0f, (radius + 2.0f) * 2.0f, 1.8f);
    }

    const float pAngle = angle - juce::MathConstants<float>::halfPi;
    const float px1 = cx + std::cos (pAngle) * (isHero ? capR * 0.10f : capR * 0.28f);
    const float py1 = cy + std::sin (pAngle) * (isHero ? capR * 0.10f : capR * 0.28f);
    const float px2 = cx + std::cos (pAngle) * (capR * 0.94f);
    const float py2 = cy + std::sin (pAngle) * (capR * 0.94f);

    if (isHero)
    {
        g.setColour (Palette::amberHot.withAlpha (0.45f));
        g.drawLine (px1, py1, px2, py2, 5.2f);
        g.setColour (Palette::amberCore);
        g.drawLine (px1, py1, px2, py2, 2.4f);
    }
    else
    {
        g.setColour (Palette::cream);
        g.drawLine (px1, py1, px2, py2, 1.9f);
    }
}

void FilthyRichLookAndFeel::drawToggleButton (juce::Graphics& g,
                                              juce::ToggleButton& button,
                                              bool isHighlighted,
                                              bool isDown)
{
    juce::ignoreUnused (isDown);
    const auto bounds = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();

    if (button.getComponentID() == "power")
    {
        const float lampX = bounds.getX() + 6.0f;
        const float lampY = bounds.getCentreY() - 5.0f;
        if (on)
        {
            juce::ColourGradient glow (Palette::amberHot.withAlpha (0.85f), lampX + 5.0f, lampY + 5.0f,
                                       Palette::amberHot.withAlpha (0.0f), lampX + 5.0f, lampY - 8.0f, true);
            g.setGradientFill (glow);
            g.fillEllipse (lampX - 7.0f, lampY - 7.0f, 24.0f, 24.0f);
        }
        g.setColour (on ? Palette::amberBright : juce::Colour (0xff2b2723));
        g.fillEllipse (lampX, lampY, 10.0f, 10.0f);
        g.setColour (on ? Palette::amberHot : (isHighlighted ? Palette::creamDim : Palette::bayBorder));
        g.drawEllipse (lampX, lampY, 10.0f, 10.0f, 1.0f);

        g.setColour (on ? Palette::cream : Palette::creamMuted);
        g.setFont (juce::FontOptions ("Avenir Next", 10.0f, juce::Font::bold));
        g.drawText ("POWER", juce::Rectangle<float> (lampX + 16.0f, bounds.getY(), bounds.getWidth() - 22.0f, bounds.getHeight()),
                    juce::Justification::centredLeft, false);
        return;
    }

    const float lampX = bounds.getX() + 6.0f;
    const float lampY = bounds.getCentreY() - 4.0f;
    const float lampSize = 8.0f;

    if (on)
    {
        juce::ColourGradient glow (Palette::amberHot.withAlpha (0.85f), lampX + 4.0f, lampY + 4.0f,
                                   Palette::amberHot.withAlpha (0.0f), lampX + 4.0f, lampY - 8.0f, true);
        g.setGradientFill (glow);
        g.fillEllipse (lampX - 7.0f, lampY - 7.0f, lampSize + 14.0f, lampSize + 14.0f);
    }

    g.setColour (on ? Palette::amberBright : juce::Colour (0xff2b2723));
    g.fillEllipse (lampX, lampY, lampSize, lampSize);
    g.setColour (on ? Palette::amberHot : Palette::bayBorder);
    g.drawEllipse (lampX, lampY, lampSize, lampSize, 1.0f);

    const auto switchRect = juce::Rectangle<float> (bounds.getRight() - 38.0f, bounds.getCentreY() - 10.0f, 34.0f, 20.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (switchRect, 4.0f);
    g.setColour (on ? Palette::amberCore.withAlpha (0.85f) : (isHighlighted ? Palette::creamDim : Palette::bayBorder));
    g.drawRoundedRectangle (switchRect, 4.0f, 1.1f);

    const auto thumbRect = juce::Rectangle<float> (on ? switchRect.getRight() - 17.0f : switchRect.getX() + 3.0f,
                                                   switchRect.getY() + 3.0f, 14.0f, 14.0f);
    juce::ColourGradient thumbGrad (juce::Colour (0xff6a635b), thumbRect.getX(), thumbRect.getY(),
                                    juce::Colour (0xff2b2723), thumbRect.getX(), thumbRect.getBottom(), false);
    g.setGradientFill (thumbGrad);
    g.fillEllipse (thumbRect);
}

FilthyRichAudioProcessorEditor::FilthyRichAudioProcessorEditor (FilthyRichAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lookAndFeel);

    drySpectrumDb.fill (-72.0f);
    wetSpectrumDb.fill (-72.0f);

    auto setupKnob = [this] (juce::Slider& slider, const juce::String& role, double defaultVal)
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setComponentID (role);
        slider.setPopupDisplayEnabled (false, false, this);
        slider.setDoubleClickReturnValue (true, defaultVal);
        addAndMakeVisible (slider);
    };

    setupKnob (inputSlider,  "trim", 0.0);
    setupKnob (outputSlider, "trim", 0.0);
    setupKnob (driveSlider,  "hero", 4.0);
    setupKnob (shapeSlider,  "core", 0.0);
    setupKnob (biasSlider,   "core", 0.0);
    setupKnob (tubeSlider,   "core", 0.0);
    setupKnob (toneSlider,   "core", 1.0);
    setupKnob (mixSlider,    "core", 1.0);

    addAndMakeVisible (gainMatchButton);
    addAndMakeVisible (cleanSubButton);

    powerButton.setComponentID ("power");
    powerButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    addAndMakeVisible (powerButton);

    auto styleTabButton = [this] (juce::TextButton& btn, int groupId)
    {
        btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff141210));
        btn.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff3a210c));
        btn.setColour (juce::TextButton::textColourOffId, Palette::creamDim);
        btn.setColour (juce::TextButton::textColourOnId, Palette::amberCore);
        btn.setClickingTogglesState (true);
        btn.setRadioGroupId (groupId);
        addAndMakeVisible (btn);
    };

    styleTabButton (waveModeButton, 101);
    styleTabButton (curveModeButton, 101);
    styleTabButton (specModeButton, 101);
    curveModeButton.setToggleState (true, juce::dontSendNotification);

    waveModeButton.onClick  = [this] { monitorMode = MonitorMode::Wave; repaint(); };
    curveModeButton.onClick = [this] { monitorMode = MonitorMode::Curve; repaint(); };
    specModeButton.onClick  = [this] { monitorMode = MonitorMode::Spectrum; repaint(); };

    styleTabButton (slotAButton, 401);
    styleTabButton (slotBButton, 401);
    slotAButton.setToggleState (true, juce::dontSendNotification);
    slotAButton.onClick = [this] { switchAbSlot (false); };
    slotBButton.onClick = [this] { switchAbSlot (true); };

    styleTabButton (presetTapeButton, 201);
    styleTabButton (presetTriodeButton, 201);
    styleTabButton (presetFoldButton, 201);
    styleTabButton (presetCleanButton, 201);
    presetTapeButton.setToggleState (true, juce::dontSendNotification);

    presetTapeButton.onClick   = [this] { applyPreset (0); };
    presetTriodeButton.onClick = [this] { applyPreset (1); };
    presetFoldButton.onClick   = [this] { applyPreset (2); };
    presetCleanButton.onClick  = [this] { applyPreset (3); };

    styleTabButton (os1xButton, 301);
    styleTabButton (os2xButton, 301);
    styleTabButton (os4xButton, 301);

    auto setOsMode = [this] (int modeIndex)
    {
        if (auto* param = audioProcessor.apvts.getParameter ("oversampling"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (modeIndex)));
    };

    os1xButton.onClick = [setOsMode] { setOsMode (0); };
    os2xButton.onClick = [setOsMode] { setOsMode (1); };
    os4xButton.onClick = [setOsMode] { setOsMode (2); };

    const int currentOs = static_cast<int> (std::round (audioProcessor.apvts.getRawParameterValue ("oversampling")->load()));
    os1xButton.setToggleState (currentOs == 0, juce::dontSendNotification);
    os2xButton.setToggleState (currentOs == 1, juce::dontSendNotification);
    os4xButton.setToggleState (currentOs == 2, juce::dontSendNotification);

    zoomButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff141210));
    zoomButton.setColour (juce::TextButton::textColourOffId, Palette::creamDim);
    zoomButton.onClick = [this]
    {
        static constexpr std::array<float, 3> scales { 0.8f, 1.0f, 1.2f };
        static constexpr std::array<const char*, 3> labels { "80%", "100%", "120%" };
        zoomIndex = (zoomIndex + 1) % 3;
        zoomButton.setButtonText (labels[static_cast<size_t> (zoomIndex)]);
        setScaleFactor (scales[static_cast<size_t> (zoomIndex)]);
    };
    addAndMakeVisible (zoomButton);

    inputAttachment     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "input",     inputSlider);
    outputAttachment    = std::make_unique<SliderAttachment> (audioProcessor.apvts, "output",    outputSlider);
    driveAttachment     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "drive",     driveSlider);
    shapeAttachment     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "shape",     shapeSlider);
    biasAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "bias",      biasSlider);
    tubeAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "tube",      tubeSlider);
    toneAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "tone",      toneSlider);
    mixAttachment       = std::make_unique<SliderAttachment> (audioProcessor.apvts, "mix",       mixSlider);
    gainMatchAttachment = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "gainMatch", gainMatchButton);
    cleanSubAttachment  = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "cleanSub",  cleanSubButton);
    powerAttachment     = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "power",     powerButton);

    stateA = audioProcessor.apvts.copyState();

    setSize (1100, 680);
    startTimerHz (60);
}

FilthyRichAudioProcessorEditor::~FilthyRichAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void FilthyRichAudioProcessorEditor::switchAbSlot (bool selectB)
{
    if (selectB == slotBActive)
        return;

    if (slotBActive)
        stateB = audioProcessor.apvts.copyState();
    else
        stateA = audioProcessor.apvts.copyState();

    slotBActive = selectB;

    if (selectB)
    {
        if (! slotBInitialized)
        {
            stateB = stateA.createCopy();
            slotBInitialized = true;
        }
        audioProcessor.apvts.replaceState (stateB.createCopy());
    }
    else
    {
        audioProcessor.apvts.replaceState (stateA.createCopy());
    }

    repaint();
}

void FilthyRichAudioProcessorEditor::applyPreset (int index)
{
    activePreset = index;

    auto setParam = [this] (const juce::String& id, float value)
    {
        if (auto* param = audioProcessor.apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    };

    auto applyValues = [&] (float drive, float shape, float bias, float tube, float tone, float mix)
    {
        setParam ("drive", drive);
        setParam ("shape", shape);
        setParam ("bias",  bias);
        setParam ("tube",  tube);
        setParam ("tone",  tone);
        setParam ("mix",   mix);

        driveSlider.setDoubleClickReturnValue (true, drive);
        shapeSlider.setDoubleClickReturnValue (true, shape);
        biasSlider.setDoubleClickReturnValue  (true, bias);
        tubeSlider.setDoubleClickReturnValue  (true, tube);
        toneSlider.setDoubleClickReturnValue  (true, tone);
        mixSlider.setDoubleClickReturnValue   (true, mix);
    };

    if (index == 0)
        applyValues (4.5f, 0.10f, 0.04f, 0.35f, 0.72f, 0.78f);
    else if (index == 1)
        applyValues (10.5f, 0.35f, 0.14f, 0.65f, 0.62f, 0.90f);
    else if (index == 2)
        applyValues (8.0f, 0.88f, 0.0f, 0.25f, 0.80f, 0.85f);
    else
        applyValues (1.2f, 0.0f, 0.0f, 0.0f, 1.0f, 0.40f);

    repaint();
}

void FilthyRichAudioProcessorEditor::updateSpectrumData()
{
    dryFftData.fill (0.0f);
    wetFftData.fill (0.0f);
    audioProcessor.copyFftWindow (dryFftData.data(), wetFftData.data(), fftSize);

    fftWindow.multiplyWithWindowingTable (dryFftData.data(), fftSize);
    fftWindow.multiplyWithWindowingTable (wetFftData.data(), fftSize);

    fft.performFrequencyOnlyForwardTransform (dryFftData.data());
    fft.performFrequencyOnlyForwardTransform (wetFftData.data());

    const float scale = 2.0f / static_cast<float> (fftSize);
    const size_t bins = fftSize / 2;

    for (size_t i = 0; i < bins; ++i)
    {
        const float dDb = juce::jlimit (-72.0f, 0.0f, juce::Decibels::gainToDecibels (dryFftData[i] * scale, -72.0f));
        const float wDb = juce::jlimit (-72.0f, 0.0f, juce::Decibels::gainToDecibels (wetFftData[i] * scale, -72.0f));
        drySpectrumDb[i] += (dDb - drySpectrumDb[i]) * (dDb > drySpectrumDb[i] ? 0.55f : 0.16f);
        wetSpectrumDb[i] += (wDb - wetSpectrumDb[i]) * (wDb > wetSpectrumDb[i] ? 0.55f : 0.16f);
    }
}

float FilthyRichAudioProcessorEditor::rmsToVuNormalized (float rms) noexcept
{
    const float db = juce::Decibels::gainToDecibels (rms, -60.0f);
    return juce::jlimit (0.0f, 1.0f, (db + 26.0f) / 30.0f);
}

juce::String FilthyRichAudioProcessorEditor::formatDb (float db)
{
    if (db <= -59.5f)
        return "-inf dB";
    return (db > 0.0f ? "+" : "") + juce::String (db, 1) + " dB";
}

void FilthyRichAudioProcessorEditor::timerCallback()
{
    audioProcessor.copyScopeData (dryTrace.data(), wetTrace.data(), FilthyRichAudioProcessor::scopeSize);

    if (monitorMode == MonitorMode::Spectrum)
        updateSpectrumData();

    const float inRms  = audioProcessor.getInputMeterRms();
    const float outRms = audioProcessor.getOutputMeterRms();
    const float inTarget   = rmsToVuNormalized (inRms);
    const float outTarget  = rmsToVuNormalized (outRms);
    const float glowTarget = audioProcessor.getTubeGlow();

    inputVuDisplay  += (inTarget  - inputVuDisplay)  * (inTarget  > inputVuDisplay  ? 0.28f : 0.09f);
    outputVuDisplay += (outTarget - outputVuDisplay) * (outTarget > outputVuDisplay ? 0.28f : 0.09f);
    tubeGlowDisplay += (glowTarget - tubeGlowDisplay) * 0.14f;

    inputDbDisplay  = juce::Decibels::gainToDecibels (inRms, -60.0f);
    outputDbDisplay = juce::Decibels::gainToDecibels (outRms, -60.0f);

    const int currentOs = static_cast<int> (std::round (audioProcessor.apvts.getRawParameterValue ("oversampling")->load()));
    os1xButton.setToggleState (currentOs == 0, juce::dontSendNotification);
    os2xButton.setToggleState (currentOs == 1, juce::dontSendNotification);
    os4xButton.setToggleState (currentOs == 2, juce::dontSendNotification);

    repaint();
}

juce::String FilthyRichAudioProcessorEditor::formatReadout (const juce::String& paramId) const
{
    const float v = audioProcessor.apvts.getRawParameterValue (paramId)->load();
    if (paramId == "input" || paramId == "output")
        return (v > 0.0f ? "+" : "") + juce::String (v, 1) + " dB";
    if (paramId == "drive")
        return juce::String (static_cast<int> (std::round (((v - 1.0f) / 19.0f) * 100.0f))) + "%";
    if (paramId == "shape" || paramId == "tube" || paramId == "tone" || paramId == "mix")
        return juce::String (static_cast<int> (std::round (v * 100.0f))) + "%";
    if (paramId == "bias")
    {
        const int pct = static_cast<int> (std::round (v * 200.0f));
        return (pct > 0 ? "+" : "") + juce::String (pct) + "%";
    }
    return {};
}

void FilthyRichAudioProcessorEditor::drawWoodPanel (juce::Graphics& g, juce::Rectangle<float> area, bool isLeft) const
{
    juce::ColourGradient baseGrad (isLeft ? Palette::woodLight : Palette::woodMid,
                                   area.getX(), area.getY(),
                                   isLeft ? Palette::woodDark : Palette::woodWarm,
                                   area.getRight(), area.getY(), false);
    g.setGradientFill (baseGrad);
    g.fillRect (area);

    for (float x = area.getX(); x < area.getRight(); x += 3.0f)
    {
        const float wave = std::sin (x * 0.42f + (isLeft ? 0.5f : 1.8f));
        const float alpha = 0.09f + 0.08f * std::abs (wave);
        g.setColour (wave > 0.0f ? Palette::woodDark.withAlpha (alpha)
                                 : Palette::woodLight.withAlpha (alpha * 0.55f));
        g.drawVerticalLine (static_cast<int> (x), area.getY(), area.getBottom());
    }

    const float bevelX = isLeft ? area.getRight() - 2.0f : area.getX();
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillRect (bevelX, area.getY(), 2.0f, area.getHeight());
}

void FilthyRichAudioProcessorEditor::drawChassisScrew (juce::Graphics& g, float cx, float cy, float r) const
{
    juce::ColourGradient grad (juce::Colour (0xff5c5750), cx - r * 0.4f, cy - r * 0.4f,
                               juce::Colour (0xff121110), cx + r * 0.6f, cy + r * 0.6f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
    g.setColour (juce::Colour (0xff070605));
    g.drawEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f, 1.0f);
    g.drawLine (cx - r * 0.6f, cy - r * 0.35f, cx + r * 0.6f, cy + r * 0.35f, 1.3f);
}

void FilthyRichAudioProcessorEditor::drawBayFrame (juce::Graphics& g, juce::Rectangle<float> area) const
{
    g.setColour (Palette::bayFill);
    g.fillRoundedRectangle (area, 8.0f);
    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (area, 8.0f, 1.2f);
}

void FilthyRichAudioProcessorEditor::drawVacuumTube (juce::Graphics& g, juce::Rectangle<float> area, float glow) const
{
    const float cx = area.getCentreX();
    const float cy = area.getCentreY();
    const float w = area.getWidth();
    const float h = area.getHeight();

    juce::ColourGradient ambient (Palette::amberHot.withAlpha (0.20f + glow * 0.55f), cx, cy + 6.0f,
                                  Palette::amberHot.withAlpha (0.0f), cx, cy - h * 0.52f, true);
    g.setGradientFill (ambient);
    g.fillEllipse (cx - w * 1.15f, cy - h * 0.58f, w * 2.3f, h * 1.2f);

    const auto glass = juce::Rectangle<float> (cx - w * 0.38f, area.getY() + 10.0f, w * 0.76f, h - 24.0f);
    juce::ColourGradient glassGrad (juce::Colour (0xff26221f), glass.getX(), glass.getY(),
                                    juce::Colour (0xff0c0a09), glass.getRight(), glass.getY(), false);
    g.setGradientFill (glassGrad);
    g.fillRoundedRectangle (glass, glass.getWidth() * 0.45f);

    const auto plate = glass.reduced (7.0f, 18.0f);
    g.setColour (juce::Colour (0xff2c2926));
    g.fillRoundedRectangle (plate, 3.0f);

    const float filAlpha = 0.55f + glow * 0.45f;
    g.setColour (Palette::amberHot.withAlpha (filAlpha * 0.75f));
    g.fillRoundedRectangle (plate.reduced (4.0f, 12.0f), 2.5f);
    g.setColour (Palette::amberBright.withAlpha (filAlpha));
    g.fillRoundedRectangle (plate.reduced (plate.getWidth() * 0.36f, 14.0f), 2.0f);

    g.setColour (juce::Colours::white.withAlpha (0.18f));
    g.drawLine (glass.getX() + 5.0f, glass.getY() + 16.0f,
                glass.getX() + 5.0f, glass.getBottom() - 14.0f, 2.0f);
    g.setColour (juce::Colour (0x45eae2d3));
    g.drawRoundedRectangle (glass, glass.getWidth() * 0.45f, 1.0f);

    g.setColour (juce::Colour (0xff0a0908));
    g.fillRoundedRectangle (cx - w * 0.42f, glass.getBottom() - 4.0f, w * 0.84f, 12.0f, 2.0f);
}

void FilthyRichAudioProcessorEditor::drawTubeBay (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    const auto window = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (window, 5.0f);

    juce::ColourGradient chamber (juce::Colour (0xff241208).withAlpha (0.55f + tubeGlowDisplay * 0.40f),
                                  window.getCentreX(), window.getCentreY() + 10.0f,
                                  juce::Colour (0xff090807), window.getCentreX(), window.getY(), true);
    g.setGradientFill (chamber);
    g.fillRoundedRectangle (window.reduced (2.0f), 4.0f);

    const float tubeW = (window.getWidth() - 16.0f) * 0.5f;
    g.saveState();
    juce::Path chamberClip;
    chamberClip.addRoundedRectangle (window.reduced (2.0f), 4.0f);
    g.reduceClipRegion (chamberClip);

    drawVacuumTube (g, { window.getX() + 6.0f, window.getY() + 18.0f, tubeW, window.getHeight() - 30.0f }, tubeGlowDisplay);
    drawVacuumTube (g, { window.getX() + 10.0f + tubeW, window.getY() + 18.0f, tubeW, window.getHeight() - 30.0f }, tubeGlowDisplay * 0.96f);

    g.setColour (juce::Colour (0x55000000));
    for (int i = 1; i <= 5; ++i)
    {
        const float gy = window.getY() + window.getHeight() * (static_cast<float> (i) / 6.0f);
        g.drawHorizontalLine (static_cast<int> (gy), window.getX() + 2.0f, window.getRight() - 2.0f);
    }
    g.restoreState();

    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (window, 5.0f, 1.0f);

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText ("12AX7 STAGE",
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, area.getWidth() - 56.0f, 16.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.setFont (juce::FontOptions ("Menlo", 9.5f, juce::Font::bold));
    const juce::String tempLabel = tubeGlowDisplay < 0.1f ? "OFF" : (tubeGlowDisplay > 0.68f ? "HOT" : "WARM");
    g.drawText (tempLabel,
                juce::Rectangle<float> (area.getRight() - 48.0f, footerY, 36.0f, 16.0f),
                juce::Justification::centredRight, false);
}

void FilthyRichAudioProcessorEditor::drawVuBay (juce::Graphics& g, juce::Rectangle<float> area,
                                                float needleNorm, float dbValue, const juce::String& title) const
{
    drawBayFrame (g, area);

    const auto face = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (face.expanded (2.0f), 6.0f);

    juce::ColourGradient backGrad (Palette::amberBright, face.getCentreX(), face.getY() + face.getHeight() * 0.25f,
                                   Palette::amberDeep, face.getCentreX(), face.getBottom() + 12.0f, true);
    g.setGradientFill (backGrad);
    g.fillRoundedRectangle (face, 4.0f);

    g.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (face, 4.0f);
    g.reduceClipRegion (clip);

    const float pivotX = face.getCentreX();
    const float pivotY = face.getBottom() + 10.0f;
    const float arcRadius = face.getWidth() * 0.68f;
    const float startA = -0.62f;
    const float endA = 0.62f;

    juce::Path mainArc;
    mainArc.addCentredArc (pivotX, pivotY, arcRadius, arcRadius, 0.0f, startA, 0.26f, true);
    g.setColour (juce::Colour (0xff23160a));
    g.strokePath (mainArc, juce::PathStrokeType (1.8f));

    juce::Path redArc;
    redArc.addCentredArc (pivotX, pivotY, arcRadius, arcRadius, 0.0f, 0.26f, endA, true);
    g.setColour (Palette::redZone);
    g.strokePath (redArc, juce::PathStrokeType (3.2f));

    const std::array<std::pair<float, juce::String>, 6> marks = {
        std::make_pair (0.04f, "-20"),
        std::make_pair (0.28f, "-10"),
        std::make_pair (0.48f, "-5"),
        std::make_pair (0.64f, "-3"),
        std::make_pair (0.76f, "0"),
        std::make_pair (0.94f, "+3")
    };

    g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::bold));
    for (const auto& [pos, label] : marks)
    {
        const float a = startA + pos * (endA - startA) - juce::MathConstants<float>::halfPi;
        const float tx1 = pivotX + std::cos (a) * (arcRadius - 4.0f);
        const float ty1 = pivotY + std::sin (a) * (arcRadius - 4.0f);
        const float tx2 = pivotX + std::cos (a) * (arcRadius + 6.0f);
        const float ty2 = pivotY + std::sin (a) * (arcRadius + 6.0f);
        g.setColour (pos >= 0.76f ? Palette::redZone : juce::Colour (0xff23160a));
        g.drawLine (tx1, ty1, tx2, ty2, 1.3f);

        const float lx = pivotX + std::cos (a) * (arcRadius + 15.0f);
        const float ly = pivotY + std::sin (a) * (arcRadius + 15.0f);
        g.drawText (label, juce::Rectangle<float> (lx - 14.0f, ly - 7.0f, 28.0f, 14.0f),
                    juce::Justification::centred, false);
    }

    g.setColour (juce::Colour (0xff23160a).withAlpha (0.85f));
    g.setFont (juce::FontOptions ("Georgia", 18.0f, juce::Font::bold));
    g.drawText ("VU", juce::Rectangle<float> (face.getX(), face.getY() + face.getHeight() * 0.44f, face.getWidth(), 24.0f),
                juce::Justification::centred, false);

    const float needleA = startA + juce::jlimit (0.0f, 1.0f, needleNorm) * (endA - startA) - juce::MathConstants<float>::halfPi;
    const float nx = pivotX + std::cos (needleA) * (arcRadius + 8.0f);
    const float ny = pivotY + std::sin (needleA) * (arcRadius + 8.0f);

    g.setColour (juce::Colours::black.withAlpha (0.28f));
    g.drawLine (pivotX + 2.0f, pivotY + 2.0f, nx + 2.0f, ny + 2.0f, 2.2f);
    g.setColour (juce::Colour (0xff120f0c));
    g.drawLine (pivotX, pivotY, nx, ny, 2.0f);

    g.setColour (juce::Colour (0xff171412));
    g.fillEllipse (pivotX - 18.0f, face.getBottom() - 12.0f, 36.0f, 28.0f);

    g.setColour (juce::Colours::white.withAlpha (0.14f));
    g.fillRoundedRectangle (face.getX(), face.getY(), face.getWidth(), face.getHeight() * 0.30f, 4.0f);

    g.restoreState();

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText (title,
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, 100.0f, 16.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.setFont (juce::FontOptions ("Menlo", 10.0f, juce::Font::plain));
    g.drawText (formatDb (dbValue),
                juce::Rectangle<float> (area.getRight() - 88.0f, footerY, 76.0f, 16.0f),
                juce::Justification::centredRight, false);
}

void FilthyRichAudioProcessorEditor::drawCrtBay (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    const auto screen = area.reduced (12.0f, 12.0f).withTrimmedBottom (28.0f);
    g.setColour (Palette::bezelDark);
    g.fillRoundedRectangle (screen.expanded (2.0f), 8.0f);

    juce::ColourGradient crtBg (Palette::crtInner, screen.getCentreX(), screen.getCentreY(),
                                Palette::crtDark, screen.getX(), screen.getY(), true);
    g.setGradientFill (crtBg);
    g.fillRoundedRectangle (screen, 6.0f);

    g.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (screen, 6.0f);
    g.reduceClipRegion (clip);

    g.setColour (Palette::dryTrace.withAlpha (0.11f));
    for (int i = 1; i < 10; ++i)
    {
        const float gx = screen.getX() + screen.getWidth() * (static_cast<float> (i) / 10.0f);
        g.drawLine (gx, screen.getY(), gx, screen.getBottom(), 1.0f);
    }
    for (int j = 1; j < 6; ++j)
    {
        const float gy = screen.getY() + screen.getHeight() * (static_cast<float> (j) / 6.0f);
        g.drawLine (screen.getX(), gy, screen.getRight(), gy, 1.0f);
    }

    const float padX = 14.0f;
    const float plotW = screen.getWidth() - padX * 2.0f;
    const float plotH = screen.getHeight() * 0.72f;
    const float midY = screen.getCentreY() + 2.0f;

    if (monitorMode == MonitorMode::Wave)
    {
        g.setColour (Palette::dryTrace.withAlpha (0.24f));
        g.drawLine (screen.getX(), screen.getCentreY(), screen.getRight(), screen.getCentreY(), 1.1f);
        g.drawLine (screen.getCentreX(), screen.getY(), screen.getCentreX(), screen.getBottom(), 1.1f);

        juce::Path dryPath;
        juce::Path wetPath;
        const int n = FilthyRichAudioProcessor::scopeSize;
        for (int i = 0; i < n; ++i)
        {
            const float px = screen.getX() + padX + plotW * (static_cast<float> (i) / static_cast<float> (n - 1));
            const float dy = midY - juce::jlimit (-1.15f, 1.15f, dryTrace[static_cast<size_t> (i)]) * (plotH * 0.44f);
            const float wy = midY - juce::jlimit (-1.15f, 1.15f, wetTrace[static_cast<size_t> (i)]) * (plotH * 0.44f);
            if (i == 0)
            {
                dryPath.startNewSubPath (px, dy);
                wetPath.startNewSubPath (px, wy);
            }
            else
            {
                dryPath.lineTo (px, dy);
                wetPath.lineTo (px, wy);
            }
        }

        g.setColour (Palette::dryTrace.withAlpha (0.65f));
        g.strokePath (dryPath, juce::PathStrokeType (1.2f));

        g.setColour (Palette::amberHot.withAlpha (0.26f));
        g.strokePath (wetPath, juce::PathStrokeType (6.0f));
        g.setColour (Palette::amberCore.withAlpha (0.96f));
        g.strokePath (wetPath, juce::PathStrokeType (2.0f));
    }
    else if (monitorMode == MonitorMode::Curve)
    {
        g.setColour (Palette::dryTrace.withAlpha (0.24f));
        g.drawLine (screen.getX(), screen.getCentreY(), screen.getRight(), screen.getCentreY(), 1.1f);
        g.drawLine (screen.getCentreX(), screen.getY(), screen.getCentreX(), screen.getBottom(), 1.1f);

        juce::Path linearRef;
        juce::Path curvePath;
        const int steps = 160;
        for (int i = 0; i <= steps; ++i)
        {
            const float norm = static_cast<float> (i) / static_cast<float> (steps);
            const float xVal = norm * 2.0f - 1.0f;
            const float yVal = audioProcessor.computeTransferSample (xVal);
            const float px = screen.getX() + padX + plotW * norm;
            const float ry = midY - xVal * (plotH * 0.48f);
            const float cy = midY - juce::jlimit (-1.15f, 1.15f, yVal) * (plotH * 0.48f);
            if (i == 0)
            {
                linearRef.startNewSubPath (px, ry);
                curvePath.startNewSubPath (px, cy);
            }
            else
            {
                linearRef.lineTo (px, ry);
                curvePath.lineTo (px, cy);
            }
        }

        g.setColour (Palette::dryTrace.withAlpha (0.45f));
        g.strokePath (linearRef, juce::PathStrokeType (1.2f));
        g.setColour (Palette::amberHot.withAlpha (0.28f));
        g.strokePath (curvePath, juce::PathStrokeType (6.5f));
        g.setColour (Palette::amberBright);
        g.strokePath (curvePath, juce::PathStrokeType (2.2f));

        const float liveX = juce::jlimit (-1.0f, 1.0f, dryTrace[FilthyRichAudioProcessor::scopeSize - 1]);
        const float liveY = juce::jlimit (-1.1f, 1.1f, audioProcessor.computeTransferSample (liveX));
        const float dotX = screen.getX() + padX + plotW * ((liveX + 1.0f) * 0.5f);
        const float dotY = midY - liveY * (plotH * 0.48f);
        g.setColour (Palette::amberHot.withAlpha (0.55f));
        g.fillEllipse (dotX - 7.0f, dotY - 7.0f, 14.0f, 14.0f);
        g.setColour (Palette::amberBright);
        g.fillEllipse (dotX - 3.0f, dotY - 3.0f, 6.0f, 6.0f);
    }
    else
    {
        const float sr = static_cast<float> (audioProcessor.getCurrentSampleRateHz());
        const float minHz = 30.0f;
        const float maxHz = 18000.0f;
        const float logMin = std::log10 (minHz);
        const float logMax = std::log10 (maxHz);
        const float specTop = screen.getY() + 28.0f;
        const float specBot = screen.getBottom() - 18.0f;
        const float specH = specBot - specTop;

        const std::array<std::pair<float, juce::String>, 5> freqMarks = {
            std::make_pair (100.0f, "100"),
            std::make_pair (500.0f, "500"),
            std::make_pair (1000.0f, "1k"),
            std::make_pair (5000.0f, "5k"),
            std::make_pair (10000.0f, "10k")
        };

        g.setFont (juce::FontOptions ("Menlo", 8.5f, juce::Font::plain));
        for (const auto& [hz, lbl] : freqMarks)
        {
            const float nx = (std::log10 (hz) - logMin) / (logMax - logMin);
            const float fx = screen.getX() + padX + plotW * nx;
            g.setColour (Palette::dryTrace.withAlpha (0.20f));
            g.drawLine (fx, specTop, fx, specBot, 1.0f);
            g.setColour (Palette::creamMuted.withAlpha (0.8f));
            g.drawText (lbl, juce::Rectangle<float> (fx - 16.0f, specBot + 2.0f, 32.0f, 12.0f),
                        juce::Justification::centred, false);
        }

        auto buildSpectrumPath = [&] (const std::array<float, fftSize / 2>& data)
        {
            juce::Path path;
            const int bins = fftSize / 2;
            bool started = false;
            for (int b = 1; b < bins; ++b)
            {
                const float hz = (static_cast<float> (b) * sr) / static_cast<float> (fftSize);
                if (hz < minHz || hz > maxHz)
                    continue;
                const float nx = (std::log10 (hz) - logMin) / (logMax - logMin);
                const float ny = juce::jlimit (0.0f, 1.0f, (data[static_cast<size_t> (b)] + 72.0f) / 72.0f);
                const float px = screen.getX() + padX + plotW * nx;
                const float py = specBot - ny * specH;
                if (! started)
                {
                    path.startNewSubPath (px, py);
                    started = true;
                }
                else
                {
                    path.lineTo (px, py);
                }
            }
            return path;
        };

        const auto drySpec = buildSpectrumPath (drySpectrumDb);
        const auto wetSpec = buildSpectrumPath (wetSpectrumDb);

        g.setColour (Palette::dryTrace.withAlpha (0.68f));
        g.strokePath (drySpec, juce::PathStrokeType (1.2f));

        g.setColour (Palette::amberHot.withAlpha (0.28f));
        g.strokePath (wetSpec, juce::PathStrokeType (5.2f));
        g.setColour (Palette::amberCore);
        g.strokePath (wetSpec, juce::PathStrokeType (1.9f));
    }

    for (float y = screen.getY(); y < screen.getBottom(); y += 3.0f)
    {
        g.setColour (juce::Colours::black.withAlpha (0.14f));
        g.drawHorizontalLine (static_cast<int> (y), screen.getX(), screen.getRight());
    }

    g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::plain));
    g.setColour (Palette::dryTrace.withAlpha (0.9f));
    g.drawText ("- DRY INPUT", juce::Rectangle<float> (screen.getX() + 10.0f, screen.getY() + 8.0f, 92.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::amberCore);
    g.drawText ("- SHAPED OUTPUT", juce::Rectangle<float> (screen.getX() + 94.0f, screen.getY() + 8.0f, 120.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.setColour (Palette::creamMuted);
    const juce::String rightTag = monitorMode == MonitorMode::Wave ? "TIME DOMAIN"
                                : (monitorMode == MonitorMode::Curve ? "TRANSFER CURVE" : "HARMONIC SPECTRUM");
    g.drawText (rightTag,
                juce::Rectangle<float> (screen.getRight() - 130.0f, screen.getY() + 8.0f, 120.0f, 14.0f),
                juce::Justification::centredRight, false);

    juce::ColourGradient glare (juce::Colours::white.withAlpha (0.06f), screen.getX(), screen.getY(),
                                juce::Colours::transparentWhite, screen.getX(), screen.getCentreY(), false);
    g.setGradientFill (glare);
    g.fillRoundedRectangle (screen, 6.0f);

    g.restoreState();

    const float footerY = area.getBottom() - 26.0f;
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText ("WAVEFORM MONITOR",
                juce::Rectangle<float> (area.getX() + 12.0f, footerY, 150.0f, 16.0f),
                juce::Justification::centredLeft, false);
}

void FilthyRichAudioProcessorEditor::drawControlDeck (juce::Graphics& g, juce::Rectangle<float> area) const
{
    drawBayFrame (g, area);

    g.setColour (Palette::bayBorder.withAlpha (0.9f));
    g.drawVerticalLine (static_cast<int> (gainStagingBounds.getRight()), area.getY() + 18.0f, area.getBottom() - 18.0f);
    g.drawVerticalLine (static_cast<int> (engineBounds.getRight()), area.getY() + 18.0f, area.getBottom() - 18.0f);

    g.setColour (Palette::creamMuted);
    g.setFont (juce::FontOptions ("Avenir Next", 10.0f, juce::Font::bold));
    g.drawText ("GAIN STAGING",
                juce::Rectangle<float> (gainStagingBounds.getX() + 18.0f, area.getY() + 16.0f, 180.0f, 14.0f),
                juce::Justification::centredLeft, false);
    g.drawText ("HARMONIC & WAVESHAPING ENGINE",
                juce::Rectangle<float> (engineBounds.getX() + 20.0f, area.getY() + 16.0f, 320.0f, 14.0f),
                juce::Justification::centredLeft, false);
    g.drawText ("VOICING & BLEND",
                juce::Rectangle<float> (voicingBounds.getX() + 20.0f, area.getY() + 16.0f, 180.0f, 14.0f),
                juce::Justification::centredLeft, false);

    auto drawToggleCard = [&] (juce::Rectangle<float> card, const juce::String& title,
                               const juce::String& onText, const juce::String& offText, bool state)
    {
        g.setColour (Palette::bezelDark);
        g.fillRoundedRectangle (card, 6.0f);
        g.setColour (Palette::bayBorder);
        g.drawRoundedRectangle (card, 6.0f, 1.0f);

        g.setColour (Palette::cream);
        g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
        g.drawText (title,
                    juce::Rectangle<float> (card.getX() + 12.0f, card.getY() + 10.0f, 110.0f, 14.0f),
                    juce::Justification::centredLeft, false);

        g.setColour (state ? Palette::amberCore : Palette::creamMuted);
        g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::plain));
        g.drawText (state ? onText : offText,
                    juce::Rectangle<float> (card.getX() + 12.0f, card.getY() + 26.0f, 110.0f, 13.0f),
                    juce::Justification::centredLeft, false);
    };

    drawToggleCard (gainMatchCardBounds, "GAIN MATCH", "AUTO-COMP ON", "AUTO-COMP OFF", gainMatchButton.getToggleState());
    drawToggleCard (cleanSubCardBounds,  "CLEAN SUB",  "< 120 HZ DRY", "FULL BAND",     cleanSubButton.getToggleState());
}

void FilthyRichAudioProcessorEditor::drawKnobMeta (juce::Graphics& g, const juce::Slider& slider,
                                                   const juce::String& label, const juce::String& paramId) const
{
    const auto sb = slider.getBounds().toFloat();
    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Avenir Next", 10.5f, juce::Font::bold));
    g.drawText (label,
                juce::Rectangle<float> (sb.getX() - 10.0f, sb.getBottom() + 4.0f, sb.getWidth() + 20.0f, 14.0f),
                juce::Justification::centred, false);

    g.setColour (Palette::creamDim);
    g.setFont (juce::FontOptions ("Menlo", 9.5f, juce::Font::plain));
    g.drawText (formatReadout (paramId),
                juce::Rectangle<float> (sb.getX() - 10.0f, sb.getBottom() + 19.0f, sb.getWidth() + 20.0f, 14.0f),
                juce::Justification::centred, false);
}

void FilthyRichAudioProcessorEditor::paint (juce::Graphics& g)
{
    drawWoodPanel (g, leftWoodBounds, true);
    drawWoodPanel (g, rightWoodBounds, false);

    juce::ColourGradient chassisGrad (Palette::chassisTop, chassisBounds.getX(), chassisBounds.getY(),
                                      Palette::chassisBot, chassisBounds.getX(), chassisBounds.getBottom(), false);
    g.setGradientFill (chassisGrad);
    g.fillRect (chassisBounds);

    for (float y = chassisBounds.getY(); y < chassisBounds.getBottom(); y += 3.0f)
    {
        const float alpha = 0.018f + 0.012f * std::abs (std::sin (y * 0.19f));
        g.setColour (juce::Colours::white.withAlpha (alpha));
        g.drawHorizontalLine (static_cast<int> (y), chassisBounds.getX(), chassisBounds.getRight());
    }

    drawChassisScrew (g, leftWoodBounds.getCentreX(), 20.0f, 5.5f);
    drawChassisScrew (g, leftWoodBounds.getCentreX(), static_cast<float> (getHeight()) - 20.0f, 5.5f);
    drawChassisScrew (g, rightWoodBounds.getCentreX(), 20.0f, 5.5f);
    drawChassisScrew (g, rightWoodBounds.getCentreX(), static_cast<float> (getHeight()) - 20.0f, 5.5f);

    const auto brandPlaque = juce::Rectangle<float> (chassisBounds.getX() + 30.0f, 18.0f, 152.0f, 40.0f);
    g.setColour (juce::Colour (0xff0b0a09));
    g.fillRoundedRectangle (brandPlaque, 6.0f);
    g.setColour (Palette::bayBorder);
    g.drawRoundedRectangle (brandPlaque, 6.0f, 1.0f);

    g.setColour (Palette::cream);
    g.setFont (juce::FontOptions ("Georgia", 24.0f, juce::Font::bold | juce::Font::italic));
    g.drawText ("FilthyRich", brandPlaque, juce::Justification::centred, false);

    g.setColour (Palette::bayBorder);
    g.drawHorizontalLine (72, chassisBounds.getX() + 26.0f, chassisBounds.getRight() - 26.0f);

    drawVuBay (g, inputVuBayBounds, inputVuDisplay, inputDbDisplay, "INPUT VU");
    drawCrtBay (g, crtBayBounds);
    drawTubeBay (g, tubeBayBounds);
    drawVuBay (g, outputVuBayBounds, outputVuDisplay, outputDbDisplay, "OUTPUT VU");

    drawControlDeck (g, deckBounds);

    drawKnobMeta (g, inputSlider,  "INPUT",        "input");
    drawKnobMeta (g, outputSlider, "OUTPUT",       "output");
    drawKnobMeta (g, driveSlider,  "DRIVE",        "drive");
    drawKnobMeta (g, shapeSlider,  "SHAPE / FOLD", "shape");
    drawKnobMeta (g, biasSlider,   "BIAS",         "bias");
    drawKnobMeta (g, tubeSlider,   "TUBE / STAGE", "tube");
    drawKnobMeta (g, toneSlider,   "TONE",         "tone");
    drawKnobMeta (g, mixSlider,    "MIX",          "mix");

    g.setColour (Palette::creamMuted.withAlpha (0.8f));
    g.setFont (juce::FontOptions ("Menlo", 9.0f, juce::Font::plain));
    g.drawText ("BUILT BY SHAPED AUDIO",
                juce::Rectangle<float> (chassisBounds.getX() + 30.0f, chassisBounds.getBottom() - 24.0f, 170.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.drawText ("OVERSAMPLING",
                juce::Rectangle<float> (chassisBounds.getX() + 210.0f, chassisBounds.getBottom() - 24.0f, 90.0f, 14.0f),
                juce::Justification::centredLeft, false);

    g.drawText ("DOUBLE-CLICK KNOBS TO RESET",
                juce::Rectangle<float> (chassisBounds.getRight() - 310.0f, chassisBounds.getBottom() - 24.0f, 210.0f, 14.0f),
                juce::Justification::centredRight, false);
}

void FilthyRichAudioProcessorEditor::resized()
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    const float woodW = 30.0f;

    leftWoodBounds  = { 0.0f, 0.0f, woodW, h };
    rightWoodBounds = { w - woodW, 0.0f, woodW, h };
    chassisBounds   = { woodW, 0.0f, w - woodW * 2.0f, h };

    const float padX = chassisBounds.getX() + 26.0f;
    const float innerW = chassisBounds.getWidth() - 52.0f;

    const float presetY = 26.0f;
    const float presetH = 24.0f;
    const float presetRight = chassisBounds.getRight() - 120.0f;
    presetCleanButton.setBounds  (static_cast<int> (presetRight - 64.0f),  static_cast<int> (presetY), 60, static_cast<int> (presetH));
    presetFoldButton.setBounds   (static_cast<int> (presetRight - 148.0f), static_cast<int> (presetY), 80, static_cast<int> (presetH));
    presetTriodeButton.setBounds (static_cast<int> (presetRight - 262.0f), static_cast<int> (presetY), 110, static_cast<int> (presetH));
    presetTapeButton.setBounds   (static_cast<int> (presetRight - 352.0f), static_cast<int> (presetY), 86, static_cast<int> (presetH));

    slotAButton.setBounds (static_cast<int> (presetRight - 424.0f), static_cast<int> (presetY), 28, static_cast<int> (presetH));
    slotBButton.setBounds (static_cast<int> (presetRight - 392.0f), static_cast<int> (presetY), 28, static_cast<int> (presetH));

    powerButton.setBounds (static_cast<int> (chassisBounds.getRight() - 102.0f), 26, 76, 24);

    const int footerBtnY = static_cast<int> (chassisBounds.getBottom() - 27.0f);
    os1xButton.setBounds (static_cast<int> (chassisBounds.getX() + 300.0f), footerBtnY, 30, 18);
    os2xButton.setBounds (static_cast<int> (chassisBounds.getX() + 333.0f), footerBtnY, 30, 18);
    os4xButton.setBounds (static_cast<int> (chassisBounds.getX() + 366.0f), footerBtnY, 30, 18);
    zoomButton.setBounds (static_cast<int> (chassisBounds.getRight() - 82.0f), footerBtnY, 52, 18);

    const float heroY = 92.0f;
    const float heroH = 248.0f;
    const float gap = 14.0f;
    const float vuW = 200.0f;
    const float tubeW = 160.0f;
    const float crtW = innerW - vuW * 2.0f - tubeW - gap * 3.0f;

    inputVuBayBounds  = { padX, heroY, vuW, heroH };
    crtBayBounds      = { inputVuBayBounds.getRight() + gap, heroY, crtW, heroH };
    tubeBayBounds     = { crtBayBounds.getRight() + gap, heroY, tubeW, heroH };
    outputVuBayBounds = { tubeBayBounds.getRight() + gap, heroY, vuW, heroH };

    waveModeButton.setBounds  (static_cast<int> (crtBayBounds.getRight() - 154.0f),
                               static_cast<int> (crtBayBounds.getBottom() - 28.0f), 44, 18);
    curveModeButton.setBounds (static_cast<int> (crtBayBounds.getRight() - 106.0f),
                               static_cast<int> (crtBayBounds.getBottom() - 28.0f), 46, 18);
    specModeButton.setBounds  (static_cast<int> (crtBayBounds.getRight() - 56.0f),
                               static_cast<int> (crtBayBounds.getBottom() - 28.0f), 44, 18);

    deckBounds = { padX, heroY + heroH + 20.0f, innerW, 274.0f };

    gainStagingBounds = { deckBounds.getX(), deckBounds.getY(), 242.0f, deckBounds.getHeight() };
    engineBounds      = { gainStagingBounds.getRight(), deckBounds.getY(), 508.0f, deckBounds.getHeight() };
    voicingBounds     = { engineBounds.getRight(), deckBounds.getY(), deckBounds.getRight() - engineBounds.getRight(), deckBounds.getHeight() };

    const int trimSize = 80;
    const int trimY = static_cast<int> (deckBounds.getY() + 56.0f);
    inputSlider.setBounds  (static_cast<int> (gainStagingBounds.getX() + 28.0f), trimY, trimSize, trimSize);
    outputSlider.setBounds (static_cast<int> (gainStagingBounds.getX() + 134.0f), trimY, trimSize, trimSize);

    gainMatchCardBounds = { gainStagingBounds.getX() + 22.0f, deckBounds.getY() + 190.0f,
                            gainStagingBounds.getWidth() - 44.0f, 52.0f };
    gainMatchButton.setBounds (static_cast<int> (gainMatchCardBounds.getRight() - 74.0f),
                               static_cast<int> (gainMatchCardBounds.getY() + 6.0f), 66, 40);

    const int heroKnob = 114;
    const int medKnob = 96;
    const int heroKnobY = static_cast<int> (deckBounds.getY() + 72.0f);
    const int medKnobY  = static_cast<int> (deckBounds.getY() + 81.0f);

    driveSlider.setBounds (static_cast<int> (engineBounds.getX() + 24.0f),  heroKnobY, heroKnob, heroKnob);
    shapeSlider.setBounds (static_cast<int> (engineBounds.getX() + 162.0f), medKnobY,  medKnob, medKnob);
    biasSlider.setBounds  (static_cast<int> (engineBounds.getX() + 278.0f), medKnobY,  medKnob, medKnob);
    tubeSlider.setBounds  (static_cast<int> (engineBounds.getX() + 392.0f), medKnobY,  medKnob, medKnob);

    toneSlider.setBounds (static_cast<int> (voicingBounds.getX() + 22.0f),  static_cast<int> (deckBounds.getY() + 52.0f), trimSize, trimSize);
    mixSlider.setBounds  (static_cast<int> (voicingBounds.getX() + 128.0f), static_cast<int> (deckBounds.getY() + 52.0f), trimSize, trimSize);

    cleanSubCardBounds = { voicingBounds.getX() + 22.0f, deckBounds.getY() + 190.0f,
                           voicingBounds.getWidth() - 44.0f, 52.0f };
    cleanSubButton.setBounds (static_cast<int> (cleanSubCardBounds.getRight() - 74.0f),
                              static_cast<int> (cleanSubCardBounds.getY() + 6.0f), 66, 40);
}
