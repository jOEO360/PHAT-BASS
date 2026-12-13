#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float pi = 3.14159265358979323846f;
    float softClip (float x) { return std::tanh (x); }
    juce::String stepId (int step) { return "STEP" + juce::String (step + 1); }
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
    p.add (std::make_unique<P> ("FORMANT", "FORMANT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.62f));
    p.add (std::make_unique<P> ("SIZZLE", "SIZZLE", juce::NormalisableRange<float> (0.0f, 1.0f), 0.34f));
    p.add (std::make_unique<P> ("GRIT", "GRIT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.48f));
    p.add (std::make_unique<P> ("WOBBLE", "WOBBLE", juce::NormalisableRange<float> (0.0f, 1.0f), 0.22f));
    p.add (std::make_unique<P> ("SUB", "SUB", juce::NormalisableRange<float> (0.0f, 1.0f), 0.72f));
    p.add (std::make_unique<P> ("OUTPUT", "OUTPUT", juce::NormalisableRange<float> (0.0f, 1.0f), 0.72f));

    p.add (std::make_unique<P> ("ATTACK", "ATTACK", juce::NormalisableRange<float> (0.001f, 2.0f, 0.001f), 0.005f));
    p.add (std::make_unique<P> ("DECAY", "DECAY", juce::NormalisableRange<float> (0.01f, 2.0f, 0.001f), 0.18f));
    p.add (std::make_unique<P> ("SUSTAIN", "SUSTAIN", juce::NormalisableRange<float> (0.0f, 1.0f), 0.65f));
    p.add (std::make_unique<P> ("RELEASE", "RELEASE", juce::NormalisableRange<float> (0.01f, 2.0f, 0.001f), 0.12f));
    p.add (std::make_unique<juce::AudioParameterBool> ("SEQ_ENABLE", "SEQUENCER", false));

    const bool starterPattern[16] = { true, false, false, true, false, false, true, false,
                                      true, false, false, true, false, true, false, false };
    for (int i = 0; i < 16; ++i)
        p.add (std::make_unique<juce::AudioParameterBool> (stepId (i), stepId (i), starterPattern[i]));
    return p;
}

float PhatBassAudioProcessor::getParam (const char* id) const
{
    return parameters.getRawParameterValue (id)->load();
}

void PhatBassAudioProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    fallbackPpq = 0.0;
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
    chosen->envStage = EnvStage::attack;
}

void PhatBassAudioProcessor::noteOff (int note)
{
    const float releaseSeconds = juce::jmax (0.001f, getParam ("RELEASE"));
    const float samples = releaseSeconds * (float) sr;
    for (auto& v : voices)
        if (v.active && v.note == note)
        {
            v.releaseStep = v.envelope / samples;
            v.envStage = EnvStage::release;
        }
}

float PhatBassAudioProcessor::renderVoice (Voice& v, bool sequencerGate)
{
    if (!v.active || v.note < 0) return 0.0f;

    const float phat = getParam ("PHAT");
    const float throat = getParam ("THROAT");
    const float formant = getParam ("FORMANT");
    const float sizzle = getParam ("SIZZLE");
    const float grit = getParam ("GRIT");
    const float wobble = getParam ("WOBBLE");
    const float sub = getParam ("SUB");

    const float attack = getParam ("ATTACK");
    const float decay = getParam ("DECAY");
    const float sustain = getParam ("SUSTAIN");
    const float release = getParam ("RELEASE");

    switch (v.envStage)
    {
        case EnvStage::attack:
            v.envelope += 1.0f / (attack * (float) sr);
            if (v.envelope >= 1.0f) { v.envelope = 1.0f; v.envStage = EnvStage::decay; }
            break;
        case EnvStage::decay:
            v.envelope -= (1.0f - sustain) / (decay * (float) sr);
            if (v.envelope <= sustain) { v.envelope = sustain; v.envStage = EnvStage::sustain; }
            break;
        case EnvStage::sustain:
            v.envelope = sustain;
            break;
        case EnvStage::release:
            v.envelope -= v.releaseStep;
            if (v.envelope <= 0.0f) { v.envelope = 0.0f; v.active = false; return 0.0f; }
            break;
    }

    const double freq = juce::MidiMessage::getMidiNoteInHertz (v.note);
    const double inc = freq / sr;
    v.phase += inc; if (v.phase >= 1.0) v.phase -= 1.0;
    v.subPhase += (inc * 0.5); if (v.subPhase >= 1.0) v.subPhase -= 1.0;
    v.fizzPhase += inc * 2.0; if (v.fizzPhase >= 1.0) v.fizzPhase -= 1.0;

    const float saw = (float) (2.0 * v.phase - 1.0);
    const float subWave = (float) std::sin (2.0 * pi * (float) v.subPhase);
    const float fizz = (float) std::sin (2.0 * pi * (float) v.fizzPhase)
                     + 0.45f * (float) std::sin (2.0 * pi * (float) v.phase * 7.0f);

    const float lfoRate = 0.35f + wobble * 4.2f;
    v.lfoPhase += (double) lfoRate / sr;
    if (v.lfoPhase >= 1.0) v.lfoPhase -= 1.0;
    const float lfo = 0.5f + 0.5f * std::sin (2.0f * pi * (float) v.lfoPhase);
    const float vowel = 0.5f + (lfo - 0.5f) * (0.18f + wobble * 0.78f);

    // FORMANT sweeps the vowel resonances; THROAT controls their intensity.
    const float f1 = 0.018f + formant * 0.105f + vowel * 0.035f;
    const float f2 = 0.105f + formant * 0.18f + (1.0f - vowel) * 0.075f;
    v.formant1 += f1 * (saw - v.formant1);
    v.formant2 += f2 * (saw - v.formant2);
    const float vowelTone = (v.formant1 - v.formant2 * 0.72f) * (0.5f + formant * 2.0f);

    float body = saw * (0.50f + phat * 0.65f);
    body += vowelTone * (formant * (0.45f + throat * 1.8f));
    body += subWave * (sub * 0.85f);
    body += fizz * (sizzle * 0.12f);

    const float drive = 1.0f + grit * 13.0f;
    float x = softClip (body * drive);
    const float cutoff = 0.18f + (1.0f - throat * 0.35f) * 0.24f;
    v.lp += cutoff * (x - v.lp);
    x = x * (0.72f - grit * 0.12f) + v.lp * (0.18f + throat * 0.16f);
    x += fizz * sizzle * 0.08f;

    // Smooth sequencer edges over a few milliseconds to avoid clicks.
    const float gateTarget = sequencerGate ? 1.0f : 0.0f;
    const float gateCoefficient = 1.0f - std::exp (-1.0f / (0.003f * (float) sr));
    v.gateGain += (gateTarget - v.gateGain) * gateCoefficient;
    return x * v.envelope * v.velocity * (0.45f + phat * 0.35f) * v.gateGain;
}

void PhatBassAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    double ppqStart = fallbackPpq;
    double bpm = 120.0;
    bool hasHostPpq = false;
    if (auto* playHead = getPlayHead())
    {
        if (auto position = playHead->getPosition())
        {
            if (auto hostBpm = position->getBpm()) bpm = *hostBpm;
            if (auto hostPpq = position->getPpqPosition())
            {
                ppqStart = *hostPpq;
                hasHostPpq = true;
            }
        }
    }
    bpm = juce::jlimit (20.0, 300.0, bpm);

    const bool sequencerEnabled = getParam ("SEQ_ENABLE") > 0.5f;
    bool steps[16];
    for (int i = 0; i < 16; ++i)
    {
        const auto id = stepId (i);
        if (auto* value = parameters.getRawParameterValue (id))
            steps[i] = value->load() > 0.5f;
        else
            steps[i] = false;
    }

    const float out = getParam ("OUTPUT");
    const int numSamples = buffer.getNumSamples();

    // Apply MIDI events at their actual sample positions, not all at block start.
    juce::MidiBuffer::Iterator midiIterator (midi);
    juce::MidiMessage midiMessage;
    int midiSamplePosition = 0;
    bool hasMidiEvent = midiIterator.getNextEvent (midiMessage, midiSamplePosition);

    for (int s = 0; s < numSamples; ++s)
    {
        while (hasMidiEvent && midiSamplePosition <= s)
        {
            if (midiMessage.isNoteOn())
                noteOn (midiMessage.getNoteNumber(), midiMessage.getFloatVelocity());
            else if (midiMessage.isNoteOff())
                noteOff (midiMessage.getNoteNumber());
            else if (midiMessage.isAllNotesOff() || midiMessage.isAllSoundOff())
            {
                const float samples = juce::jmax (0.001f, getParam ("RELEASE")) * (float) sr;
                for (auto& v : voices)
                    if (v.active)
                    {
                        v.releaseStep = v.envelope / samples;
                        v.envStage = EnvStage::release;
                    }
            }
            hasMidiEvent = midiIterator.getNextEvent (midiMessage, midiSamplePosition);
        }

        const double ppq = hasHostPpq
            ? ppqStart + (double) s * bpm / (60.0 * sr)
            : fallbackPpq;
        int step = (int) std::floor (ppq * 4.0) % 16;
        if (step < 0) step += 16;
        const bool gate = ! sequencerEnabled || steps[step];

        float mono = 0.0f;
        for (auto& v : voices)
            mono += renderVoice (v, gate);

        mono = std::tanh (mono * 0.8f) * out * 0.8f;
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample (ch, s, mono);

        if (! hasHostPpq)
            fallbackPpq += bpm / (60.0 * sr);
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
    const float presets[5][8] = {
        { .78f, .35f, .62f, .28f, .32f, .12f, .78f, .72f },
        { .72f, .62f, .78f, .48f, .72f, .25f, .68f, .68f },
        { .68f, .92f, .92f, .38f, .58f, .44f, .72f, .68f },
        { .65f, .48f, .72f, .25f, .42f, .62f, .78f, .70f },
        { .70f, .55f, .68f, .88f, .55f, .18f, .70f, .66f }
    };
    const char* ids[] = { "PHAT", "THROAT", "FORMANT", "SIZZLE", "GRIT", "WOBBLE", "SUB", "OUTPUT" };
    for (int n = 0; n < 8; ++n)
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
