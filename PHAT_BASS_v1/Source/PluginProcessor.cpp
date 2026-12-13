#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float pi = 3.14159265358979323846f;
    float softClip (float x) { return std::tanh (x); }
}

PhatBassAudioProcessor::PhatBassAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PHAT_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout PhatBassAudioProcessor::createParameterLayout()
{
    using P = juce::AudioParameterFloat;
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add (std::make_unique<P> ("PHAT", "PHAT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.68f));
    p.add (std::make_unique<P> ("THROAT", "THROAT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.58f));
    p.add (std::make_unique<P> ("SIZZLE", "SIZZLE", juce::NormalisableRange<float> (0.0f, 1.0f), 0.34f));
    p.add (std::make_unique<P> ("GRIT", "GRIT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.48f));
    p.add (std::make_unique<P> ("WOBBLE", "WOBBLE", juce::NormalisableRange<float> (0.0f, 1.0f), 0.22f));
    p.add (std::make_unique<P> ("SUB", "SUB", juce::NormalisableRange<float> (0.0f, 1.0f), 0.72f));
    p.add (std::make_unique<P> ("OUTPUT", "OUTPUT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.72f));
    return p;
}

float PhatBassAudioProcessor::getParam (const char* id) const
{
    return parameters.getRawParameterValue (id)->load();
}

void PhatBassAudioProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    for (auto& v : voices) v = Voice{};
}

void PhatBassAudioProcessor::releaseResources() {}

void PhatBassAudioProcessor::noteOn (int note, float velocity)
{
    Voice* chosen = nullptr;
    for (auto& v : voices) if (!v.active) { chosen = &v; break; }
    if (chosen == nullptr) chosen = &voices[0];

    *chosen = Voice{};
    chosen->note = note;
    chosen->velocity = velocity;
    chosen->active = true;
    chosen->envelope = 0.0f;
}

void PhatBassAudioProcessor::noteOff (int note)
{
    for (auto& v : voices)
        if (v.active && v.note == note) v.release = 1.0f;
}

float PhatBassAudioProcessor::renderVoice (Voice& v)
{
    if (!v.active || v.note < 0) return 0.0f;

    const float phat = getParam ("PHAT");
    const float throat = getParam ("THROAT");
    const float sizzle = getParam ("SIZZLE");
    const float grit = getParam ("GRIT");
    const float wobble = getParam ("WOBBLE");
    const float sub = getParam ("SUB");

    const double freq = juce::MidiMessage::getMidiNoteInHertz (v.note);
    const double inc = freq / sr;
    v.phase += inc; if (v.phase >= 1.0) v.phase -= 1.0;
    v.subPhase += (inc * 0.5); if (v.subPhase >= 1.0) v.subPhase -= 1.0;
    v.fizzPhase += inc * 2.0; if (v.fizzPhase >= 1.0) v.fizzPhase -= 1.0;

    // Mild attack and natural release; monophonic-style punch with polyphonic MIDI support.
    v.envelope += (1.0f - v.envelope) * 0.0065f;
    if (v.release > 0.0f)
    {
        v.envelope *= 0.9990f;
        if (v.envelope < 0.0008f) { v.active = false; return 0.0f; }
    }

    const float saw = (float) (2.0 * v.phase - 1.0);
    const float subWave = (float) std::sin (2.0 * pi * (float) v.subPhase);
    const float fizz = (float) std::sin (2.0 * pi * (float) v.fizzPhase)
                     + 0.45f * (float) std::sin (2.0 * pi * (float) v.phase * 7.0f);

    // Moving vowel-like resonances: two coupled resonant bands controlled by THROAT/WOBBLE.
    const float lfoRate = 0.35f + wobble * 4.2f;
    v.lfoPhase += (double) lfoRate / sr;
    if (v.lfoPhase >= 1.0) v.lfoPhase -= 1.0;
    const float lfo = 0.5f + 0.5f * std::sin (2.0f * pi * (float) v.lfoPhase);
    const float vowel = 0.5f + (lfo - 0.5f) * (0.18f + wobble * 0.78f);
    const float f1 = 0.025f + throat * 0.12f + vowel * 0.055f;
    const float f2 = 0.11f + throat * 0.19f + (1.0f - vowel) * 0.09f;

    v.formant1 += f1 * (saw - v.formant1);
    v.formant2 += f2 * (saw - v.formant2);
    const float throatTone = (v.formant1 - v.formant2 * 0.72f) * (0.5f + throat * 2.0f);

    float body = saw * (0.50f + phat * 0.65f) + throatTone * (throat * 1.8f);
    body += subWave * (sub * 0.85f);
    body += fizz * (sizzle * 0.12f);

    // Saturation followed by a simple low-pass to keep the top end controllable.
    const float drive = 1.0f + grit * 13.0f;
    float x = softClip (body * drive);
    const float cutoff = 0.18f + (1.0f - throat * 0.35f) * 0.24f;
    v.lp += cutoff * (x - v.lp);
    x = x * (0.72f - grit * 0.12f) + v.lp * (0.18f + throat * 0.16f);
    x += fizz * sizzle * 0.08f;

    return x * v.envelope * v.velocity * (0.45f + phat * 0.35f);
}

void PhatBassAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    for (const auto metadata : midi)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn()) noteOn (msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff()) noteOff (msg.getNoteNumber());
        else if (msg.isAllNotesOff() || msg.isAllSoundOff())
            for (auto& v : voices) v.release = 1.0f;
    }

    const float out = getParam ("OUTPUT");
    for (int s = 0; s < buffer.getNumSamples(); ++s)
    {
        float mono = 0.0f;
        for (auto& v : voices) mono += renderVoice (v);
        mono = std::tanh (mono * 0.8f) * out * 0.8f;
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample (ch, s, mono);
    }
}

void PhatBassAudioProcessor::setCurrentProgram (int index)
{
    currentProgram = juce::jlimit (0, 4, index);
    applyProgram (currentProgram);
}

const juce::String PhatBassAudioProcessor::getProgramName (int index)
{
    const juce::String names[] = { "PHAT SAW", "DIRTY LECCY", "THROAT RIPPER", "ACID GRIND", "SIZZLE BASS" };
    return names[juce::jlimit (0, 4, index)];
}

void PhatBassAudioProcessor::applyProgram (int i)
{
    const float presets[5][7] = {
        { .78f, .35f, .28f, .32f, .12f, .78f, .72f },
        { .72f, .62f, .48f, .72f, .25f, .68f, .68f },
        { .68f, .92f, .38f, .58f, .44f, .72f, .68f },
        { .65f, .48f, .25f, .42f, .62f, .78f, .70f },
        { .70f, .55f, .88f, .55f, .18f, .70f, .66f }
    };
    const char* ids[] = { "PHAT", "THROAT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "OUTPUT" };
    for (int n = 0; n < 7; ++n)
        if (auto* param = parameters.getParameter (ids[n]))
            param->setValueNotifyingHost (param->convertTo0to1 (presets[i][n]));
}

void PhatBassAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void PhatBassAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}
juce::AudioProcessorEditor* PhatBassAudioProcessor::createEditor()
{
    return new PhatBassAudioProcessorEditor (*this);
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PhatBassAudioProcessor();
}
