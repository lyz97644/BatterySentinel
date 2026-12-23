#ifndef BATTERYSENTINEL_UI_TRAY_H
#define BATTERYSENTINEL_UI_TRAY_H

#include "ui_internal.h"

namespace batterysentinel_ui {

bool TrayInit(HWND host_hwnd);
void TrayShutdown();

/* Sync all tray icons (1 fallback icon if 0 pinned devices are active, or 1 dedicated icon per pinned device). */
void TraySyncAll(
    const batterysentinel_device_view_t *devices,
    size_t count,
    const char (*pinned_ids)[64],
    size_t pinned_count,
    TrayStyle style,
    float tray_scale
);

/* Re-add all active tray icons after Explorer restart ("TaskbarCreated"). */
void TrayHandleTaskbarCreated();

/* Query exact screen rectangle for a tray icon uID (falls back across cursor/first active slot). */
bool TrayGetIconRectForUid(UINT tray_uid, RECT *out_rc);

/* Query screen anchor point for a specific tray icon uID (0 = first active icon, falls back to cursor). */
POINT TrayGetAnchorPoint(UINT tray_uid = 0);

/* Resolve taskbar-visible anchor point (prefers unpinned BatterySentinel logo, else pinned icon on taskbar,
 * else overflow/chevron area when all icons are inside the overflow popup). */
bool TrayGetTaskbarAnchorPoint(POINT *out_pt);

/* Resolve which device index in UiState::devices corresponds to a clicked tray icon uID (-1 if fallback/none). */
int TrayFindDeviceIndexForUid(UINT tray_uid);

/* Drop cached Direct2D/DirectWrite factories when resident idle in tray (recreated lazily on next icon change). */
void TrayReleaseRenderCache();
// Tray icons and taskbar surfaces are drawn on the same UI thread.
HRESULT CreateTrayRenderTarget(const D2D1_RENDER_TARGET_PROPERTIES &props, ID2D1DCRenderTarget **out);

/* Show a Windows native system balloon notification (prefers device's pinned tray slot, else Slot 0).
 * info_flags selects NIIF_WARNING (low battery) or NIIF_INFO (fully charged). */
void TrayShowBalloon(const char *preferred_device_id, const wchar_t *title,
                     const wchar_t *body, DWORD info_flags);
void TrayShowWarningBalloon(const char *preferred_device_id, const wchar_t *title, const wchar_t *body);

} /* namespace batterysentinel_ui */

#endif /* BATTERYSENTINEL_UI_TRAY_H */
