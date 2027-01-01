
#include "PluginEditor.h"

namespace
{
    const juce::Colour ink   (0xff211b35);
    const juce::Colour panel (0xff302744);
    const juce::Colour pink  (0xffff83b8);
    const juce::Colour pale  (0xffffe5f0);
    const juce::Colour lilac (0xffbda6ff);
}

SakuraCrushAudioProcessorEditor::SakuraCrushAudioProcessorEditor (SakuraCrushAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (720, 470);

    title.setText ("SAKURA CRUSH", juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (29.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, pale);
    addAndMakeVisible (title);

    subtitle.setText ("BITCRUSHER  //  DIGITAL HEARTBREAK", juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    subtitle.setColour (juce::Label::textColourId, lilac);
    addAndMakeVisible (subtitle);

    styleSlider (rate, rateLabel, "SAMPLE RATE");
    styleSlider (drive, driveLabel, "DRIVE");
    styleSlider (mix, mixLabel, "MIX");
    styleSlider (output, outputLabel, "OUTPUT");

    rate.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    rate.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
    rate.setTextValueSuffix (" Hz");

    drive.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    drive.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
    drive.setTextValueSuffix (" dB");

    mix.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    mix.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
    mix.setTextValueSuffix (" %");

    output.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    output.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
    output.setTextValueSuffix (" dB");

    bits.addItemList (
        {
            "1 bit", "2 bit", "3 bit", "4 bit",
            "5 bit", "6 bit", "7 bit", "8 bit",
            "9 bit", "10 bit", "11 bit", "12 bit",
            "13 bit", "14 bit", "15 bit", "16 bit"
        },
        1
    );

    bits.setColour (juce::ComboBox::backgroundColourId, panel);
    bits.setColour (juce::ComboBox::textColourId, pale);
    bits.setColour (juce::ComboBox::outlineColourId, pink);
    addAndMakeVisible (bits);

    bitsLabel.setText ("BIT DEPTH", juce::dontSendNotification);
    bitsLabel.setColour (juce::Label::textColourId, pink);
    bitsLabel.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    addAndMakeVisible (bitsLabel);

    preset.addItemList (
        {
            "SELECT PRESET...",
            "DRUM CRUNCH",
            "VOCAL ANIME",
            "DIGITAL LEAD",
            "GLITCH BLOOM",
            "TOTAL DESTROY"
        },
        1
    );

    preset.setColour (juce::ComboBox::backgroundColourId, panel);
    preset.setColour (juce::ComboBox::textColourId, pale);
    preset.setColour (juce::ComboBox::outlineColourId, lilac);
    addAndMakeVisible (preset);

    preset.onChange = [this]
    {
        if (preset.getSelectedId() > 1)
            audioProcessor.loadPreset (preset.getSelectedId() - 2);
    };

    auto& v = audioProcessor.parameters;

    rateAttach = std::make_unique<SliderAttachment> (v, "rate", rate);
    driveAttach = std::make_unique<SliderAttachment> (v, "drive", drive);
    mixAttach = std::make_unique<SliderAttachment> (v, "mix", mix);
    outputAttach = std::make_unique<SliderAttachment> (v, "output", output);
    bitsAttach = std::make_unique<ComboAttachment> (v, "bits", bits);
}

void SakuraCrushAudioProcessorEditor::styleSlider (
    juce::Slider& s,
    juce::Label& l,
    const juce::String& name)
{
    s.setColour (juce::Slider::rotarySliderFillColourId, pink);
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff5d4b70));
    s.setColour (juce::Slider::thumbColourId, pale);
    s.setColour (juce::Slider::textBoxTextColourId, pale);
    s.setColour (juce::Slider::textBoxBackgroundColourId, panel);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

    addAndMakeVisible (s);

    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    l.setColour (juce::Label::textColourId, pink);

    addAndMakeVisible (l);
}

void SakuraCrushAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (ink);

    // Background grid
    g.setColour (juce::Colour (0xff3a2a4d));

    for (int x = 0; x < getWidth(); x += 28)
        g.drawVerticalLine (x, 0.0f, (float) getHeight());

    for (int y = 0; y < getHeight(); y += 28)
        g.drawHorizontalLine (y, 0.0f, (float) getWidth());

    // Main panel
    g.setColour (panel);
    g.fillRoundedRectangle (18, 92, 684, 350, 18);

    g.setColour (pink.withAlpha (0.18f));
    g.drawRoundedRectangle (18, 92, 684, 350, 18, 2.0f);

    // Anime mascot
    g.setColour (juce::Colour (0xffffc5dc));
    g.fillEllipse (535, 118, 112, 112);

    g.setColour (juce::Colour (0xff3b294d));

    juce::Path hair;
    hair.addEllipse (527, 110, 128, 124);
    g.fillPath (hair);

    g.setColour (juce::Colour (0xffffd9e8));
    g.fillEllipse (544, 132, 94, 96);

    // Hair fringe
    g.setColour (juce::Colour (0xfff08ab5));

    juce::Path fringe;
    fringe.startNewSubPath (542, 160);
    fringe.quadraticTo (560, 112, 614, 139);
    fringe.quadraticTo (634, 151, 638, 174);
    fringe.quadraticTo (603, 157, 580, 172);
    fringe.quadraticTo (560, 160, 542, 180);
    fringe.closeSubPath();

    g.fillPath (fringe);

    // Eyes
    g.setColour (ink);
    g.fillEllipse (565, 177, 9, 13);
    g.fillEllipse (607, 177, 9, 13);

    g.setColour (juce::Colours::white);
    g.fillEllipse (568, 179, 3, 4);
    g.fillEllipse (610, 179, 3, 4);

    // Smile: JUCE Path instead of nonexistent Graphics::drawArc
    g.setColour (juce::Colour (0xffff9fbd));

    juce::Path smile;
    smile.addArc (583.0f, 193.0f, 20.0f, 12.0f, 0.2f, 2.7f, true);
    g.strokePath (smile, juce::PathStrokeType (2.0f));

    // Decorative hair accessories
    g.setColour (lilac);
    g.drawLine (537, 125, 518, 105, 3.0f);
    g.drawLine (641, 127, 661, 108, 3.0f);

    // Footer
    g.setColour (pale);
    g.setFont (juce::Font (juce::FontOptions (10.0f)));

    g.drawText (
        "SAMPLE RATE REDUCTION // QUANTIZE // DESTROY",
        34, 415, 420, 16,
        juce::Justification::left
    );

    g.setColour (pink);
    g.drawText ("✦", 670, 30, 20, 20, juce::Justification::centred);
}

void SakuraCrushAudioProcessorEditor::resized()
{
    title.setBounds (24, 18, 330, 38);
    subtitle.setBounds (27, 56, 340, 20);
    preset.setBounds (390, 35, 285, 30);

    bitsLabel.setBounds (45, 115, 130, 20);
    bits.setBounds (45, 140, 130, 30);

    rateLabel.setBounds (40, 215, 140, 20);
    rate.setBounds (45, 235, 130, 145);

    driveLabel.setBounds (190, 215, 140, 20);
    drive.setBounds (195, 235, 130, 145);

    mixLabel.setBounds (345, 215, 140, 20);
    mix.setBounds (350, 235, 130, 145);

    outputLabel.setBounds (500, 270, 140, 20);
    output.setBounds (505, 290, 130, 125);
}
