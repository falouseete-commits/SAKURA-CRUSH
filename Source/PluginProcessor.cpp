#include "PluginProcessor.h"
#include "PluginEditor.h"

SakuraCrushAudioProcessor::SakuraCrushAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "SAKURA_STATE", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout SakuraCrushAudioProcessor::createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using APChoice = juce::AudioParameterChoice;
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add (std::make_unique<APChoice>("bits", "BIT DEPTH", juce::StringArray{"1 bit","2 bit","3 bit","4 bit","5 bit","6 bit","7 bit","8 bit","9 bit","10 bit","11 bit","12 bit","13 bit","14 bit","15 bit","16 bit"}, 7));
    p.add (std::make_unique<APF>("rate", "SAMPLE RATE", juce::NormalisableRange<float>(500.0f, 44100.0f, 1.0f, 0.35f), 11025.0f));
    p.add (std::make_unique<APF>("drive", "DRIVE", juce::NormalisableRange<float>(0.0f, 24.0f, 0.01f), 0.0f));
    p.add (std::make_unique<APF>("mix", "MIX", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 35.0f));
    p.add (std::make_unique<APF>("output", "OUTPUT", juce::NormalisableRange<float>(-24.0f, 12.0f, 0.01f), 0.0f));
    return p;
}

void SakuraCrushAudioProcessor::prepareToPlay (double sampleRate, int)
{
    hostRate = sampleRate; phase = 0.0; held[0] = held[1] = 0.0f;
}

void SakuraCrushAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int bits = 1 + (int) parameters.getRawParameterValue("bits")->load();
    const float rate = parameters.getRawParameterValue("rate")->load();
    const float drive = parameters.getRawParameterValue("drive")->load();
    const float mix = parameters.getRawParameterValue("mix")->load() * 0.01f;
    const float out = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("output")->load());
    const double increment = juce::jlimit(0.0001, 1.0, (double) rate / hostRate);
    const float steps = std::pow(2.0f, (float) bits - 1.0f);
    const float driveGain = juce::Decibels::decibelsToGain(drive);
    const int channels = buffer.getNumChannels();
    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        float last = held[juce::jmin(ch, 1)];
        double localPhase = phase;
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float dry = data[i];
            localPhase += increment;
            if (localPhase >= 1.0)
            {
                localPhase -= 1.0;
                const float driven = std::tanh(dry * driveGain);
                last = std::round(driven * steps) / steps;
            }
            data[i] = (dry + (last - dry) * mix) * out;
        }
        held[juce::jmin(ch, 1)] = last;
        if (ch == 0) phase = localPhase;
    }
}

void SakuraCrushAudioProcessor::loadPreset (int index)
{
    struct Preset { float bits, rate, drive, mix, output; };
    static constexpr Preset presets[] = {
        {7, 9000, 5.0f, 48.0f, 0.0f},   // Drum Crunch: 8 bit
        {10, 16000, 1.5f, 24.0f, 0.0f}, // Vocal: 11 bit
        {7, 12000, 3.0f, 38.0f, 0.0f},  // Lead: 8 bit
        {4, 4200, 10.0f, 55.0f, -1.0f}, // Glitch
        {1, 1800, 18.0f, 100.0f, -3.0f} // Destroy
    };
    index = juce::jlimit(0, 4, index);
    const auto& x = presets[index];
    parameters.getParameter("bits")->setValueNotifyingHost(x.bits / 15.0f);
    parameters.getParameter("rate")->setValueNotifyingHost(parameters.getParameterRange("rate").convertTo0to1(x.rate));
    parameters.getParameter("drive")->setValueNotifyingHost(parameters.getParameterRange("drive").convertTo0to1(x.drive));
    parameters.getParameter("mix")->setValueNotifyingHost(parameters.getParameterRange("mix").convertTo0to1(x.mix));
    parameters.getParameter("output")->setValueNotifyingHost(parameters.getParameterRange("output").convertTo0to1(x.output));
}

void SakuraCrushAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState(); auto xml = state.createXml(); copyXmlToBinary(*xml, dest);
}
void SakuraCrushAudioProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size)) if (xml->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* SakuraCrushAudioProcessor::createEditor() { return new SakuraCrushAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SakuraCrushAudioProcessor(); }
