#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/** Minimal editor: one rotary gain slider with a dB read-out. */
class TrialGainAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit TrialGainAudioProcessorEditor (TrialGainAudioProcessor& processor);
    ~TrialGainAudioProcessorEditor() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;

    TrialGainAudioProcessor& audioProcessor;

    juce::Label  titleLabel;
    juce::Slider gainSlider;
    juce::Label  valueLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrialGainAudioProcessorEditor)
};
