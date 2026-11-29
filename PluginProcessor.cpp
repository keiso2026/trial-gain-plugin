#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrialGainAudioProcessor::TrialGainAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    gainParameter = apvts.getRawParameterValue (gainParameterID);
}

TrialGainAudioProcessor::~TrialGainAudioProcessor() = default;

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout TrialGainAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Gain: -60 dB .. +12 dB, default 0 dB.
    auto range = juce::NormalisableRange<float> (-60.0f, 12.0f, 0.1f);
    range.setSkewForCentre (0.0f);

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { gainParameterID, 1 },
        "Gain",
        range,
        0.0f,
        juce::AudioParameterFloatAttributes()
            .withLabel ("dB")
            .withStringFromValueFunction ([] (float value, int)
            {
                return juce::String (value, 1) + " dB";
            })));

    return layout;
}

//==============================================================================
void TrialGainAudioProcessor::prepareToPlay (double sampleRate, int)
{
    // Smooth gain changes over ~20 ms to avoid zipper noise.
    smoothedGain.reset (sampleRate, 0.02);
    smoothedGain.setCurrentAndTargetValue (
        juce::Decibels::decibelsToGain (gainParameter->load()));
}

void TrialGainAudioProcessor::releaseResources() {}

bool TrialGainAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in  = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();

    // Only mono/stereo, and input must match output.
    if (in != out)
        return false;

    return in == juce::AudioChannelSet::mono()
        || in == juce::AudioChannelSet::stereo();
}

void TrialGainAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                            juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Clear any extra output channels (in case the host gives us more outputs than inputs).
    for (auto i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    smoothedGain.setTargetValue (juce::Decibels::decibelsToGain (gainParameter->load()));

    const auto numChannels = buffer.getNumChannels();
    const auto numSamples  = buffer.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const auto gain = smoothedGain.getNextValue();

        for (int channel = 0; channel < numChannels; ++channel)
            buffer.getWritePointer (channel)[sample] *= gain;
    }
}

//==============================================================================
juce::AudioProcessorEditor* TrialGainAudioProcessor::createEditor()
{
    return new TrialGainAudioProcessorEditor (*this);
}

//==============================================================================
void TrialGainAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto state = apvts.copyState(); state.isValid())
    {
        std::unique_ptr<juce::XmlElement> xml (state.createXml());
        copyXmlToBinary (*xml, destData);
    }
}

void TrialGainAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));

    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TrialGainAudioProcessor();
}
