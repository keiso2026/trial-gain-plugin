#pragma once

#include <JuceHeader.h>

//==============================================================================
/** Simple stereo gain utility.

    One automatable parameter: "Gain" in dB (-60 .. +12 dB, default 0 dB).
    The gain is smoothed per-sample to avoid zipper noise.
*/
class TrialGainAudioProcessor final : public juce::AudioProcessor
{
public:
    TrialGainAudioProcessor();
    ~TrialGainAudioProcessor() override;

    //==========================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==========================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //==========================================================================
    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override  { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    //==========================================================================
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    //==========================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==========================================================================
    juce::AudioProcessorValueTreeState& getValueTreeState() { return apvts; }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    static constexpr const char* gainParameterID = "gain";

private:
    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float>* gainParameter = nullptr;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedGain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrialGainAudioProcessor)
};
