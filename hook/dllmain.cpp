#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <share.h>
#include <mutex>
#include "MinHook.h"
#include "h2/decomp.h"
#include "h2/hook.h"

namespace h2 {

std::vector<HookEntry>& Registry() {
    static std::vector<HookEntry> r;   // function-local: safe against static-init order across translation units
    return r;
}

HookRegistrar::HookRegistrar(uintptr_t address, void* detour, void** original, const char* name,
                             const uint8_t* expected, size_t expectedLen) {
    Registry().push_back({address, detour, original, name, expected, expectedLen});
}

static std::vector<void (*)()>& ShutdownList() { static std::vector<void (*)()> v; return v; }
void AtShutdown(void (*fn)()) { ShutdownList().push_back(fn); }

static std::vector<void (*)()>& StartupList() { static std::vector<void (*)()> v; return v; }
void AtStartup(void (*fn)()) { StartupList().push_back(fn); }

static std::mutex g_logLock;
static FILE* g_log = nullptr;

void Log(const char* fmt, ...) {
    std::lock_guard<std::mutex> lock(g_logLock);
    if (!g_log) return;
    SYSTEMTIME t; GetLocalTime(&t);
    fprintf(g_log, "%02d:%02d:%02d.%03d ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    va_list ap; va_start(ap, fmt); vfprintf(g_log, fmt, ap); va_end(ap);
    fputc('\n', g_log);
    fflush(g_log);
}

// "[hooks]\n0043EE00=0" in h2re.ini disables a single hook (bisecting a bad reimplementation).
static bool HookEnabled(uintptr_t address) {
    char key[16]; sprintf_s(key, "%08X", (unsigned)address);
    return GetPrivateProfileIntA("hooks", key, 1, ".\\h2re.ini") != 0;
}

// Is `len` bytes at `address` committed, executable and equal to `expected`? Never faults on unmapped memory.
static bool BytesMatch(const HookEntry& h, const char** why) {
    if (!h.expected) return true;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(reinterpret_cast<void*>(h.address), &mbi, sizeof(mbi))) { *why = "address not mapped"; return false; }
    if (mbi.State != MEM_COMMIT)                                              { *why = "address not committed"; return false; }
    const DWORD exec = PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & exec))                                                { *why = "address not executable"; return false; }
    if (h.address + h.expectedLen > reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize) { *why = "range crosses region end"; return false; }
    if (memcmp(reinterpret_cast<void*>(h.address), h.expected, h.expectedLen) != 0)               { *why = "original bytes differ (patched or different build)"; return false; }
    return true;
}

int InstallAllHooks() {
    // Phase 1: validate + create (nothing is live yet, so logging here cannot deadlock a game thread).
    // Phase 2: enable everything in ONE queued batch so MinHook freezes the game's threads only once, briefly.
    // Phase 3: report. (Logging while threads are frozen could deadlock if a frozen thread held the log lock.)
    struct Result { const HookEntry* h; const char* status; };
    std::vector<Result> results;
    std::vector<void*> toEnable;
    for (const HookEntry& h : Registry()) {
        const char* why = "";
        if (!HookEnabled(h.address)) { results.push_back({&h, "skip: disabled in h2re.ini"}); continue; }
        if (!BytesMatch(h, &why))    { results.push_back({&h, why}); continue; }
        void* target = reinterpret_cast<void*>(h.address);
        MH_STATUS s = MH_CreateHook(target, h.detour, h.original);
        if (s == MH_OK) s = MH_QueueEnableHook(target);
        if (s == MH_OK) { toEnable.push_back(target); results.push_back({&h, nullptr}); }
        else            { results.push_back({&h, MH_StatusToString(s)}); }
    }
    MH_STATUS applied = toEnable.empty() ? MH_OK : MH_ApplyQueued();
    int installed = 0;
    for (const Result& r : results) {
        if (!r.status && applied == MH_OK) { ++installed; Log("hooked  %08X %s", (unsigned)r.h->address, r.h->name); }
        else Log("skip    %08X %s (%s)", (unsigned)r.h->address, r.h->name, r.status ? r.status : MH_StatusToString(applied));
    }
    return installed;
}

} // namespace h2

static DWORD WINAPI InitThread(LPVOID) {
    MoveFileExA("h2re.log", "h2re.prev.log", MOVEFILE_REPLACE_EXISTING);   // keep the previous run's log
    h2::g_log = _fsopen("h2re.log", "w", _SH_DENYWR);   // readers allowed: the log can be read while the game runs
    char exe[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, exe, MAX_PATH);
    h2::Log("h2hook loaded into %s (image base %p)", exe, (void*)GetModuleHandleA(nullptr));
    h2::DiagInstall();
    if (MH_Initialize() != MH_OK) { h2::Log("MH_Initialize failed"); return 1; }
    int n = h2::InstallAllHooks();
    h2::Log("h2hook ready: %d of %zu hooks installed", n, h2::Registry().size());
    h2::TraceInstall();
    h2::DecompInstall();      // after the tracer: it must know which addresses the tracer owns
    h2::FpuProbeInstall();
    for (auto fn : h2::StartupList()) fn();
    // h2launch keeps the game suspended until this event is set, so that even the functions that run during the game's own
    // static initialisation (the *_ClassInfo_init family) are already traced / replaced. No launcher: the open fails, nothing happens.
    for (int i = 0; i < 200 && !h2::DecompFirstApplyDone(); ++i) Sleep(25);
    char evName[64];
    sprintf_s(evName, "Local\\h2hook_ready_%lu", GetCurrentProcessId());
    if (HANDLE ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, evName)) {
        SetEvent(ev);
        CloseHandle(ev);
        h2::Log("h2hook: told the launcher the hooks are in place");
    }
    return 0;
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        // Never do real work under the loader lock: hand off to a thread.
        HANDLE t = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        if (t) CloseHandle(t);
    } else if (reason == DLL_PROCESS_DETACH) {
        for (auto fn : h2::ShutdownList()) fn();
        h2::Log("h2hook unloading");
    }
    return TRUE;
}
