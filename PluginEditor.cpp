#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrialGainAudioProcessorEditor::TrialGainAudioProcessorEditor (TrialGainAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    titleLabel.setText ("TrialGain", juce::dontSendNotification);
    titleLabel.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, juce::Colours::whitesmoke);
    titleLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (titleLabel);

    gainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    gainSlider.setColour (juce::Slider::rotarySliderFillColourId,   juce::Colour (0xff4da3ff));
    gainSlider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff3a3a3a));
    gainSlider.setColour (juce::Slider::thumbColourId,              juce::Colours::whitesmoke);
    addAndMakeVisible (gainSlider);

    gainAttachment = std::make_unique<SliderAttachment> (
        audioProcessor.getValueTreeState(),
        TrialGainAudioProcessor::gainParameterID,
        gainSlider);

    valueLabel.setFont (juce::FontOptions (16.0f));
    valueLabel.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
    valueLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (valueLabel);

    setSize (280, 320);
    startTimerHz (20);
}

TrialGainAudioProcessorEditor::~TrialGainAudioProcessorEditor()
{
    stopTimer();
}

//==============================================================================
void TrialGainAudioProcessorEditor::timerCallback()
{
    const auto gainDb = audioProcessor.getValueTreeState()
                            .getRawParameterValue (TrialGainAudioProcessor::gainParameterID)
                            ->load();

    valueLabel.setText ("Gain: " + juce::String (gainDb, 1) + " dB",
                        juce::dontSendNotification);
}

void TrialGainAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff202024));
}

void TrialGainAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (16);

    titleLabel.setBounds (area.removeFromTop (32));
    area.removeFromTop (8);
    valueLabel.setBounds (area.removeFromBottom (28));
    area.removeFromBottom (8);
    gainSlider.setBounds (area);
}
