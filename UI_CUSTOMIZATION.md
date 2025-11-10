# UI Customization Guide for PX-50

JUCE provides several ways to customize the appearance of your plugin's UI. Here are the main approaches:

## 1. Basic Color Customization

The simplest way is to modify colors in the `paint()` method of `PluginEditor.cpp`:

```cpp
void PX50AudioProcessorEditor::paint (juce::Graphics& g)
{
    // Background color
    g.fillAll (juce::Colour(0xff1a1a1a)); // Dark gray
    
    // Title text
    g.setColour (juce::Colours::white);
    g.setFont (20.0f);
    g.drawFittedText ("PX-50 Pitch Shifter", getLocalBounds().removeFromTop(30),
                      juce::Justification::centred, 1);
}
```

## 2. Custom LookAndFeel Class (Recommended)

For more control, create a custom `LookAndFeel` class. This allows you to customize:
- Slider appearance (knobs, colors, text)
- Label fonts and colors
- Background gradients
- Custom graphics

### Step 1: Create a Custom LookAndFeel

Create a new file `Source/CustomLookAndFeel.h`:

```cpp
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel()
    {
        // Set color scheme
        setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff00ff00)); // Green
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff333333)); // Dark gray
        setColour(juce::Slider::thumbColourId, juce::Colour(0xffffffff)); // White thumb
        setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
        setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    }
    
    // Customize slider drawing
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override
    {
        // Your custom drawing code here
        // See JUCE examples for full implementation
    }
};
```

### Step 2: Use it in PluginEditor

In `PluginEditor.h`, add:
```cpp
#include "CustomLookAndFeel.h"
CustomLookAndFeel customLookAndFeel;
```

In `PluginEditor.cpp` constructor:
```cpp
setLookAndFeel(&customLookAndFeel);
```

In destructor:
```cpp
setLookAndFeel(nullptr);
```

## 3. Custom Slider Graphics

You can draw custom graphics for sliders:

```cpp
void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>(x, y, width, height).reduced(2.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    auto lineW = radius * 0.15f;
    auto arcRadius = radius - lineW * 0.5f;
    
    // Draw background arc
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(bounds.getCentreX(), bounds.getCentreY(), arcRadius, arcRadius,
                                0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff333333));
    g.strokePath(backgroundArc, juce::PathStrokeType(lineW));
    
    // Draw value arc
    juce::Path valueArc;
    valueArc.addCentredArc(bounds.getCentreX(), bounds.getCentreY(), arcRadius, arcRadius,
                          0.0f, rotaryStartAngle, toAngle, true);
    g.setColour(juce::Colour(0xff00ff00));
    g.strokePath(valueArc, juce::PathStrokeType(lineW));
    
    // Draw thumb
    juce::Point<float> thumbPoint(bounds.getCentreX() + arcRadius * std::cos(toAngle - juce::MathConstants<float>::halfPi),
                                   bounds.getCentreY() + arcRadius * std::sin(toAngle - juce::MathConstants<float>::halfPi));
    g.setColour(juce::Colours::white);
    g.fillEllipse(juce::Rectangle<float>(lineW * 2.0f, lineW * 2.0f).withCentre(thumbPoint));
}
```

## 4. Background Images/Gradients

In `paint()`:
```cpp
// Gradient background
juce::ColourGradient gradient(juce::Colour(0xff1a1a1a), 0, 0,
                             juce::Colour(0xff000000), 0, getHeight(), false);
g.setGradientFill(gradient);
g.fillAll();

// Or image background
juce::Image bgImage = juce::ImageCache::getFromMemory(binaryData::background_png, 
                                                      binaryData::background_pngSize);
g.drawImage(bgImage, getLocalBounds().toFloat());
```

## 5. Custom Fonts

```cpp
// Load custom font
juce::Typeface::Ptr customFont = juce::Typeface::createSystemTypefaceFor(
    binaryData::MyFont_ttf, binaryData::MyFont_ttfSize);
juce::Font font(customFont);
font.setHeight(16.0f);
g.setFont(font);
```

## 6. Animation and Effects

For animated UI elements, use `juce::Timer`:

```cpp
class PluginEditor : public juce::AudioProcessorEditor, public juce::Timer
{
    void timerCallback() override
    {
        // Update animation
        repaint();
    }
};
```

## Quick Color Reference

Common color IDs you can customize:
- `juce::Slider::rotarySliderFillColourId` - Filled arc color
- `juce::Slider::rotarySliderOutlineColourId` - Background arc color
- `juce::Slider::thumbColourId` - Thumb/indicator color
- `juce::Slider::textBoxTextColourId` - Text box text color
- `juce::Slider::textBoxBackgroundColourId` - Text box background
- `juce::Label::textColourId` - Label text color
- `juce::ResizableWindow::backgroundColourId` - Window background

## Example: Dark Theme

```cpp
setColour(juce::ResizableWindow::backgroundColourId, juce::Colour(0xff1a1a1a));
setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff4a9eff));
setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff2a2a2a));
setColour(juce::Slider::thumbColourId, juce::Colour(0xffffffff));
setColour(juce::Label::textColourId, juce::Colour(0xffcccccc));
```

## Resources

- JUCE LookAndFeel documentation: https://docs.juce.com/master/classLookAndFeel.html
- JUCE examples: Check `examples/DemoRunner` in JUCE repository
- Color picker: Use `juce::Colour::fromString("#FF0000")` for hex colors

