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
    juce::Label title, subtitle, soundHeading, envelopeHeading, sequencerHeading;
    juce::Slider phat, throat, formant, sizzle, grit, wobble, sub, output;
    juce::Slider attack, decay, sustain, release;
    juce::Label labels[12];
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> attachments[12];
    juce::ToggleButton sequencerEnable { "SEQUENCER ON" };
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<ButtonAttachment> sequencerAttachment;
    juce::ToggleButton steps[16];
    std::unique_ptr<ButtonAttachment> stepAttachments[16];

    void setupKnob (juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PhatBassAudioProcessorEditor)
};
