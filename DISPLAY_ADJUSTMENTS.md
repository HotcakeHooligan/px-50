# Display Area Adjustments

## Font Sizes

You can adjust the font sizes for the pitch display area by modifying these constants in `Source/PluginEditor.h`:

```cpp
static constexpr float PITCH_NAME_FONT_SIZE = 30.0f;   // "Pitch 1", "Pitch 2", etc.
static constexpr float PITCH_VALUE_FONT_SIZE = 30.0f;  // "+0.0", "-1.2", etc.
```

## Position Adjustments

You can fine-tune the position of the entire display area by modifying these constants in `Source/PluginEditor.h`:

```cpp
static constexpr int DISPLAY_X_OFFSET = 0;  // Adjust horizontal position (positive = right, negative = left)
static constexpr int DISPLAY_Y_OFFSET = 0;  // Adjust vertical position (positive = down, negative = up)
```

The display area is positioned at:
- Base X: 53 + DISPLAY_X_OFFSET
- Base Y: 77 + DISPLAY_Y_OFFSET
- Size: 745 x 85 pixels

## Example Adjustments

To make the text larger:
```cpp
static constexpr float PITCH_NAME_FONT_SIZE = 18.0f;
static constexpr float PITCH_VALUE_FONT_SIZE = 24.0f;
```

To move the display area 5 pixels to the right and 3 pixels down:
```cpp
static constexpr int DISPLAY_X_OFFSET = 5;
static constexpr int DISPLAY_Y_OFFSET = 3;
```

After making changes, rebuild the plugin:
```bash
./build.sh
```

