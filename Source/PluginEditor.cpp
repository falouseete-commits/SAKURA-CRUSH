
#include "PluginEditor.h"
#include <BinaryData.h>

namespace
{
    const juce::Colour ink   (0xff211329);
    const juce::Colour panel (0xe622102b);
    const juce::Colour pink  (0xffff83c5);
    const juce::Colour pale  (0xffffe5f3);
    const juce::Colour lilac (0xffc7a2ff);
}

SakuraCrushAudioProcessorEditor::SakuraCrushAudioProcessorEditor (
    SakuraCrushAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (900, 506);

    title.setText ("SAKURA CRUSH", juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, pale);
    addAndMakeVisible (title);

    subtitle.setText ("BITCRUSHER  //  DIGITAL HEARTBREAK",
                      juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    subtitle.setColour (juce::Label::textColourId, lilac);
    addAndMakeVisible (subtitle);

    styleSlider (rate, rateLabel, "SAMPLE RATE");
    styleSlider (drive, driveLabel, "DRIVE");
    styleSlider (mix, mixLabel, "MIX");
    styleSlider (output, outputLabel, "OUTPUT");

    for (auto* s : { &rate, &drive, &mix, &output })
    {
        s->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 92, 22);
    }

    rate.setTextValueSuffix (" Hz");
    drive.setTextValueSuffix (" dB");
    mix.setTextValueSuffix (" %");
    output.setTextValueSuffix (" dB");

    bits.addItemList (
        { "1 bit", "2 bit", "3 bit", "4 bit", "5 bit", "6 bit",
          "7 bit", "8 bit", "9 bit", "10 bit", "11 bit", "12 bit",
          "13 bit", "14 bit", "15 bit", "16 bit" }, 1);

    bits.setColour (juce::ComboBox::backgroundColourId,
                    juce::Colour (0xff321b3c));
    bits.setColour (juce::ComboBox::textColourId, pale);
    bits.setColour (juce::ComboBox::outlineColourId, pink);
    addAndMakeVisible (bits);

    bitsLabel.setText ("BIT DEPTH", juce::dontSendNotification);
    bitsLabel.setColour (juce::Label::textColourId, pink);
    bitsLabel.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    addAndMakeVisible (bitsLabel);

    preset.addItemList (
        { "SELECT PRESET...", "DRUM CRUNCH", "VOCAL ANIME",
          "DIGITAL LEAD", "GLITCH BLOOM", "TOTAL DESTROY" }, 1);

    preset.setColour (juce::ComboBox::backgroundColourId,
                      juce::Colour (0xff321b3c));
    preset.setColour (juce::ComboBox::textColourId, pale);
    preset.setColour (juce::ComboBox::outlineColourId, lilac);
    addAndMakeVisible (preset);

    preset.onChange = [this]
    {
        if (preset.getSelectedId() > 1)
            audioProcessor.loadPreset (preset.getSelectedId() - 2);
    };

    auto& v = audioProcessor.parameters;

    rateAttach   = std::make_unique<SliderAttachment> (v, "rate", rate);
    driveAttach  = std::make_unique<SliderAttachment> (v, "drive", drive);
    mixAttach    = std::make_unique<SliderAttachment> (v, "mix", mix);
    outputAttach = std::make_unique<SliderAttachment> (v, "output", output);
    bitsAttach   = std::make_unique<ComboAttachment> (v, "bits", bits);
}

void SakuraCrushAudioProcessorEditor::styleSlider (
    juce::Slider& s,
    juce::Label& l,
    const juce::String& name)
{
    s.setColour (juce::Slider::rotarySliderFillColourId, pink);
    s.setColour (juce::Slider::rotarySliderOutlineColourId,
                 juce::Colour (0xff79506f));
    s.setColour (juce::Slider::thumbColourId, pale);
    s.setColour (juce::Slider::textBoxTextColourId, pale);
    s.setColour (juce::Slider::textBoxBackgroundColourId,
                 juce::Colour (0xff321b3c));
    s.setColour (juce::Slider::textBoxOutlineColourId,
                 pink.withAlpha (0.65f));

    addAndMakeVisible (s);

    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    l.setColour (juce::Label::textColourId, pale);
    addAndMakeVisible (l);
}

void SakuraCrushAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (ink);

    // Embedded anime artwork
    static const auto background = juce::ImageCache::getFromMemory (
        BinaryData::sakura_bg_png,
        BinaryData::sakura_bg_pngSize
    );

    if (background.isValid())
    {
        g.drawImage (background, getLocalBounds().toFloat());
    }

    // Translucent control panel
    g.setColour (juce::Colour (0xd91b1028));
    g.fillRoundedRectangle (22.0f, 115.0f, 560.0f, 350.0f, 15.0f);

    g.setColour (pink.withAlpha (0.75f));
    g.drawRoundedRectangle (22.0f, 115.0f, 560.0f, 350.0f, 15.0f, 1.5f);

    g.setColour (pale.withAlpha (0.9f));
    g.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
    g.drawText (
        "SAMPLE RATE REDUCTION  //  QUANTIZE  //  DESTROY",
        40, 474, 520, 16, juce::Justification::left
    );

    g.setColour (pink);
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText ("yeyoke", 755, 472, 105, 20, juce::Justification::right);
}

void SakuraCrushAudioProcessorEditor::resized()
{
    title.setBounds (30, 18, 390, 40);
    subtitle.setBounds (34, 59, 390, 22);
    preset.setBounds (445, 42, 285, 32);

    bitsLabel.setBounds (48, 132, 145, 20);
    bits.setBounds (48, 155, 145, 32);

    rateLabel.setBounds (35, 220, 125, 20);
    rate.setBounds (32, 240, 130, 155);

    driveLabel.setBounds (170, 220, 125, 20);
    drive.setBounds (167, 240, 130, 155);

    mixLabel.setBounds (305, 220, 125, 20);
    mix.setBounds (302, 240, 130, 155);

    outputLabel.setBounds (440, 220, 125, 20);
    output.setBounds (437, 240, 130, 155);
}
