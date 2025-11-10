#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <vector>
#include <atomic>
#include <signalsmith-stretch/signalsmith-stretch.h>

//==============================================================================
/**
*/
class PX50AudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    PX50AudioProcessor();
    ~PX50AudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Parameters
    static constexpr int NUM_VOICES = 4;
    
    juce::AudioProcessorValueTreeState& getValueTreeState() { return parameters; }

private:
    //==============================================================================
    juce::AudioProcessorValueTreeState parameters;
    
    // Pitch shift parameters for each voice (in semitones)
    std::array<std::atomic<float>*, NUM_VOICES> pitchParams;
    
    // Mix parameters for each voice (0.0 = dry, 1.0 = wet, 0.5 = 50/50)
    std::array<std::atomic<float>*, NUM_VOICES> mixParams;
    
    // Master gain parameter (0.0 = off, 0.5 = default, 1.0 = 2x)
    std::atomic<float>* masterGainParam;
    
    // Low latency mode parameter
    std::atomic<float>* lowLatencyModeParam;
    
    // Signalsmith Stretch instances for each voice
    std::array<signalsmith::stretch::SignalsmithStretch<float>, NUM_VOICES> stretchers;
    
    // Sample rate
    double currentSampleRate = 44100.0;
    
    // Track current latency mode to detect changes
    bool currentLowLatencyMode = false;
    
    // Input buffer for processing
    juce::AudioBuffer<float> inputBuffer;
    
    // Output buffers for each voice
    std::array<juce::AudioBuffer<float>, NUM_VOICES> voiceBuffers;
    
    // Temporary buffers for stretch processing
    std::array<std::vector<float*>, NUM_VOICES> inputChannelPointers;
    std::array<std::vector<float*>, NUM_VOICES> outputChannelPointers;
    
    void updateStretcherParameters(int voiceIndex);
    void configureStretcher(int voiceIndex, bool lowLatencyMode);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PX50AudioProcessor)
};

