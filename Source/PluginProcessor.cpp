#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PX50AudioProcessor::PX50AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
    parameters(*this, nullptr, juce::Identifier("PX50Parameters"),
        {
            // Pitch parameters
            std::make_unique<juce::AudioParameterFloat>("pitch1", "Pitch 1", 
                juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f),
            std::make_unique<juce::AudioParameterFloat>("pitch2", "Pitch 2", 
                juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f),
            std::make_unique<juce::AudioParameterFloat>("pitch3", "Pitch 3", 
                juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f),
            std::make_unique<juce::AudioParameterFloat>("pitch4", "Pitch 4", 
                juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f),
            // Mix parameters (0.0 = dry, 1.0 = wet)
            std::make_unique<juce::AudioParameterFloat>("mix1", "Mix 1", 
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f),
            std::make_unique<juce::AudioParameterFloat>("mix2", "Mix 2", 
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f),
            std::make_unique<juce::AudioParameterFloat>("mix3", "Mix 3", 
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f),
            std::make_unique<juce::AudioParameterFloat>("mix4", "Mix 4", 
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f),
            // Master gain parameter (0.0 = off, 0.5 = default, 1.0 = 2x)
            std::make_unique<juce::AudioParameterFloat>("masterGain", "Master Gain", 
                juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f),
            // Low latency mode (0.0 = off/high quality, 1.0 = on/low latency)
            std::make_unique<juce::AudioParameterBool>("lowLatencyMode", "Low Latency Mode", false)
        })
{
    // Get parameter pointers
    pitchParams[0] = parameters.getRawParameterValue("pitch1");
    pitchParams[1] = parameters.getRawParameterValue("pitch2");
    pitchParams[2] = parameters.getRawParameterValue("pitch3");
    pitchParams[3] = parameters.getRawParameterValue("pitch4");
    
    mixParams[0] = parameters.getRawParameterValue("mix1");
    mixParams[1] = parameters.getRawParameterValue("mix2");
    mixParams[2] = parameters.getRawParameterValue("mix3");
    mixParams[3] = parameters.getRawParameterValue("mix4");
    
    masterGainParam = parameters.getRawParameterValue("masterGain");
    lowLatencyModeParam = parameters.getRawParameterValue("lowLatencyMode");
}

PX50AudioProcessor::~PX50AudioProcessor()
{
}

//==============================================================================
const juce::String PX50AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PX50AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PX50AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PX50AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PX50AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PX50AudioProcessor::getNumPrograms()
{
    return 1;
}

int PX50AudioProcessor::getCurrentProgram()
{
    return 0;
}

void PX50AudioProcessor::setCurrentProgram (int index)
{
}

const juce::String PX50AudioProcessor::getProgramName (int index)
{
    return {};
}

void PX50AudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void PX50AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    
    // Get low latency mode setting
    bool lowLatencyMode = lowLatencyModeParam ? (lowLatencyModeParam->load() > 0.5f) : false;
    currentLowLatencyMode = lowLatencyMode;
    
    // Configure stretchers for real-time pitch shifting
    int numChannels = getTotalNumOutputChannels();
    for (int i = 0; i < NUM_VOICES; ++i)
    {
        configureStretcher(i, lowLatencyMode);
        updateStretcherParameters(i);
        
        // Prepare channel pointers
        inputChannelPointers[i].resize(numChannels);
        outputChannelPointers[i].resize(numChannels);
    }
    
    // Prepare buffers
    inputBuffer.setSize(getTotalNumInputChannels(), samplesPerBlock);
    for (auto& buffer : voiceBuffers)
    {
        buffer.setSize(getTotalNumOutputChannels(), samplesPerBlock);
    }
}

void PX50AudioProcessor::releaseResources()
{
    for (int i = 0; i < NUM_VOICES; ++i)
    {
        stretchers[i].reset();
    }
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PX50AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
    #endif

    return true;
  #endif
}
#endif

void PX50AudioProcessor::configureStretcher(int voiceIndex, bool lowLatencyMode)
{
    if (voiceIndex < 0 || voiceIndex >= NUM_VOICES)
        return;
    
    int numChannels = getTotalNumOutputChannels();
    
    if (lowLatencyMode)
    {
        // Low latency mode: smaller blocks for lower latency
        // Block: ~5% of sample rate (~50ms), Interval: ~1.5% (~15ms)
        // This gives much lower latency but slightly lower quality
        stretchers[voiceIndex].configure(
            numChannels,
            static_cast<int>(currentSampleRate * 0.05),  // ~50ms block
            static_cast<int>(currentSampleRate * 0.015), // ~15ms interval
            false  // No split computation for lower latency
        );
    }
    else
    {
        // High quality mode: default preset
        stretchers[voiceIndex].presetDefault(numChannels, currentSampleRate, false);
    }
}

void PX50AudioProcessor::updateStretcherParameters(int voiceIndex)
{
    if (voiceIndex < 0 || voiceIndex >= NUM_VOICES)
        return;
        
    float semitones = pitchParams[voiceIndex] ? pitchParams[voiceIndex]->load() : 0.0f;
    stretchers[voiceIndex].setTransposeSemitones(semitones);
}

void PX50AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Copy input to input buffer
    inputBuffer.makeCopyOf(buffer);
    
    int numSamples = buffer.getNumSamples();
    int numChannels = totalNumOutputChannels;
    
    // Ensure voice buffers are the right size
    for (auto& voiceBuffer : voiceBuffers)
    {
        if (voiceBuffer.getNumSamples() < numSamples)
        {
            voiceBuffer.setSize(totalNumOutputChannels, numSamples);
        }
    }
    
    // Check if low latency mode changed and reconfigure if needed
    bool lowLatencyMode = lowLatencyModeParam ? (lowLatencyModeParam->load() > 0.5f) : false;
    if (lowLatencyMode != currentLowLatencyMode)
    {
        currentLowLatencyMode = lowLatencyMode;
        int numChannels = getTotalNumOutputChannels();
        for (int i = 0; i < NUM_VOICES; ++i)
        {
            configureStretcher(i, lowLatencyMode);
        }
    }
    
    // Update stretcher parameters if they changed
    for (int i = 0; i < NUM_VOICES; ++i)
    {
        updateStretcherParameters(i);
    }
    
    // Process each voice
    for (int voice = 0; voice < NUM_VOICES; ++voice)
    {
        // Set up channel pointers for this voice
        for (int ch = 0; ch < numChannels; ++ch)
        {
            // Use const_cast since stretcher template accepts non-const but we're reading
            inputChannelPointers[voice][ch] = const_cast<float*>(inputBuffer.getReadPointer(ch));
            outputChannelPointers[voice][ch] = voiceBuffers[voice].getWritePointer(ch);
        }
        
        // Process through stretcher (pitch shift only - same input/output size)
        stretchers[voice].process(
            inputChannelPointers[voice].data(), numSamples,
            outputChannelPointers[voice].data(), numSamples
        );
    }
    
    // Get master gain value
    float masterGain = masterGainParam ? masterGainParam->load() : 0.5f; // 0.0 = off, 0.5 = 1.0x, 1.0 = 2.0x
    float masterGainMultiplier = masterGain * 2.0f; // 0.0 -> 0.0x, 0.5 -> 1.0x, 1.0 -> 2.0x
    
    // Mix all voices into output buffer with mix and master gain controls
    buffer.clear();
    for (int voice = 0; voice < NUM_VOICES; ++voice)
    {
        // Get mix value for this voice
        float mix = mixParams[voice] ? mixParams[voice]->load() : 1.0f; // 0.0 = dry, 1.0 = wet
        
        // Calculate wet and dry levels (apply master gain to both)
        float wetLevel = mix * masterGainMultiplier;
        float dryLevel = (1.0f - mix) * masterGainMultiplier;
        
        // If master gain is 0, skip this voice entirely
        if (masterGain <= 0.0f)
            continue;
        
        for (int ch = 0; ch < numChannels; ++ch)
        {
            // Mix dry and wet signals
            if (dryLevel > 0.0f)
            {
                buffer.addFrom(ch, 0, inputBuffer, ch, 0, numSamples, dryLevel);
            }
            if (wetLevel > 0.0f)
            {
                buffer.addFrom(ch, 0, voiceBuffers[voice], ch, 0, numSamples, wetLevel);
            }
        }
    }
}

//==============================================================================
bool PX50AudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PX50AudioProcessor::createEditor()
{
    return new PX50AudioProcessorEditor (*this);
}

//==============================================================================
void PX50AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void PX50AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PX50AudioProcessor();
}

