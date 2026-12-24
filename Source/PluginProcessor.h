#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

/** Reduces the sample rate without the usual aliasing grit:
    a 6th-order Butterworth low-pass at 0.44 x the target rate, then sampling at
    the target rate, then straight-line interpolation back up to the host rate. */
class CleanDownsamplerProcessor : public juce::AudioProcessor
{
public:
    CleanDownsamplerProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                        { return true; }

    const juce::String getName() const override            { return JucePlugin_Name; }
    bool acceptsMidi() const override                      { return false; }
    bool producesMidi() const override                     { return false; }
    double getTailLengthSeconds() const override           { return 0.0; }

    int getNumPrograms() override                          { return 1; }
    int getCurrentProgram() override                       { return 0; }
    void setCurrentProgram (int) override                  {}
    const juce::String getProgramName (int) override       { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    static constexpr int order = 6, sections = order / 2;
    static constexpr double cutoffRatio = 0.44;

    void setTargetRate (float hz);

    struct Channel
    {
        std::array<juce::dsp::IIR::Filter<float>, sections> filters;
        float previous = 0.0f, current = 0.0f;      // the last two samples at the target rate
    };

    std::vector<Channel> channels;
    std::atomic<float>* target = nullptr;
    double hostRate = 44100.0, phase = 0.0, step = 1.0;
    float appliedRate = -1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CleanDownsamplerProcessor)
};
