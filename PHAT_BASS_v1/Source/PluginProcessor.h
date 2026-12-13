#pragma once
#include <JuceHeader.h>

class PhatBassAudioProcessor : public juce::AudioProcessor
{
public:
    PhatBassAudioProcessor();
    ~PhatBassAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "PHAT BASS"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return 5; }
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    enum class EnvStage { attack, decay, sustain, release };

    struct Voice
    {
        double phase = 0.0, subPhase = 0.0, fizzPhase = 0.0, lfoPhase = 0.0;
        float envelope = 0.0f;
        float releaseStep = 0.0f;
        float gateGain = 1.0f;
        float last = 0.0f, lp = 0.0f;
        float formant1 = 0.0f, formant2 = 0.0f;
        float velocity = 0.8f;
        int note = -1;
        bool active = false;
        EnvStage envStage = EnvStage::attack;
    };

    static constexpr int maxVoices = 12;
    Voice voices[maxVoices];
    double sr = 44100.0;
    double fallbackPpq = 0.0;
    int currentProgram = 0;

    float getParam (const char* id) const;
    void noteOn (int note, float velocity);
    void noteOff (int note);
    float renderVoice (Voice& v, bool sequencerGate);
    void applyProgram (int index);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PhatBassAudioProcessor)
};
