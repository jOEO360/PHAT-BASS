#include "PluginEditor.h"

PhatBassAudioProcessorEditor::PhatBassAudioProcessorEditor (PhatBassAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (680, 390);
    title.setText ("PHAT BASS", juce::dontSendNotification);
    title.setFont (juce::Font (juce::Font::getDefaultSansSerifFontName(), 34.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, juce::Colour (0xffffa33b));
    addAndMakeVisible (title);

    subtitle.setText ("FREE PARTY ELECTRO  /  SAW BASS SYNTH", juce::dontSendNotification);
    subtitle.setFont (juce::Font (13.0f, juce::Font::bold));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffb9bec5));
    addAndMakeVisible (subtitle);

    const char* ids[] = { "PHAT", "THROAT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "OUTPUT" };
    juce::Slider* sliders[] = { &phat, &throat, &sizzle, &grit, &wobble, &sub, &output };
    const juce::String names[] = { "PHAT", "THROAT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "LEVEL" };

    for (int i = 0; i < 7; ++i)
    {
        setupKnob (*sliders[i], labels[i], names[i], ids[i]);
        attachments[i] = std::make_unique<Attachment> (processor.parameters, ids[i], *sliders[i]);
    }
}

void PhatBassAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label,
                                               const juce::String& text, const char*)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 62, 20);
    slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffffa33b));
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff454a52));
    slider.setColour (juce::Slider::thumbColourId, juce::Colour (0xffffd18a));
    slider.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff252930));
    addAndMakeVisible (slider);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (12.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, juce::Colour (0xfff2f2f2));
    addAndMakeVisible (label);
}

void PhatBassAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff171a1f));
    g.setColour (juce::Colour (0xff2c323a));
    g.fillRoundedRectangle (14.0f, 14.0f, (float) getWidth() - 28.0f, (float) getHeight() - 28.0f, 12.0f);
    g.setColour (juce::Colour (0xffffa33b));
    g.fillRect (28.0f, 100.0f, (float) getWidth() - 56.0f, 2.0f);
    g.setColour (juce::Colour (0xff9299a3));
    g.setFont (11.0f);
    g.drawText ("TWIST THE KNOBS. FIND THE FILTH.", 30, getHeight() - 30, getWidth() - 60, 16,
                juce::Justification::centred);
}

void PhatBassAudioProcessorEditor::resized()
{
    title.setBounds (28, 22, 360, 46);
    subtitle.setBounds (30, 68, 400, 24);
    const int startX = 24, top = 125, width = 88, gap = 8;
    juce::Slider* sliders[] = { &phat, &throat, &sizzle, &grit, &wobble, &sub, &output };
    for (int i = 0; i < 7; ++i)
    {
        const int x = startX + i * (width + gap);
        labels[i].setBounds (x, top, width, 24);
        sliders[i]->setBounds (x, top + 26, width, 132);
    }
}
