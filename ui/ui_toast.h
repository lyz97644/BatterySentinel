#ifndef BATTERYSENTINEL_UI_TOAST_H
#define BATTERYSENTINEL_UI_TOAST_H

namespace batterysentinel_ui {

/* Windows notification-center (WinRT Toast) backend.
 *
 * Uses only the OS WinRT COM ABI (runtimeobject.dll) via hand-written minimal
 * vtables — no C++/WinRT, no WRL, no third-party runtime, no network access.
 * Toast notifications persist in Action Center / Notification Center so the
 * user can review them later, unlike the transient tray balloon.
 *
 * All calls are safe to invoke from the UI thread; initialization is refcounted
 * and idempotent. */
void ToastInit();
void ToastShutdown();

/* Show a warning toast in the Windows notification center.
 * title/body are UTF-16; they are XML-escaped internally. */
void ToastShowWarning(const wchar_t *title, const wchar_t *body);

} /* namespace batterysentinel_ui */

#endif /* BATTERYSENTINEL_UI_TOAST_H */
