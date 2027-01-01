#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class SakuraCrushAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit SakuraCrushAudioProcessorEditor (SakuraCrushAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    SakuraCrushAudioProcessor& audioProcessor;
    juce::Slider rate, drive, mix, output;
    juce::ComboBox bits, preset;
    juce::Label rateLabel, driveLabel, mixLabel, outputLabel, bitsLabel, title, subtitle;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    std::unique_ptr<SliderAttachment> rateAttach, driveAttach, mixAttach, outputAttach;
    std::unique_ptr<ComboAttachment> bitsAttach;
    void styleSlider(juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SakuraCrushAudioProcessorEditor)
};
