#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "../src/PluginProcessor.h"

namespace
{
    int failures = 0;

    void check (bool condition, const std::string& name)
    {
        if (condition)
        {
            std::cout << "[PASS] " << name << "\n";
        }
        else
        {
            std::cerr << "[FAIL] " << name << "\n";
            ++failures;
        }
    }

    void setParam (FilthyRichAudioProcessor& proc, const juce::String& id, float value)
    {
        if (auto* param = proc.apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    }

    void fillSine (juce::AudioBuffer<float>& buffer, double sampleRate, float freqHz, float amplitude)
    {
        for (int s = 0; s < buffer.getNumSamples(); ++s)
        {
            const float val = amplitude * std::sin (2.0f * juce::MathConstants<float>::pi * freqHz
                                                    * static_cast<float> (s) / static_cast<float> (sampleRate));
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.setSample (ch, s, val);
        }
    }

    float computeRms (const juce::AudioBuffer<float>& buffer, int startSample = 0)
    {
        double sumSq = 0.0;
        int count = 0;
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            const float* data = buffer.getReadPointer (ch);
            for (int s = startSample; s < buffer.getNumSamples(); ++s)
            {
                const double v = static_cast<double> (data[s]);
                sumSq += v * v;
                ++count;
            }
        }
        return count > 0 ? static_cast<float> (std::sqrt (sumSq / static_cast<double> (count))) : 0.0f;
    }

    float computeMean (const juce::AudioBuffer<float>& buffer, int startSample = 0)
    {
        double sum = 0.0;
        int count = 0;
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            const float* data = buffer.getReadPointer (ch);
            for (int s = startSample; s < buffer.getNumSamples(); ++s)
            {
                sum += static_cast<double> (data[s]);
                ++count;
            }
        }
        return count > 0 ? static_cast<float> (sum / static_cast<double> (count)) : 0.0f;
    }

    bool allFinite (const juce::AudioBuffer<float>& buffer)
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        {
            const float* data = buffer.getReadPointer (ch);
            for (int s = 0; s < buffer.getNumSamples(); ++s)
            {
                if (! std::isfinite (data[s]))
                    return false;
            }
        }
        return true;
    }

    void settle (FilthyRichAudioProcessor& proc, double sampleRate, int blockSize)
    {
        juce::AudioBuffer<float> warmup (2, blockSize);
        juce::MidiBuffer midi;
        const int blocks = juce::jmax (1, static_cast<int> (sampleRate * 0.25) / blockSize);
        for (int i = 0; i < blocks; ++i)
        {
            warmup.clear();
            proc.processBlock (warmup, midi);
        }
    }

    void testFiniteUnderExtremeSettings()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "input", 24.0f);
        setParam (proc, "drive", 20.0f);
        setParam (proc, "shape", 1.0f);
        setParam (proc, "bias", 0.5f);
        setParam (proc, "tube", 1.0f);
        setParam (proc, "tone", 0.0f);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "output", 24.0f);
        setParam (proc, "gainMatch", 1.0f);

        juce::AudioBuffer<float> buffer (2, 512);
        juce::MidiBuffer midi;
        fillSine (buffer, 48000.0, 110.0f, 4.0f);
        proc.processBlock (buffer, midi);

        check (allFinite (buffer), "Finite output under extreme settings");
    }

    void testDryPassThrough()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (44100.0, 512);
        setParam (proc, "input", 0.0f);
        setParam (proc, "output", 0.0f);
        setParam (proc, "drive", 15.0f);
        setParam (proc, "mix", 0.0f);
        setParam (proc, "gainMatch", 0.0f);
        setParam (proc, "oversampling", 0.0f);
        settle (proc, 44100.0, 512);

        juce::AudioBuffer<float> input (2, 512);
        fillSine (input, 44100.0, 220.0f, 0.5f);
        juce::AudioBuffer<float> processed (input);
        juce::MidiBuffer midi;
        proc.processBlock (processed, midi);

        float maxDiff = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int s = 0; s < 512; ++s)
                maxDiff = juce::jmax (maxDiff, std::abs (processed.getSample (ch, s) - input.getSample (ch, s)));

        check (maxDiff < 1e-4f, "Mix 0% is clean dry pass-through");
    }

    void testDcBlockerRemovesBiasOffset()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "input", 0.0f);
        setParam (proc, "output", 0.0f);
        setParam (proc, "drive", 6.0f);
        setParam (proc, "shape", 0.0f);
        setParam (proc, "bias", 0.45f);
        setParam (proc, "tube", 0.0f);
        setParam (proc, "tone", 1.0f);
        setParam (proc, "mix", 1.0f);
        setParam (proc, "gainMatch", 0.0f);

        juce::AudioBuffer<float> buffer (2, 48000);
        buffer.clear();
        juce::MidiBuffer midi;
        proc.processBlock (buffer, midi);

        const float mean = std::abs (computeMean (buffer, 24000));
        check (mean < 0.01f, "DC blocker removes static offset from Bias");
    }

    void testGainMatchStabilizesLoudness()
    {
        const double sr = 48000.0;
        const int totalSamples = 24000;

        auto runOnce = [&] (bool matchOn)
        {
            FilthyRichAudioProcessor proc;
            proc.prepareToPlay (sr, 512);
            setParam (proc, "input", 0.0f);
            setParam (proc, "output", 0.0f);
            setParam (proc, "drive", 16.0f);
            setParam (proc, "shape", 0.0f);
            setParam (proc, "bias", 0.0f);
            setParam (proc, "tube", 0.0f);
            setParam (proc, "tone", 1.0f);
            setParam (proc, "mix", 1.0f);
            setParam (proc, "gainMatch", matchOn ? 1.0f : 0.0f);

            juce::AudioBuffer<float> buffer (2, totalSamples);
            fillSine (buffer, sr, 100.0f, 0.2f);
            juce::MidiBuffer midi;
            proc.processBlock (buffer, midi);
            return computeRms (buffer, 16000);
        };

        juce::AudioBuffer<float> ref (2, totalSamples);
        fillSine (ref, sr, 100.0f, 0.2f);
        const float inRms = computeRms (ref, 16000);
        const float unmatchedRms = runOnce (false);
        const float matchedRms = runOnce (true);

        const float unmatchedErr = std::abs (unmatchedRms - inRms);
        const float matchedErr = std::abs (matchedRms - inRms);

        check (matchedErr < unmatchedErr * 0.25f, "Gain Match brings output RMS close to input RMS");
    }

    void testStateRoundTrip()
    {
        FilthyRichAudioProcessor writer;
        writer.prepareToPlay (48000.0, 512);
        setParam (writer, "input", -6.5f);
        setParam (writer, "drive", 12.34f);
        setParam (writer, "shape", 0.77f);
        setParam (writer, "bias", -0.25f);
        setParam (writer, "tube", 0.62f);
        setParam (writer, "tone", 0.41f);
        setParam (writer, "mix", 0.55f);
        setParam (writer, "output", 3.2f);
        setParam (writer, "gainMatch", 1.0f);
        setParam (writer, "power", 0.0f);
        setParam (writer, "oversampling", 2.0f);
        setParam (writer, "cleanSub", 1.0f);

        juce::MemoryBlock state;
        writer.getStateInformation (state);

        FilthyRichAudioProcessor reader;
        reader.setStateInformation (state.getData(), static_cast<int> (state.getSize()));

        auto near = [&] (const juce::String& id, float expected)
        {
            const float actual = reader.apvts.getRawParameterValue (id)->load();
            return std::abs (actual - expected) < 0.02f;
        };

        check (near ("input", -6.5f)
            && near ("drive", 12.34f)
            && near ("shape", 0.77f)
            && near ("bias", -0.25f)
            && near ("tube", 0.62f)
            && near ("tone", 0.41f)
            && near ("mix", 0.55f)
            && near ("output", 3.2f)
            && reader.apvts.getRawParameterValue ("gainMatch")->load() > 0.5f
            && reader.apvts.getRawParameterValue ("power")->load() < 0.5f
            && reader.apvts.getRawParameterValue ("cleanSub")->load() > 0.5f
            && reader.getActiveOversamplingFactor() == 4,
            "State save/load round-trips all parameters");
    }

    void testVariableBufferSizes()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (44100.0, 512);
        juce::MidiBuffer midi;
        bool ok = true;

        for (int blockSize : { 1, 7, 32, 64, 513, 1024 })
        {
            juce::AudioBuffer<float> buffer (2, blockSize);
            fillSine (buffer, 44100.0, 150.0f, 0.4f);
            proc.processBlock (buffer, midi);
            if (! allFinite (buffer))
                ok = false;
        }

        check (ok, "Handles variable buffer sizes (FL Studio compatibility)");
    }

    void testTransferCurveDistinctModes()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        setParam (proc, "drive", 4.0f);
        setParam (proc, "bias", 0.0f);
        setParam (proc, "tube", 0.0f);
        setParam (proc, "mix", 1.0f);

        setParam (proc, "shape", 0.0f);
        const float softMid = proc.computeTransferSample (0.25f);

        setParam (proc, "shape", 0.5f);
        const float hardMid = proc.computeTransferSample (0.25f);
        const float hardHot = proc.computeTransferSample (0.7f);

        setParam (proc, "shape", 1.0f);
        const float foldHot = proc.computeTransferSample (0.7f);

        check (std::abs (softMid - hardMid) > 0.1f && std::abs (hardHot - foldHot) > 0.1f,
               "Shape / Fold produces distinct Soft, Hard, and Wavefold curves");
    }

    void testOversamplingModes()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (48000.0, 512);
        juce::AudioBuffer<float> buffer (2, 512);
        juce::MidiBuffer midi;

        setParam (proc, "drive", 12.0f);
        setParam (proc, "shape", 1.0f);

        setParam (proc, "oversampling", 0.0f);
        fillSine (buffer, 48000.0, 440.0f, 0.5f);
        proc.processBlock (buffer, midi);
        const bool ok1x = allFinite (buffer) && proc.getLatencySamples() == 0;

        setParam (proc, "oversampling", 1.0f);
        fillSine (buffer, 48000.0, 440.0f, 0.5f);
        proc.processBlock (buffer, midi);
        const bool ok2x = allFinite (buffer) && proc.getLatencySamples() > 0;

        setParam (proc, "oversampling", 2.0f);
        fillSine (buffer, 48000.0, 440.0f, 0.5f);
        proc.processBlock (buffer, midi);
        const bool ok4x = allFinite (buffer) && proc.getLatencySamples() > 0;

        check (ok1x && ok2x && ok4x, "Oversampling 1x/2x/4x runs cleanly and reports latency");
    }

    void testPowerBypass()
    {
        FilthyRichAudioProcessor proc;
        proc.prepareToPlay (44100.0, 512);
        setParam (proc, "input", 12.0f);
        setParam (proc, "output", 12.0f);
        setParam (proc, "drive", 20.0f);
        setParam (proc, "power", 0.0f);
        settle (proc, 44100.0, 512);

        juce::AudioBuffer<float> input (2, 512);
        fillSine (input, 44100.0, 220.0f, 0.5f);
        juce::AudioBuffer<float> processed (input);
        juce::MidiBuffer midi;
        proc.processBlock (processed, midi);

        float maxDiff = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int s = 0; s < 512; ++s)
                maxDiff = juce::jmax (maxDiff, std::abs (processed.getSample (ch, s) - input.getSample (ch, s)));

        check (maxDiff < 1e-4f, "Power bypass passes dry input untouched");
    }

    void testCleanSubPreservesLowEnd()
    {
        const double sr = 48000.0;
        const int totalSamples = 8192;

        auto runSub = [&] (bool cleanSubOn)
        {
            FilthyRichAudioProcessor proc;
            proc.prepareToPlay (sr, 512);
            setParam (proc, "input", 0.0f);
            setParam (proc, "output", 0.0f);
            setParam (proc, "drive", 16.0f);
            setParam (proc, "shape", 0.5f);
            setParam (proc, "bias", 0.0f);
            setParam (proc, "tube", 0.0f);
            setParam (proc, "tone", 1.0f);
            setParam (proc, "mix", 1.0f);
            setParam (proc, "gainMatch", 0.0f);
            setParam (proc, "oversampling", 0.0f);
            setParam (proc, "cleanSub", cleanSubOn ? 1.0f : 0.0f);

            juce::AudioBuffer<float> buffer (2, totalSamples);
            fillSine (buffer, sr, 45.0f, 0.25f);
            juce::MidiBuffer midi;
            proc.processBlock (buffer, midi);
            return buffer;
        };

        juce::AudioBuffer<float> ref (2, totalSamples);
        fillSine (ref, sr, 45.0f, 0.25f);

        const auto fullBand = runSub (false);
        const auto cleanSub = runSub (true);

        const float refRms      = computeRms (ref, 4096);
        const float fullBandRms = computeRms (fullBand, 4096);
        const float cleanSubRms = computeRms (cleanSub, 4096);

        const float fullErr = std::abs (fullBandRms - refRms);
        const float cleanErr = std::abs (cleanSubRms - refRms);

        check (cleanErr < fullErr * 0.6f,
               "Clean Sub preserves 45 Hz sub fundamental under heavy drive");
    }
}

int main()
{
    juce::ScopedJuceInitialiser_GUI init;

    testFiniteUnderExtremeSettings();
    testDryPassThrough();
    testDcBlockerRemovesBiasOffset();
    testGainMatchStabilizesLoudness();
    testStateRoundTrip();
    testVariableBufferSizes();
    testTransferCurveDistinctModes();
    testOversamplingModes();
    testPowerBypass();
    testCleanSubPreservesLowEnd();

    std::cout << "\nFinished with " << failures << " failure(s).\n";
    return failures == 0 ? 0 : 1;
}
