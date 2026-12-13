#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    juce::ignoreUnused (processorRef);
    
    addAndMakeVisible(_freq_slider);
    addAndMakeVisible(_amnt_slider);
    addAndMakeVisible(_width_slider);
    
    setSize (300, 300);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (juce::Colours::white);

    g.setColour (juce::Colours::black);
    // g.setFont (15.0f);
    // g.drawFittedText ("TRANSMISSION", getLocalBounds(), juce::Justification::centred, 1);
}

void AudioPluginAudioProcessorEditor::resized()
{
    _freq_slider.setBounds(20, 50, getWidth() - 20, 20);
    _amnt_slider.setBounds(20, 100, getWidth() - 20, 20);
    _width_slider.setBounds(20, 150, getWidth() - 20, 20);    
}
