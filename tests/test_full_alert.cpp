/* Automated harness for full-charge alert state machine.
 * Trigger condition: device is CHARGING and its reported level reaches 100%.
 * Intercepts TrayShowBalloon / ToastShowWarning via linker --wrap so no real
 * Windows notification is emitted during the test. Uses an isolated APPDATA. */
#include "batterysentinel_ui_api.h"
#include "ui_internal.h"
#include <windows.h>
#include <stdio.h>
#include <wchar.h>

using namespace batterysentinel_ui;

static int g_tray_count = 0;
static int g_toast_count = 0;
static DWORD g_last_flags = 0;
static wchar_t g_last_title[128] = {};
static wchar_t g_last_body[256] = {};

extern "C" void __wrap__ZN18batterysentinel_ui15TrayShowBalloonEPKcPKwS3_m(
    const char *, const wchar_t *title, const wchar_t *body, unsigned long flags) {
    ++g_tray_count;
    g_last_flags = static_cast<DWORD>(flags);
    wcsncpy(g_last_title, title ? title : L"", 127);
    g_last_title[127] = L'\0';
    wcsncpy(g_last_body, body ? body : L"", 255);
    g_last_body[255] = L'\0';
}

extern "C" void __wrap__ZN18batterysentinel_ui16ToastShowWarningEPKwS1_(
    const wchar_t *title, const wchar_t *body) {
    ++g_toast_count;
    wcsncpy(g_last_title, title ? title : L"", 127);
    g_last_title[127] = L'\0';
    wcsncpy(g_last_body, body ? body : L"", 255);
    g_last_body[255] = L'\0';
}

static int g_assertions = 0;
static void Check(bool ok, const char *label) {
    ++g_assertions;
    if (!ok) {
        fprintf(stderr, "FAIL: %s (tray=%d toast=%d flags=0x%lx title=%ls body=%ls)\n",
                label, g_tray_count, g_toast_count,
                static_cast<unsigned long>(g_last_flags), g_last_title, g_last_body);
        ExitProcess(1);
    }
}

static void Pump(int ms) {
    uint64_t end = GetTickCount64() + static_cast<uint64_t>(ms);
    while (GetTickCount64() < end) {
        MSG msg = {};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        Sleep(10);
    }
}

static void Feed(int pct, batterysentinel_power_state_t pwr) {
    batterysentinel_device_view_t d = {};
    strcpy(d.id, "test-full-alert-mouse");
    wcscpy(d.name, L"Test Mouse");
    d.kind = BATTERYSENTINEL_DEV_MOUSE;
    d.battery_percent = static_cast<int8_t>(pct);
    d.power_state = pwr;
    d.conn = BATTERYSENTINEL_CONN_DONGLE_24G;
    d.is_low_battery = (pct <= 20 && pwr == BATTERYSENTINEL_PWR_DISCHARGING);
    batterysentinel_ui_on_devices_changed(&d, 1);
    Pump(120);
}

int main() {
    wchar_t tmp[MAX_PATH] = {};
    GetTempPathW(MAX_PATH, tmp);
    wchar_t appdata[MAX_PATH] = {};
    _snwprintf(appdata, MAX_PATH - 1, L"%lsBatterySentinelFullAlertTest%lu", tmp,
               static_cast<unsigned long>(GetCurrentProcessId()));
    appdata[MAX_PATH - 1] = L'\0';
    CreateDirectoryW(appdata, nullptr);
    SetEnvironmentVariableW(L"APPDATA", appdata);

    if (batterysentinel_ui_init(nullptr, nullptr) != 0) {
        fprintf(stderr, "FAIL: ui_init\n");
        return 1;
    }
    /* Let the initial scan transition settle before feeding snapshots. */
    Pump(1350);

    ActionSetFullAlert(true);
    ActionSetAlert(true, 20);
    ActionSetNotifyMode(NOTIFY_MODE_BOTH);

    /* Charging below 100% must not notify. */
    Feed(60, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 0 && g_toast_count == 0, "charging-only must not notify");

    /* CHARGING + 100% is the trigger condition. */
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 1 && g_toast_count == 1, "charging->100% must notify on both channels");
    Check((g_last_flags & NIIF_ICON_MASK) == NIIF_INFO, "full-charge balloon uses NIIF_INFO");
    Check(wcscmp(g_last_title, L"已充满电") == 0, "full-charge title is localized");
    Check(wcsstr(g_last_body, L"Test Mouse") != nullptr, "full-charge body includes device name");

    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 1 && g_toast_count == 1, "sustained charging at 100% must not re-notify");

    /* New charge cycle: unplug, plug again, reach 100% -> notify again. */
    Feed(99, BATTERYSENTINEL_PWR_DISCHARGING);
    Feed(40, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 2 && g_toast_count == 2, "new charge cycle must notify again");

    /* Disabling full-charge alert suppresses notifications. */
    ActionSetFullAlert(false);
    Feed(40, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 2 && g_toast_count == 2, "disabled full-charge alert must stay silent");

    /* Re-enabling while already charging at 100% must not fire retroactively. */
    ActionSetFullAlert(true);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 2 && g_toast_count == 2, "re-enable on full device must not retro-fire");
    Feed(40, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 3 && g_toast_count == 3, "re-enabled full-charge alert works");

    /* Notify method: tray only. */
    ActionSetNotifyMode(NOTIFY_MODE_TRAY);
    Feed(30, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 4 && g_toast_count == 3, "TRAY mode sends only balloon");

    /* Notify method: notification center only. */
    ActionSetNotifyMode(NOTIFY_MODE_CENTER);
    Feed(30, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 4 && g_toast_count == 4, "CENTER mode sends only toast");

    /* Low-battery regression with shared notify mode. */
    ActionSetNotifyMode(NOTIFY_MODE_BOTH);
    Feed(15, BATTERYSENTINEL_PWR_DISCHARGING);
    Check(g_tray_count == 5 && g_toast_count == 5, "low-battery alert still works");
    Check((g_last_flags & NIIF_ICON_MASK) == NIIF_WARNING, "low-battery balloon uses NIIF_WARNING");
    Check(wcscmp(g_last_title, L"低电量警告") == 0, "low-battery title is localized");

    /* 100% alone is not enough: the device must be CHARGING.
     * Discharging / UNKNOWN / PWR_FULL at 100% must all stay silent. */
    Feed(75, BATTERYSENTINEL_PWR_DISCHARGING);
    Feed(100, BATTERYSENTINEL_PWR_DISCHARGING);
    Check(g_tray_count == 5 && g_toast_count == 5, "100% DISCHARGING must not notify");

    Feed(80, BATTERYSENTINEL_PWR_UNKNOWN);
    Feed(100, BATTERYSENTINEL_PWR_UNKNOWN);
    Check(g_tray_count == 5 && g_toast_count == 5, "100% UNKNOWN must not notify");

    Feed(60, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_FULL);
    Check(g_tray_count == 5 && g_toast_count == 5, "PWR_FULL without CHARGING must not notify");

    /* Fullness judged by 100% level, not by PWR_FULL: charging at 100% fires. */
    Feed(40, BATTERYSENTINEL_PWR_CHARGING);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 6 && g_toast_count == 6, "CHARGING + 100% fires without PWR_FULL");
    Check(wcscmp(g_last_title, L"已充满电") == 0, "100%-based title is localized");
    Check(wcsstr(g_last_body, L"Test Mouse") != nullptr, "100%-based body includes device name");

    /* A non-charging 100% blip must not cause a duplicate when CHARGING resumes. */
    Feed(100, BATTERYSENTINEL_PWR_FULL);
    Feed(100, BATTERYSENTINEL_PWR_CHARGING);
    Check(g_tray_count == 6 && g_toast_count == 6, "state blip at 100% must not duplicate");

    batterysentinel_ui_shutdown();
    printf("test_full_alert: %d/%d assertions passed\n", g_assertions, g_assertions);
    return 0;
}
