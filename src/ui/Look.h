/*
 * Diamond Skin — dark green / orange / neon pink diamond knobs
 * Add this to src/ui/Look.h in the PROBLEM-6-VST repo
 */

#pragma once
#include <juce_gui_extra/juce_gui_extra.h>

// ============================================================================
// Diamond skin colour palette
// ============================================================================
namespace p67::diamond
{
    const juce::Colour panelTop{0xff05140d};      // deep dark green panel
    const juce::Colour panelBottom{0xff020a07};   // darker bottom
    const juce::Colour panelFace{0xff0a1c15};     // panel face with diamond texture
    const juce::Colour frame{0xff3d6b52};         // section frame dark green
    const juce::Colour frameBright{0xff5a8a6d};   // lighter frame highlight
    const juce::Colour legend{0xffe0f5ea};        // off-white text
    const juce::Colour dim{0xff7aa590};           // muted green-grey
    const juce::Colour orange{0xffff8f2a};        // bright orange
    const juce::Colour orangeHot{0xffff5a00};     // hotter orange
    const juce::Colour pink{0xffff007f};          // neon pink
    const juce::Colour pinkHot{0xffff66cc};       // brighter pink
    const juce::Colour purple{0xffbf00ff};        // glowing purple
    const juce::Colour purpleHot{0xffdf80ff};     // lighter purple glow
    const juce::Colour redLed{0xffff2d1c};
    const juce::Colour ledOff{0xff4a1612};
    const juce::Colour segOn{0xffff5a00};
    const juce::Colour segOff{0xff1a2a20};
    const juce::Colour buttonTop{0xff1d3d2c};
    const juce::Colour buttonBottom{0xff0a1f15};
    const juce::Colour progButton{0xffb8ac98};
    const juce::Colour accent{0xffffb35c};
}

// ============================================================================
// Diamond skin Look extension
// Add this enum to the existing p67::Look struct:
// enum LookType { OG, LCD, DIAMOND };
// ============================================================================

// Diamond skin: drawRotarySlider override for pink diamond knobs
inline void drawDiamondKnob(juce::Graphics& g, int x, int y, int w, int h,
                            float pos, float a0, float a1, juce::Slider& slider)
{
    using namespace juce;
    using namespace p67::diamond;

    auto r = Rectangle<float>((float)x, (float)y, (float)w, (float)h).toFloat().reduced(4.0f);
    float cx = r.getCentreX();
    float cy = r.getCentreY();
    float radius = jmin(r.getWidth(), r.getHeight()) * 0.42f;

    // Sweep angle: -135 to +135 degrees (matches HTML version)
    float angle = a0 + (a1 - a0) * pos;
    float rad = angle * MathConstants<float>::pi / 180.0f;

    // ---- Faceted diamond gem body ----
    Path diamond;
    diamond.addCentredArc(cx, cy, radius * 0.92f, radius * 0.92f, 0.0f, 0.0f, MathConstants<float>::twoPi);
    diamond.closeSubPath();

    // Outer gem glow
    g.setColour(pink.withAlpha(0.5f));
    g.fillPath(diamond);

    // Diamond facets (top vertex facing up)
    Path facets;
    facets.startNewSubPath(cx, cy - radius * 0.7f);
    facets.lineTo(cx + radius * 0.5f, cy + radius * 0.3f);
    facets.lineTo(cx - radius * 0.5f, cy + radius * 0.3f);
    facets.lineTo(cx, cy - radius * 0.7f);
    facets.closeSubPath();

    // Bottom facets
    facets.startNewSubPath(cx, cy + radius * 0.4f);
    facets.lineTo(cx + radius * 0.7f, cy - radius * 0.2f);
    facets.lineTo(cx - radius * 0.7f, cy - radius * 0.2f);
    facets.lineTo(cx, cy + radius * 0.4f);
    facets.closeSubPath();

    g.setColour(Colour(0xff000000).withAlpha(0.3f));
    g.strokePath(facets, PathStrokeType(1.5f));

    // Neon pink fill
    ColourGradient grad(pink, cx, cy - radius * 0.6f, pinkHot, cx, cy + radius * 0.6f);
    grad.addColour(0.35f, Colour(0xffff3399));
    grad.addColour(0.65f, Colour(0xff99004d));
    g.setGradientFill(grad);
    g.fillPath(diamond);

    // Bright rim
    g.setColour(Colour(0xffffffff).withAlpha(0.9f));
    g.strokePath(diamond, PathStrokeType(1.2f));

    // ---- Pointer ----
    Path pointer;
    pointer.addRectangle(-2.0f, -16.0f, 4.0f, 16.0f);
    pointer.applyTransform(AffineTransform::rotation(rad).translated(cx, cy));
    g.setColour(Colours::white);
    g.fillPath(pointer);
    g.setColour(pinkHot);
    g.drawEllipse(cx - 8.0f, cy - 8.0f, 16.0f, 16.0f, 2.0f);
}

// ============================================================================
// Panel face: draw diamond texture backdrop
// ============================================================================
inline void drawDiamondPanelFace(juce::Graphics& g, juce::Rectangle<float> r, int dots, int seed = 67)
{
    using namespace p67::diamond;
    // Deep dark base
    g.setColour(panelFace);
    g.fillAll();

    // Subtle diamond facet overlay (SVG pattern as image would be better,
    // but here we do a simple geometric overlay)
    g.setColour(Colour(0xff3d6b52).withAlpha(0.15f));
    for (int i = 0; i < r.getWidth(); i += 40)
    {
        for (int j = 0; j < r.getHeight(); j += 40)
        {
            Path facet;
            facet.addTriangle(r.getX() + i, r.getY() + j,
                              r.getX() + i + 20, r.getY() + j - 20,
                              r.getX() + i + 40, r.getY() + j);
            g.fillPath(facet);
        }
    }
}

// ============================================================================
// Purple corner LEDs
// ============================================================================
inline void drawPurpleCornerLED(juce::Graphics& g, juce::Point<float> c, float r, float level)
{
    using namespace p67::diamond;
    // Outer glow
    g.setColour(purple.withAlpha(level * 0.4f));
    g.fillEllipse(c.getX() - r * 3.0f, c.getY() - r * 3.0f, r * 6.0f, r * 6.0f);
    g.setColour(purpleHot.withAlpha(level * 0.25f));
    g.fillEllipse(c.getX() - r * 1.8f, c.getY() - r * 1.8f, r * 3.6f, r * 3.6f);
    // Core LED
    g.setColour(purple);
    g.fillEllipse(c.getX() - r, c.getY() - r, r * 2.0f, r * 2.0f);
    g.setColour(Colours::white.withAlpha(0.6f));
    g.fillEllipse(c.getX() - r * 0.4f, c.getY() - r * 0.4f, r * 0.8f, r * 0.8f);
}
