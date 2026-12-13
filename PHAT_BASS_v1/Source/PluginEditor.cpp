#include "PluginEditor.h"

PhatBassAudioProcessorEditor::PhatBassAudioProcessorEditor (PhatBassAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (900, 590);
    title.setText ("PHAT BASS  2.0", juce::dontSendNotification);
    title.setFont (juce::Font (juce::Font::getDefaultSansSerifFontName(), 34.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, juce::Colour (0xffffa33b));
    addAndMakeVisible (title);

    subtitle.setText ("FREE PARTY ELECTRO  /  SAW BASS SYNTH", juce::dontSendNotification);
    subtitle.setFont (juce::Font (13.0f, juce::Font::bold));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffb9bec5));
    addAndMakeVisible (subtitle);

    auto styleHeading = [this] (juce::Label& label, const juce::String& text)
    {
        label.setText (text, juce::dontSendNotification);
        label.setFont (juce::Font (14.0f, juce::Font::bold));
        label.setColour (juce::Label::textColourId, juce::Colour (0xffffa33b));
        addAndMakeVisible (label);
    };
    styleHeading (soundHeading, "SOUND");
    styleHeading (envelopeHeading, "ENVELOPE  /  ADSR");
    styleHeading (sequencerHeading, "16-STEP RHYTHM GATE");

    const char* ids[] = { "PHAT", "THROAT", "FORMANT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "OUTPUT",
                          "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
    juce::Slider* sliders[] = { &phat, &throat, &formant, &sizzle, &grit, &wobble, &sub, &output,
                                &attack, &decay, &sustain, &release };
    const juce::String names[] = { "PHAT", "THROAT", "FORMANT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "LEVEL",
                                   "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };

    for (int i = 0; i < 12; ++i)
    {
        setupKnob (*sliders[i], labels[i], names[i]);
        attachments[i] = std::make_unique<SliderAttachment> (processor.parameters, ids[i], *sliders[i]);
    }

    sequencerEnable.setColour (juce::ToggleButton::textColourId, juce::Colours::white);
    sequencerEnable.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffffa33b));
    addAndMakeVisible (sequencerEnable);
    sequencerAttachment = std::make_unique<ButtonAttachment> (processor.parameters, "SEQ_ENABLE", sequencerEnable);

    for (int i = 0; i < 16; ++i)
    {
        steps[i].setButtonText (juce::String (i + 1));
        steps[i].setClickingTogglesState (true);
        steps[i].setColour (juce::ToggleButton::textColourId, juce::Colours::white);
        steps[i].setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffffa33b));
        steps[i].setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour (0xff454a52));
        addAndMakeVisible (steps[i]);
        stepAttachments[i] = std::make_unique<ButtonAttachment> (processor.parameters,
            "STEP" + juce::String (i + 1), steps[i]);
    }
}

void PhatBassAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label,
                                               const juce::String& text)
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
    label.setFont (juce::Font (11.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, juce::Colour (0xfff2f2f2));
    addAndMakeVisible (label);
}

void PhatBassAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff171a1f));
    g.setColour (juce::Colour (0xff2c323a));
    g.fillRoundedRectangle (14.0f, 14.0f, (float) getWidth() - 28.0f, (float) getHeight() - 28.0f, 12.0f);
    g.setColour (juce::Colour (0xffffa33b));
    g.fillRect (28.0f, 103.0f, (float) getWidth() - 56.0f, 2.0f);
    g.setColour (juce::Colour (0xff454a52));
    g.drawLine (30.0f, 320.0f, (float) getWidth() - 30.0f, 320.0f, 1.0f);
    g.setColour (juce::Colour (0xff9299a3));
    g.setFont (11.0f);
    g.drawText ("HOLD A MIDI NOTE TO PLAY THE STEP PATTERN  /  SYNCED TO LOGIC TEMPO",
                30, getHeight() - 27, getWidth() - 60, 16, juce::Justification::centred);
}

void PhatBassAudioProcessorEditor::resized()
{
    title.setBounds (28, 20, 420, 44);
    subtitle.setBounds (30, 65, 420, 25);

    soundHeading.setBounds (30, 111, 300, 22);
    const int soundX = 22, soundTop = 137, knobW = 100, knobGap = 7;
    juce::Slider* sound[] = { &phat, &throat, &formant, &sizzle, &grit, &wobble, &sub, &output };
    for (int i = 0; i < 8; ++i)
    {
        int x = soundX + i * (knobW + knobGap);
        labels[i].setBounds (x, soundTop, knobW, 22);
        sound[i]->setBounds (x, soundTop + 22, knobW, 130);
    }

    envelopeHeading.setBounds (30, 292, 300, 22);
    juce::Slider* env[] = { &attack, &decay, &sustain, &release };
    for (int i = 0; i < 4; ++i)
    {
        int x = 22 + i * 112;
        labels[8 + i].setBounds (x, 320, 104, 22);
        env[i]->setBounds (x, 342, 104, 126);
    }

    sequencerHeading.setBounds (490, 292, 300, 22);
    sequencerEnable.setBounds (490, 322, 180, 28);
    for (int i = 0; i < 16; ++i)
    {
        const int row = i / 8;
        const int col = i % 8;
        steps[i].setBounds (490 + col * 47, 365 + row * 48, 40, 36);
    }
}
