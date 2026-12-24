#include "PluginEditor.h"

using namespace juce;

namespace
{
    const Colour blue { 0xff5f97d8 }, blueText { 0xff6fa8e8 }, white { 0xffeef4ff };
    Font bold (float h, float kerning = 0.0f) { return Font (FontOptions (h, Font::bold)).withExtraKerningFactor (kerning); }
}

void RubberBlueLookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float position, float startAngle, float endAngle, Slider&)
{
    const auto area = Rectangle<int> (x, y, w, h).toFloat();
    const auto c = area.getCentre();
    const float outer = jmin (area.getWidth(), area.getHeight()) * 0.5f - 11.0f;
    const float angle = startAngle + position * (endAngle - startAngle);

    // track, then the lit part
    Path track, lit;
    track.addCentredArc (c.x, c.y, outer, outer, 0.0f, startAngle, endAngle, true);
    lit.addCentredArc (c.x, c.y, outer, outer, 0.0f, startAngle, angle, true);
    g.setColour (Colour (0xff17263c));
    g.strokePath (track, PathStrokeType (16.0f, PathStrokeType::curved, PathStrokeType::rounded));
    g.setGradientFill (ColourGradient (Colour (0xff6aa0de), c.x + outer, c.y - outer, Colour (0xff3f74b0), c.x - outer, c.y + outer, false));
    g.strokePath (lit, PathStrokeType (10.0f, PathStrokeType::curved, PathStrokeType::rounded));

    // rubber body with a soft highlight
    const float r = outer - 9.0f;
    const auto body = Rectangle<float> (r * 2.0f, r * 2.0f).withCentre (c);
    g.setGradientFill (ColourGradient (Colour (0xff2c4260), c.x, body.getY(), Colour (0xff111b29), c.x, body.getBottom(), false));
    g.fillEllipse (body);
    g.setColour (Colour (0xff3a5475));
    g.drawEllipse (body, 1.0f);
    g.setColour (Colours::white.withAlpha (0.05f));
    g.fillEllipse (body.withSizeKeepingCentre (r * 1.88f, r * 0.85f).translated (0.0f, -r * 0.52f));

    // pointer and hub
    const auto tip = c.getPointOnCircumference (r * 0.92f, angle), base = c.getPointOnCircumference (r * 0.16f, angle);
    g.setColour (Colour (0xffdceaff));
    g.drawLine ({ base, tip }, 4.0f);
    g.setColour (Colour (0xff101a28));
    g.fillEllipse (Rectangle<float> (20.0f, 20.0f).withCentre (c));
    g.setColour (blue);
    g.fillEllipse (Rectangle<float> (17.0f, 17.0f).withCentre (c));
}

//==============================================================================
CleanDownsamplerEditor::CleanDownsamplerEditor (CleanDownsamplerProcessor& p)
    : AudioProcessorEditor (p), attachment (p.apvts, "targetRate", knob)
{
    knob.setLookAndFeel (&look);
    knob.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
    knob.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
    knob.setDoubleClickReturnValue (true, 44100.0);
    knob.setTooltip ("Drag to set the rate. Double-click for 44100 Hz.");
    addAndMakeVisible (knob);

    readout.setJustificationType (Justification::centred);
    readout.setFont (Font (FontOptions (14.0f)));
    readout.setColour (Label::textColourId, white);
    readout.setEditable (true);
    readout.setTooltip ("Click to type an exact rate");
    readout.onTextChange = [this]
    {
        if (const auto v = readout.getText().retainCharacters ("0123456789.").getDoubleValue(); v > 0.0)
            knob.setValue (v, sendNotificationSync);
        knob.onValueChange();
    };
    addAndMakeVisible (readout);
    knob.onValueChange = [this] { readout.setText (String (roundToInt (knob.getValue())) + " Hz", dontSendNotification); };
    knob.onValueChange();

    addAndMakeVisible (brand);
    setSize (faceW, faceH + brandkit::BrandBar::height);
}

CleanDownsamplerEditor::~CleanDownsamplerEditor() { knob.setLookAndFeel (nullptr); }

void CleanDownsamplerEditor::resized()
{
    knob.setBounds (Rectangle<int> (200, 200).withCentre ({ faceW / 2, 190 }));
    readout.setBounds (faceW / 2 - 70, 294, 140, 20);
    brand.setBounds (0, faceH, faceW, brandkit::BrandBar::height);
}

void CleanDownsamplerEditor::paint (Graphics& g)
{
    const auto face = Rectangle<int> (faceW, faceH).toFloat();
    g.setGradientFill (ColourGradient (Colour (0xff2b3a52), 0.0f, 0.0f, Colour (0xff141d29), 0.0f, face.getBottom(), false));
    g.fillRect (face);
    g.setColour (Colour (0xff3a4f70));
    g.drawRect (face, 1.0f);

    g.setColour (white);
    g.setFont (bold (18.0f, 0.03f));
    g.drawText ("CLEAN  DOWNSAMPLER", 0, 7, faceW, 22, Justification::centred);
    g.setColour (Colour (0xff8795ad));
    g.setFont (Font (FontOptions (12.0f)));
    g.drawText ("rubber-blue resampler", 0, 35, faceW, 16, Justification::centred);
    g.setColour (blue.withAlpha (0.6f));
    g.fillRect (80, 56, 260, 1);
    g.setColour (blueText);
    g.setFont (bold (11.5f));
    g.drawText ("TARGET RATE", 0, 66, faceW, 14, Justification::centred);

    const Rectangle<float> well (18.0f, 80.0f, 384.0f, 212.0f);
    g.setGradientFill (ColourGradient (Colour (0xff10172a), 0.0f, well.getY(), Colour (0xff080c12), 0.0f, well.getBottom(), false));
    g.fillRoundedRectangle (well, 7.0f);
    g.setColour (Colour (0xff24344c));
    g.drawRoundedRectangle (well.reduced (0.5f), 7.0f, 1.0f);
    g.setColour (Colour (0xff0a0f16));
    g.fillEllipse (Rectangle<float> (328.0f, 194.0f).withCentre ({ faceW * 0.5f, 191.0f }));
}
