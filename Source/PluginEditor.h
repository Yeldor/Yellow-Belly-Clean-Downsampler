#pragma once

#include "PluginProcessor.h"
#include "BrandBar.h"

class RubberBlueLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float position,
                           float startAngle, float endAngle, juce::Slider&) override;
};

class CleanDownsamplerEditor : public juce::AudioProcessorEditor
{
public:
    static constexpr int faceW = 420, faceH = 320;

    explicit CleanDownsamplerEditor (CleanDownsamplerProcessor&);
    ~CleanDownsamplerEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    RubberBlueLookAndFeel look;
    juce::Slider knob;
    juce::Label readout;
    juce::AudioProcessorValueTreeState::SliderAttachment attachment;
    brandkit::BrandBar brand;
    juce::TooltipWindow tooltips { this, 700 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CleanDownsamplerEditor)
};
