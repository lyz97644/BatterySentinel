#ifndef BATTERYSENTINEL_UI_BRAND_H
#define BATTERYSENTINEL_UI_BRAND_H

#include "ui_internal.h"

namespace batterysentinel_ui {

/**
 * Draw the full BatterySentinel vector wordmark ("LYZ · Leo Sentinel" emblem +
 * LYZ monogram letters) fitted inside `bounds` (left-aligned, vertically centered).
 *
 * `progress` in [0.0f .. 1.0f] drives the entrance animation where the emblem and
 * the L -> Y -> Z letter strokes draw in sequence.
 */
void DrawBatterySentinelWordmark(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    const D2D1_RECT_F &bounds,
    bool is_dark,
    float progress,
    float alpha
);

/**
 * Draw the standalone BatterySentinel emblem (shield + battery + "L" monogram +
 * charging bolt) centered at `(cx, cy)` with outer radius `radius` and completely
 * transparent background (no backdrop).
 *
 * Set `compact_tray = true` for a single-ink taskbar-optimized variant (shield
 * outline only), or `false` for the full-color panel/about display.
 */
void DrawBatterySentinelLogo(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    float cx,
    float cy,
    float radius,
    bool is_dark,
    bool compact_tray,
    float progress,
    float alpha
);

} /* namespace batterysentinel_ui */

#endif /* BATTERYSENTINEL_UI_BRAND_H */
