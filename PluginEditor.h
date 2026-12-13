#pragma once

#include "PluginProcessor.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    AudioPluginAudioProcessor& processorRef;

    juce::Slider _freq_slider{};
    juce::AudioProcessorValueTreeState::SliderAttachment _freq_attach{processorRef.apvts, "freq", _freq_slider};
    juce::Slider _amnt_slider{};
    juce::AudioProcessorValueTreeState::SliderAttachment _amnt_attach{processorRef.apvts, "amnt", _amnt_slider};
    juce::Slider _width_slider{};
    juce::AudioProcessorValueTreeState::SliderAttachment _width_attach{processorRef.apvts, "width", _width_slider};    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
