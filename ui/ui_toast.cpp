#include "ui_toast.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <wchar.h>
#include <stdint.h>

/* WinRT ABI declarations (provided by runtimeobject.lib, shipped with Windows). */
typedef void *BST_HSTRING;

extern "C" {
HRESULT WINAPI RoInitialize(int type);
void WINAPI RoUninitialize();
HRESULT WINAPI RoGetActivationFactory(BST_HSTRING classId, const GUID *iid, void **factory);
HRESULT WINAPI RoActivateInstance(BST_HSTRING classId, void **instance);
HRESULT WINAPI WindowsCreateString(const wchar_t *src, UINT32 len, BST_HSTRING *out);
HRESULT WINAPI WindowsDeleteString(BST_HSTRING string);
}

namespace batterysentinel_ui {

namespace {

/* Stable WinRT interface IDs (from windows.ui.notifications.idl /
 * windows.data.xml.dom.idl). GUID = {Data1, Data2, Data3, {Data4[8]}}. */
const GUID kIidIToastNotificationManagerStatics = {
    0x50ac103f, 0xd235, 0x4598, {0xbb, 0xef, 0x98, 0xfe, 0x4d, 0x1a, 0x3a, 0xd4}};
const GUID kIidIToastNotificationFactory = {
    0x04124b20, 0x82c6, 0x4229, {0xb1, 0x09, 0xfd, 0x9e, 0xd4, 0x66, 0x2b, 0x53}};
const GUID kIidIXmlDocument = {
    0xf7f3a506, 0x1e87, 0x42d6, {0xbc, 0xfb, 0xb8, 0xc8, 0x09, 0xfa, 0x54, 0x94}};
const GUID kIidIXmlDocumentIO = {
    0x6cd0e74e, 0xee65, 0x4489, {0x9e, 0xbf, 0xca, 0x43, 0xe8, 0x7b, 0xa6, 0x37}};

/* Minimal vtables. IInspectable = IUnknown(3) + GetIids/GetRuntimeClassName/
 * GetTrustLevel(3); interface methods follow in IDL declaration order. */
struct IInspectableVtbl {
    HRESULT(WINAPI *QueryInterface)(void *, const GUID *, void **);
    ULONG(WINAPI *AddRef)(void *);
    ULONG(WINAPI *Release)(void *);
    HRESULT(WINAPI *GetIids)(void *, ULONG *, GUID **);
    HRESULT(WINAPI *GetRuntimeClassName)(void *, BST_HSTRING *);
    HRESULT(WINAPI *GetTrustLevel)(void *, int *);
};
struct IToastMgrVtbl {
    IInspectableVtbl base;
    HRESULT(WINAPI *CreateToastNotifier)(void *, void **);
    HRESULT(WINAPI *CreateToastNotifierWithId)(void *, BST_HSTRING, void **);
    HRESULT(WINAPI *GetTemplateContent)(void *, int32_t, void **);
};
struct IToastFactoryVtbl {
    IInspectableVtbl base;
    HRESULT(WINAPI *CreateToastNotification)(void *, void *, void **);
};
struct IToastNotifierVtbl {
    IInspectableVtbl base;
    HRESULT(WINAPI *Show)(void *, void *);
    HRESULT(WINAPI *Hide)(void *, void *);
    HRESULT(WINAPI *get_Setting)(void *, int *);
    HRESULT(WINAPI *AddToSchedule)(void *, void *);
    HRESULT(WINAPI *RemoveFromSchedule)(void *, void *);
    HRESULT(WINAPI *GetScheduledToastNotifications)(void *, void **);
};
struct IXmlDocIoVtbl {
    IInspectableVtbl base;
    HRESULT(WINAPI *LoadXml)(void *, BST_HSTRING);
    HRESULT(WINAPI *LoadXmlWithSettings)(void *, BST_HSTRING, void *);
    HRESULT(WINAPI *SaveXml)(void *, BST_HSTRING *);
};
struct IUnknownVtbl3 {
    HRESULT(WINAPI *QueryInterface)(void *, const GUID *, void **);
    ULONG(WINAPI *AddRef)(void *);
    ULONG(WINAPI *Release)(void *);
};

inline void *VtblOf(void *obj) { return *reinterpret_cast<void **>(obj); }
inline HRESULT QueryIface(void *obj, const GUID &iid, void **out) {
    return reinterpret_cast<IUnknownVtbl3 *>(VtblOf(obj))->QueryInterface(obj, &iid, out);
}
inline ULONG ReleaseObj(void *obj) {
    return reinterpret_cast<IUnknownVtbl3 *>(VtblOf(obj))->Release(obj);
}

BST_HSTRING MakeString(const wchar_t *s) {
    BST_HSTRING h = nullptr;
    if (!s) return nullptr;
    WindowsCreateString(s, static_cast<UINT32>(wcslen(s)), &h);
    return h;
}

/* Global init refcount — guarded by the UI thread in practice; Interlocked
 * keeps it correct if a background refresh ever overlaps. */
volatile LONG g_ro_refs = 0;

bool EnsureRo() {
    if (InterlockedIncrement(&g_ro_refs) == 1) {
        HRESULT hr = RoInitialize(1); /* RO_INIT_MULTITHREADED */
        if (FAILED(hr)) {
            InterlockedDecrement(&g_ro_refs);
            return false;
        }
    }
    return true;
}

/* XML-escape text for safe embedding in a toast <text> node. */
void XmlEscape(const wchar_t *src, wchar_t *dst, size_t dst_chars) {
    if (!dst || dst_chars == 0) return;
    size_t o = 0;
    if (src) {
        for (const wchar_t *p = src; *p && o + 7 < dst_chars; ++p) {
            switch (*p) {
                case L'&': dst[o++] = L'&'; dst[o++] = L'a'; dst[o++] = L'm'; dst[o++] = L'p'; dst[o++] = L';'; break;
                case L'<': dst[o++] = L'&'; dst[o++] = L'l'; dst[o++] = L't'; dst[o++] = L';'; break;
                case L'>': dst[o++] = L'&'; dst[o++] = L'g'; dst[o++] = L't'; dst[o++] = L';'; break;
                case L'"': dst[o++] = L'&'; dst[o++] = L'q'; dst[o++] = L'u'; dst[o++] = L'o'; dst[o++] = L't'; dst[o++] = L';'; break;
                case L'\'': dst[o++] = L'&'; dst[o++] = L'a'; dst[o++] = L'p'; dst[o++] = L'o'; dst[o++] = L's'; dst[o++] = L';'; break;
                default: dst[o++] = *p; break;
            }
        }
    }
    dst[o] = L'\0';
}

const wchar_t *kAppId = L"BatterySentinel";

} /* namespace */

void ToastInit() {
    EnsureRo();
}

void ToastShutdown() {
    if (InterlockedDecrement(&g_ro_refs) == 0) {
        RoUninitialize();
    } else if (g_ro_refs < 0) {
        InterlockedExchange(&g_ro_refs, 0);
    }
}

void ToastShowWarning(const wchar_t *title, const wchar_t *body) {
    if (!title || !body || !body[0]) return;
    if (!EnsureRo()) return;

    wchar_t esc_title[256] = {};
    wchar_t esc_body[512] = {};
    XmlEscape(title, esc_title, ARRAYSIZE(esc_title));
    XmlEscape(body, esc_body, ARRAYSIZE(esc_body));

    void *mgr = nullptr;
    void *notifier = nullptr;
    void *inspectable = nullptr;
    void *xmlDoc = nullptr;
    void *xmlIo = nullptr;
    void *factory = nullptr;
    void *toast = nullptr;
    BST_HSTRING hsMgr = nullptr, hsAppId = nullptr, hsXmlCls = nullptr;
    BST_HSTRING hsXml = nullptr, hsToastCls = nullptr;

    BST_HSTRING hsEmpty = nullptr;
    WindowsCreateString(L"", 0, &hsEmpty);
    (void)hsEmpty;

    do {
        hsMgr = MakeString(L"Windows.UI.Notifications.ToastNotificationManager");
        if (FAILED(RoGetActivationFactory(hsMgr, &kIidIToastNotificationManagerStatics, &mgr)) || !mgr) break;

        hsAppId = MakeString(kAppId);
        if (FAILED(reinterpret_cast<IToastMgrVtbl *>(VtblOf(mgr))->CreateToastNotifierWithId(mgr, hsAppId, &notifier)) || !notifier) break;

        hsXmlCls = MakeString(L"Windows.Data.Xml.Dom.XmlDocument");
        if (FAILED(RoActivateInstance(hsXmlCls, &inspectable)) || !inspectable) break;
        if (FAILED(QueryIface(inspectable, kIidIXmlDocument, &xmlDoc)) || !xmlDoc) break;
        if (FAILED(QueryIface(xmlDoc, kIidIXmlDocumentIO, &xmlIo)) || !xmlIo) break;

        wchar_t xml[1536] = {};
        _snwprintf(xml, ARRAYSIZE(xml) - 1,
                   L"<toast scenario=\"default\" duration=\"short\"><visual>"
                   L"<binding template=\"ToastGeneric\">"
                   L"<text hint-style=\"subtitle\">%ls</text>"
                   L"<text hint-style=\"body\">%ls</text>"
                   L"</binding></visual></toast>",
                   esc_title, esc_body);
        xml[ARRAYSIZE(xml) - 1] = L'\0';
        hsXml = MakeString(xml);
        if (FAILED(reinterpret_cast<IXmlDocIoVtbl *>(VtblOf(xmlIo))->LoadXml(xmlIo, hsXml))) break;

        hsToastCls = MakeString(L"Windows.UI.Notifications.ToastNotification");
        if (FAILED(RoGetActivationFactory(hsToastCls, &kIidIToastNotificationFactory, &factory)) || !factory) break;
        if (FAILED(reinterpret_cast<IToastFactoryVtbl *>(VtblOf(factory))->CreateToastNotification(factory, xmlDoc, &toast)) || !toast) break;

        reinterpret_cast<IToastNotifierVtbl *>(VtblOf(notifier))->Show(notifier, toast);
    } while (false);

    if (toast) ReleaseObj(toast);
    if (factory) ReleaseObj(factory);
    if (xmlIo) ReleaseObj(xmlIo);
    if (xmlDoc) ReleaseObj(xmlDoc);
    if (inspectable) ReleaseObj(inspectable);
    if (notifier) ReleaseObj(notifier);
    if (mgr) ReleaseObj(mgr);
    if (hsToastCls) WindowsDeleteString(hsToastCls);
    if (hsXml) WindowsDeleteString(hsXml);
    if (hsXmlCls) WindowsDeleteString(hsXmlCls);
    if (hsAppId) WindowsDeleteString(hsAppId);
    if (hsMgr) WindowsDeleteString(hsMgr);
}

} /* namespace batterysentinel_ui */
