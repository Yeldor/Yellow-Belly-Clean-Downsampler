#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        juce::NormalisableRange<float> range (20.0f, 44100.0f, 1.0f);
        range.setSkewForCentre (2000.0f);

        return { std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { "targetRate", 1 }, "Target Rate", range, 44100.0f,
            juce::AudioParameterFloatAttributes().withLabel ("Hz").withStringFromValueFunction (
                [] (float v, int) { return juce::String (juce::roundToInt (v)); })) };
    }
}

CleanDownsamplerProcessor::CleanDownsamplerProcessor()
    : AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createLayout())
{
    target = apvts.getRawParameterValue ("targetRate");
}

bool CleanDownsamplerProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo())
        && out == layouts.getMainInputChannelSet();
}

void CleanDownsamplerProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    hostRate = sampleRate;
    phase = 0.0;
    appliedRate = -1.0f;

    channels.clear();
    channels.resize ((size_t) juce::jmax (1, getTotalNumOutputChannels()));
    for (auto& c : channels)
        for (auto& f : c.filters)
        {
            f.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass (sampleRate, 1000.0f);
            f.prepare ({ sampleRate, (juce::uint32) juce::jmax (1, samplesPerBlock), 1 });
        }

    setTargetRate (target->load());
}

void CleanDownsamplerProcessor::setTargetRate (float hz)
{
    if (juce::exactlyEqual (hz, appliedRate)) return;
    appliedRate = hz;

    // Asking for more than the project's own rate means "leave the rate alone".
    const double rate = juce::jmin ((double) hz, hostRate);
    step = rate / hostRate;

    for (int i = 0; i < sections; ++i)
    {
        const double q = 1.0 / (2.0 * std::cos ((2.0 * i + 1.0) * juce::MathConstants<double>::pi / (2.0 * order)));
        // Worked out in double, run in float: at low rates the poles sit so close to
        // 1.0 that float maths here would audibly move the cutoff.
        const auto exact = juce::dsp::IIR::ArrayCoefficients<double>::makeLowPass (hostRate, rate * cutoffRatio, q);
        std::array<float, 6> coefficients;
        std::transform (exact.begin(), exact.end(), coefficients.begin(), [] (double v) { return (float) v; });
        for (auto& c : channels)
            *c.filters[(size_t) i].coefficients = coefficients;     // same order as before, so no allocation
    }
}

void CleanDownsamplerProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    setTargetRate (target->load());

    const int numSamples = buffer.getNumSamples();
    const int numChannels = juce::jmin (buffer.getNumChannels(), (int) channels.size());
    double endPhase = phase;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto& c = channels[(size_t) ch];
        auto* data = buffer.getWritePointer (ch);
        double p = phase;

        for (int i = 0; i < numSamples; ++i)
        {
            float x = data[i];
            for (auto& f : c.filters) x = f.processSample (x);

            p += step;
            if (p >= 1.0)
            {
                p -= 1.0;
                c.previous = c.current;
                c.current = x;
            }
            data[i] = c.previous + (c.current - c.previous) * (float) p;
        }
        endPhase = p;
    }
    phase = endPhase;
}

juce::AudioProcessorEditor* CleanDownsamplerProcessor::createEditor() { return new CleanDownsamplerEditor (*this); }

void CleanDownsamplerProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void CleanDownsamplerProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size); xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new CleanDownsamplerProcessor(); }
