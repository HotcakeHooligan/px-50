#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "BinaryData.h"
#include <juce_core/juce_core.h>

//==============================================================================
PX50AudioProcessorEditor::PX50AudioProcessorEditor (PX50AudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (1000, 467);
    setLookAndFeel(&customLookAndFeel);
    
    // Load background image from BinaryData (bundled with plugin)
    backgroundImage = juce::ImageCache::getFromMemory(BinaryData::background_png, BinaryData::background_pngSize);
    
    // Load custom font from BinaryData (bundled with plugin)
    juce::Typeface::Ptr typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::font_ttf, BinaryData::font_ttfSize);
    
    // Create fonts with different sizes
    if (typeface != nullptr)
    {
        customFont = juce::Font(typeface);
    }
    else
    {
        customFont = juce::Font(15.0f); // Fallback
    }
    
    // Create pitch up/down buttons (no text - labels are in background)
    for (int i = 0; i < PX50AudioProcessor::NUM_VOICES; ++i)
    {
        juce::String voiceNum = juce::String(i + 1);
        
        // Pitch Up Button (no text) - single click only
        pitchUpButtons[i].setButtonText("");
        pitchUpButtons[i].onClick = [this, i] { pitchUpClicked(i); };
        addAndMakeVisible(pitchUpButtons[i]);
        
        // Pitch Down Button (no text) - single click only
        pitchDownButtons[i].setButtonText("");
        pitchDownButtons[i].onClick = [this, i] { pitchDownClicked(i); };
        addAndMakeVisible(pitchDownButtons[i]);
        
        // Pitch Name Label (in display area) - "Pitch 1", "Pitch 2", etc.
        juce::Font nameFont = customFont;
        nameFont.setHeight(PITCH_NAME_FONT_SIZE);
        pitchNameLabels[i].setText("Pitch " + voiceNum, juce::dontSendNotification);
        pitchNameLabels[i].setJustificationType(juce::Justification::centred);
        pitchNameLabels[i].setColour(juce::Label::textColourId, juce::Colours::black);
        pitchNameLabels[i].setFont(nameFont);
        addAndMakeVisible(pitchNameLabels[i]);
        
        // Pitch Value Label (in display area) - "+0.0", "-1.2", etc. - with drag support
        juce::Font valueFont = customFont;
        if (valueFont.getTypeface() != nullptr)
        {
            valueFont = valueFont.withHeight(PITCH_VALUE_FONT_SIZE);
        }
        else
        {
            valueFont = juce::Font(PITCH_VALUE_FONT_SIZE);
        }
        
        pitchValueLabels[i].setText("+0.0", juce::dontSendNotification);
        pitchValueLabels[i].setJustificationType(juce::Justification::centredLeft);
        pitchValueLabels[i].setColour(juce::Label::textColourId, juce::Colours::black);
        pitchValueLabels[i].setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
        pitchValueLabels[i].setFont(valueFont);
        pitchValueLabels[i].setInterceptsMouseClicks(true, false); // Allow mouse clicks, don't pass to parent
        pitchValueLabels[i].setOpaque(false); // Transparent background
        addAndMakeVisible(pitchValueLabels[i]);
        
        // Add mouse listener for drag-to-adjust
        pitchValueMouseListeners[i] = std::make_unique<PitchValueMouseListener>(*this, i);
        pitchValueLabels[i].addMouseListener(pitchValueMouseListeners[i].get(), false);
        
        updatePitchDisplay(i);
        
        // Mix Slider (no label needed based on design)
        mixSliders[i].setSliderStyle(juce::Slider::RotaryVerticalDrag);
        mixSliders[i].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        mixSliders[i].setRange(0.0, 1.0, 0.01);
        mixSliders[i].setValue(1.0);
        addAndMakeVisible(mixSliders[i]);
        
        // Mix attachment
        mixAttachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            audioProcessor.getValueTreeState(), 
            "mix" + voiceNum, 
            mixSliders[i]
        );
    }
    
    // Master Gain (no label needed based on design)
    masterGainSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    masterGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    masterGainSlider.setRange(0.0, 1.0, 0.01);
    masterGainSlider.setValue(0.5);
    addAndMakeVisible(masterGainSlider);
    
    masterGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(),
        "masterGain",
        masterGainSlider
    );
    
    // Low Latency Toggle
    lowLatencyToggle.setButtonText("");
    lowLatencyToggle.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(lowLatencyToggle);
    
    lowLatencyAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.getValueTreeState(),
        "lowLatencyMode",
        lowLatencyToggle
    );
    
    // Settings Button
    settingsButton.setButtonText("");
    settingsButton.onClick = [this]() {
        showSettingsModal();
    };
    addAndMakeVisible(settingsButton);
    
    // Add parameter listener to update pitch displays
    parameterListener = std::make_unique<ParameterListener>(*this);
    audioProcessor.getValueTreeState().addParameterListener("pitch1", parameterListener.get());
    audioProcessor.getValueTreeState().addParameterListener("pitch2", parameterListener.get());
    audioProcessor.getValueTreeState().addParameterListener("pitch3", parameterListener.get());
    audioProcessor.getValueTreeState().addParameterListener("pitch4", parameterListener.get());
}

PX50AudioProcessorEditor::~PX50AudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

//==============================================================================
void PX50AudioProcessorEditor::paint (juce::Graphics& g)
{
    // Draw background image if loaded
    if (backgroundImage.isValid())
    {
        g.drawImage(backgroundImage, getLocalBounds().toFloat(),
                   juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination);
    }
    else
    {
        // Fallback background
        g.fillAll(juce::Colour(0xff1a1a1a));
    }
}

void PX50AudioProcessorEditor::resized()
{
    // Exact positions from design (1000x467)
    const int knobSize = 52;
    const int buttonWidth = 127;
    const int buttonHeight = 43;
    
    // Visual display area for pitch values: (53, 77) with size 745 x 85
    const int displayX = 53 + DISPLAY_X_OFFSET;
    const int displayY = 77 + DISPLAY_Y_OFFSET;
    const int displayWidth = 745;
    const int displayHeight = 85;
    const int displaySpacing = displayWidth / PX50AudioProcessor::NUM_VOICES;
    
    // Position pitch name and value labels in display area
    for (int i = 0; i < PX50AudioProcessor::NUM_VOICES; ++i)
    {
        int labelX = displayX + i * displaySpacing;
        pitchNameLabels[i].setBounds(labelX, displayY, displaySpacing, displayHeight / 2);
        // Apply offsets to pitch value labels for fine-tuning position
        int valueX = labelX + PITCH_VALUE_X_OFFSET;
        int valueY = displayY + displayHeight / 2 + PITCH_VALUE_Y_OFFSET;
        pitchValueLabels[i].setBounds(valueX, valueY, displaySpacing, displayHeight / 2);
    }
    
    // Pitch 1
    pitchUpButtons[0].setBounds(78, 212, buttonWidth, buttonHeight);
    pitchDownButtons[0].setBounds(78, 258, buttonWidth, buttonHeight);
    mixSliders[0].setBounds(115, 375, knobSize, knobSize);
    
    // Pitch 2
    pitchUpButtons[1].setBounds(269, 212, buttonWidth, buttonHeight);
    pitchDownButtons[1].setBounds(269, 258, buttonWidth, buttonHeight);
    mixSliders[1].setBounds(306, 375, knobSize, knobSize);
    
    // Pitch 3
    pitchUpButtons[2].setBounds(450, 212, buttonWidth, buttonHeight);
    pitchDownButtons[2].setBounds(450, 258, buttonWidth, buttonHeight);
    mixSliders[2].setBounds(490, 375, knobSize, knobSize);
    
    // Pitch 4
    pitchUpButtons[3].setBounds(635, 212, buttonWidth, buttonHeight);
    pitchDownButtons[3].setBounds(635, 258, buttonWidth, buttonHeight);
    mixSliders[3].setBounds(674, 375, knobSize, knobSize);
    
    // Settings button
    settingsButton.setBounds(852, 43, buttonWidth, buttonHeight);
    
    // Low Latency Toggle (using button images)
    lowLatencyToggle.setBounds(852, 168, buttonWidth, buttonHeight);
    
    // Master Gain
    masterGainSlider.setBounds(890, 375, knobSize, knobSize);
}

void PX50AudioProcessorEditor::pitchUpClicked(int voiceIndex)
{
    if (voiceIndex < 0 || voiceIndex >= PX50AudioProcessor::NUM_VOICES)
        return;
    
    auto* param = audioProcessor.getValueTreeState().getParameter("pitch" + juce::String(voiceIndex + 1));
    if (param != nullptr)
    {
        // Get current value in semitones
        float normalizedValue = param->getValue();
        float currentSemitones = -24.0f + normalizedValue * 48.0f;
        
        // Increment by 0.1 semitones
        float newSemitones = juce::jlimit(-24.0f, 24.0f, currentSemitones + 0.1f);
        
        // Convert back to normalized value
        float newNormalized = (newSemitones + 24.0f) / 48.0f;
        param->setValueNotifyingHost(newNormalized);
        updatePitchDisplay(voiceIndex);
    }
}

void PX50AudioProcessorEditor::pitchDownClicked(int voiceIndex)
{
    if (voiceIndex < 0 || voiceIndex >= PX50AudioProcessor::NUM_VOICES)
        return;
    
    auto* param = audioProcessor.getValueTreeState().getParameter("pitch" + juce::String(voiceIndex + 1));
    if (param != nullptr)
    {
        // Get current value in semitones
        float normalizedValue = param->getValue();
        float currentSemitones = -24.0f + normalizedValue * 48.0f;
        
        // Decrement by 0.1 semitones
        float newSemitones = juce::jlimit(-24.0f, 24.0f, currentSemitones - 0.1f);
        
        // Convert back to normalized value
        float newNormalized = (newSemitones + 24.0f) / 48.0f;
        param->setValueNotifyingHost(newNormalized);
        updatePitchDisplay(voiceIndex);
    }
}

void PX50AudioProcessorEditor::adjustPitchBySemitones(int voiceIndex, float semitones)
{
    if (voiceIndex < 0 || voiceIndex >= PX50AudioProcessor::NUM_VOICES)
        return;
    
    auto* param = audioProcessor.getValueTreeState().getParameter("pitch" + juce::String(voiceIndex + 1));
    if (param != nullptr)
    {
        // Get current value in semitones
        float normalizedValue = param->getValue();
        float currentSemitones = -24.0f + normalizedValue * 48.0f;
        
        // Adjust by the amount
        float newSemitones = juce::jlimit(-24.0f, 24.0f, currentSemitones + semitones);
        
        // Convert back to normalized value
        float newNormalized = (newSemitones + 24.0f) / 48.0f;
        param->setValueNotifyingHost(newNormalized);
        updatePitchDisplay(voiceIndex);
    }
}

void PX50AudioProcessorEditor::updatePitchDisplay(int voiceIndex)
{
    if (voiceIndex < 0 || voiceIndex >= PX50AudioProcessor::NUM_VOICES)
        return;
    
    auto* param = audioProcessor.getValueTreeState().getParameter("pitch" + juce::String(voiceIndex + 1));
    if (param != nullptr)
    {
        float normalizedValue = param->getValue();
        float semitones = -24.0f + normalizedValue * 48.0f; // Convert from 0-1 to -24 to +24 semitones
        
        // Format with + or - sign
        juce::String valueText;
        if (semitones >= 0.0f)
            valueText = "+" + juce::String(semitones, 1);
        else
            valueText = juce::String(semitones, 1);
        
        pitchValueLabels[voiceIndex].setText(valueText, juce::dontSendNotification);
    }
}

void PX50AudioProcessorEditor::ParameterListener::parameterChanged(const juce::String& parameterID, float newValue)
{
    juce::ignoreUnused(newValue);
    if (parameterID.startsWith("pitch"))
    {
        int voiceIndex = parameterID.getTrailingIntValue() - 1;
        if (voiceIndex >= 0 && voiceIndex < PX50AudioProcessor::NUM_VOICES)
        {
            editor.updatePitchDisplay(voiceIndex);
        }
    }
}

void PX50AudioProcessorEditor::showSettingsModal()
{
    // Create and show the modal
    auto* modal = new SettingsModal();
    modal->setBounds(getLocalBounds()); // Cover entire editor
    addAndMakeVisible(modal);
    modal->toFront(true); // Bring to front
}
