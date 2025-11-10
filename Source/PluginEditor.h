#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_graphics/juce_graphics.h>
#include <array>
#include <memory>
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"

//==============================================================================
/**
*/
class PX50AudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    PX50AudioProcessorEditor (PX50AudioProcessor&);
    ~PX50AudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    PX50AudioProcessor& audioProcessor;
    CustomLookAndFeel customLookAndFeel;
    
    // Pitch up/down buttons for each voice
    std::array<juce::TextButton, PX50AudioProcessor::NUM_VOICES> pitchUpButtons;
    std::array<juce::TextButton, PX50AudioProcessor::NUM_VOICES> pitchDownButtons;
    
    // Pitch display labels (in visual display area)
    std::array<juce::Label, PX50AudioProcessor::NUM_VOICES> pitchNameLabels; // "Pitch 1", "Pitch 2", etc.
    
    // Sliders for mix control
    std::array<juce::Slider, PX50AudioProcessor::NUM_VOICES> mixSliders;
    
    // Master gain slider
    juce::Slider masterGainSlider;
    
    // Low latency mode toggle (using button images)
    juce::ToggleButton lowLatencyToggle;
    
    // Settings button (placeholder for future modal)
    juce::TextButton settingsButton;
    
    // Custom font for pitch display
    juce::Font customFont;
    
    // Font size and position adjustments for display area
    static constexpr float PITCH_NAME_FONT_SIZE = 32.0f;
    static constexpr float PITCH_VALUE_FONT_SIZE = 32.0f;
    static constexpr int DISPLAY_X_OFFSET = 0;  // Adjust horizontal position of entire display
    static constexpr int DISPLAY_Y_OFFSET = 0;  // Adjust vertical position of entire display
    static constexpr int PITCH_VALUE_X_OFFSET = 25;  // Adjust horizontal position of pitch values within their section
    static constexpr int PITCH_VALUE_Y_OFFSET = 0;  // Adjust vertical position of pitch values within their section
    
    // Background image
    juce::Image backgroundImage;
    
    // Mouse listener for drag-to-adjust on pitch value labels
    class PitchValueMouseListener : public juce::MouseListener
    {
    public:
        PitchValueMouseListener(PX50AudioProcessorEditor& editor, int voiceIndex)
            : editor(editor), voiceIndex(voiceIndex), lastMouseY(0) {}
        
        void mouseDown(const juce::MouseEvent& e) override
        {
            lastMouseY = e.y;
        }
        
        void mouseDrag(const juce::MouseEvent& e) override
        {
            int deltaY = lastMouseY - e.y; // Negative delta = drag up = increase pitch
            if (deltaY != 0)
            {
                // Adjust pitch based on drag distance
                // Each pixel of drag = 0.1 semitones
                float semitonesChange = deltaY * 0.1f;
                editor.adjustPitchBySemitones(voiceIndex, semitonesChange);
                lastMouseY = e.y;
            }
        }
        
    private:
        PX50AudioProcessorEditor& editor;
        int voiceIndex;
        int lastMouseY;
    };
    
    // Pitch value labels (regular Labels with mouse listeners)
    std::array<juce::Label, PX50AudioProcessor::NUM_VOICES> pitchValueLabels;
    std::array<std::unique_ptr<PitchValueMouseListener>, PX50AudioProcessor::NUM_VOICES> pitchValueMouseListeners;
    
    // Attachments for parameter automation
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 
               PX50AudioProcessor::NUM_VOICES> mixAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterGainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> lowLatencyAttachment;
    
    // Pitch button callbacks
    void pitchUpClicked(int voiceIndex);
    void pitchDownClicked(int voiceIndex);
    void adjustPitchBySemitones(int voiceIndex, float semitones);
    void updatePitchDisplay(int voiceIndex);
    
    // Modal dialog for settings
    class SettingsModal : public juce::Component
    {
    public:
        SettingsModal()
        {
            setOpaque(true); // Need to be opaque to draw the background
            setInterceptsMouseClicks(true, true); // Intercept all mouse clicks
        }
        
        void paint(juce::Graphics& g) override
        {
            // Draw semi-transparent black background (80% opacity = 0.8 alpha)
            g.setColour(juce::Colour::fromFloatRGBA(0.0f, 0.0f, 0.0f, 0.8f));
            g.fillAll();
            
            // Draw centered white text
            g.setColour(juce::Colours::white);
            g.setFont(juce::Font(18.0f));
            
            juce::String text = "PX-50 Multi Pitch Shifter\n\n"
                               "Created by Brett at Phreaky Audio\n\n"
                               "Version 1.0.1\n\n"
                               "For questions or concerns please email phreakymusic@gmail.com";
            
            g.drawFittedText(text, getLocalBounds(), juce::Justification::centred, 10);
        }
        
        void mouseDown(const juce::MouseEvent&) override
        {
            // Close modal when clicked anywhere
            if (auto* parent = getParentComponent())
            {
                parent->removeChildComponent(this);
            }
            delete this;
        }
    };
    
    void showSettingsModal();
    
    // Parameter listener to update displays
    class ParameterListener : public juce::AudioProcessorValueTreeState::Listener
    {
    public:
        ParameterListener(PX50AudioProcessorEditor& editor) : editor(editor) {}
        void parameterChanged(const juce::String& parameterID, float newValue) override;
    private:
        PX50AudioProcessorEditor& editor;
    };
    
    std::unique_ptr<ParameterListener> parameterListener;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PX50AudioProcessorEditor)
};

