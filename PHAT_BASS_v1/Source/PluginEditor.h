#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class PhatBassAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit PhatBassAudioProcessorEditor (PhatBassAudioProcessor&);
    ~PhatBassAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    PhatBassAudioProcessor& processor;
    juce::Label title, subtitle;
    juce::Slider phat, throat, sizzle, grit, wobble, sub, output;
    juce::Label labels[7];
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> attachments[7];

    void setupKnob (juce::Slider&, juce::Label&, const juce::String&, const char*);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PhatBassAudioProcessorEditor)
};
