#ifndef BATTERYSENTINEL_UI_ABOUT_DLG_H
#define BATTERYSENTINEL_UI_ABOUT_DLG_H

#include "ui_internal.h"

namespace batterysentinel_ui {

struct UpdateInfo;

/* Show Apple-style "关于 BatterySentinel" modal sheet with version, author, and in-app SHA256 auto-updater.
 * If prefetched_update has an available newer version, opens directly on the update-ready view.
 * Returns true if the silent installer was launched and BatterySentinel should quit immediately to upgrade. */
bool ShowAboutDialog(HWND owner, bool is_dark, const UpdateInfo *prefetched_update = nullptr);

} /* namespace batterysentinel_ui */

#endif /* BATTERYSENTINEL_UI_ABOUT_DLG_H */
