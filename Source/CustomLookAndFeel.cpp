#include "CustomLookAndFeel.h"
#include <juce_core/juce_core.h>
#include "BinaryData.h"

CustomLookAndFeel::CustomLookAndFeel()
{
    loadImages();
    customFont = loadCustomFont();
}

CustomLookAndFeel::~CustomLookAndFeel()
{
}

void CustomLookAndFeel::loadImages()
{
    // Load images from BinaryData (bundled with plugin)
    backgroundImage = juce::ImageCache::getFromMemory(BinaryData::background_png, BinaryData::background_pngSize);
    knobOverlayImage = juce::ImageCache::getFromMemory(BinaryData::knoboverlay_png, BinaryData::knoboverlay_pngSize);
    buttonImage = juce::ImageCache::getFromMemory(BinaryData::button_png, BinaryData::button_pngSize);
    buttonOnImage = juce::ImageCache::getFromMemory(BinaryData::buttonon_png, BinaryData::buttonon_pngSize);
    buttonPressedImage = juce::ImageCache::getFromMemory(BinaryData::buttonpressed_png, BinaryData::buttonpressed_pngSize);
    
    imagesLoaded = backgroundImage.isValid() && knobOverlayImage.isValid() && 
                  buttonImage.isValid() && buttonOnImage.isValid() && buttonPressedImage.isValid();
}

juce::Font CustomLookAndFeel::loadCustomFont()
{
    // Load font from BinaryData (bundled with plugin)
    juce::Typeface::Ptr typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::font_ttf, BinaryData::font_ttfSize);
    
    if (typeface != nullptr)
    {
        return juce::Font(typeface);
    }
    
    // Fallback to default font
    return juce::Font(15.0f);
}

void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>(x, y, width, height).reduced(2.0f);
    
    if (imagesLoaded && knobOverlayImage.isValid())
    {
        // Draw knob overlay image, rotated based on slider position
        float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        
        g.saveState();
        g.addTransform(juce::AffineTransform::rotation(angle, bounds.getCentreX(), bounds.getCentreY()));
        
        // Scale the knob overlay to fit
        auto knobBounds = bounds.toNearestInt();
        g.drawImage(knobOverlayImage, knobBounds.toFloat(), 
                   juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination);
        
        g.restoreState();
    }
    else
    {
        // Fallback drawing
        g.setColour(juce::Colours::white);
        g.drawEllipse(bounds, 2.0f);
        
        juce::Point<float> thumbPoint(bounds.getCentreX() + bounds.getWidth() * 0.35f * std::cos(sliderPos * juce::MathConstants<float>::twoPi - juce::MathConstants<float>::halfPi),
                                      bounds.getCentreY() + bounds.getHeight() * 0.35f * std::sin(sliderPos * juce::MathConstants<float>::twoPi - juce::MathConstants<float>::halfPi));
        g.fillEllipse(thumbPoint.x - 3.0f, thumbPoint.y - 3.0f, 6.0f, 6.0f);
    }
}

void CustomLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                             const juce::Colour& backgroundColour,
                                             bool shouldDrawButtonAsHighlighted,
                                             bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    
    if (imagesLoaded)
    {
        juce::Image* imgToDraw = nullptr;
        
        if (button.getToggleState() && buttonOnImage.isValid())
        {
            imgToDraw = &buttonOnImage;
        }
        else if (shouldDrawButtonAsDown && buttonPressedImage.isValid())
        {
            imgToDraw = &buttonPressedImage;
        }
        else if (buttonImage.isValid())
        {
            imgToDraw = &buttonImage;
        }
        
        if (imgToDraw != nullptr)
        {
            g.drawImage(*imgToDraw, bounds.toNearestInt().toFloat(),
                       juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination);
        }
    }
    else
    {
        // Fallback drawing
        g.setColour(shouldDrawButtonAsDown ? juce::Colours::darkgrey : juce::Colours::grey);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(juce::Colours::white);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    }
}

void CustomLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                        bool shouldDrawButtonAsHighlighted,
                                        bool shouldDrawButtonAsDown)
{
    // Use the same button drawing as regular buttons
    drawButtonBackground(g, button, juce::Colours::transparentBlack,
                        shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    
    // Don't draw checkbox or text - labels are in background image
}

void CustomLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& button,
                                      bool shouldDrawButtonAsHighlighted,
                                      bool shouldDrawButtonAsDown)
{
    // Don't draw text - labels are in background image
    // Only draw if button has text and we want to show it
    if (!button.getButtonText().isEmpty())
    {
        g.setFont(customFont);
        g.setColour(juce::Colours::white);
        
        auto bounds = button.getLocalBounds();
        g.drawFittedText(button.getButtonText(), bounds, juce::Justification::centred, 1);
    }
}

juce::Font CustomLookAndFeel::getTextButtonFont(juce::TextButton&, int buttonHeight)
{
    return customFont;
}

