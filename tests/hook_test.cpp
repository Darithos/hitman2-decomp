// hooktest.dll: offline end-to-end test of the REAL h2hook.dll against the REAL bytes of the pristine hitman2.exe, without starting the game.
//
// fnlab_host.exe reserves the game's address range; this DLL copies the pristine exe over it (map_game.h), writes an h2re.ini and a
// h2trace.txt in a scratch directory, loads h2hook.dll (its init thread installs the built-in hooks, the tracer, the [decomp] switch and
// the FPU probe exactly as in the game) and then drives it: flips switches in h2re.ini, reads h2re_decomp.txt / h2re.log / the
// patched code bytes, calls a few functions through the hooks while the DLL patches and unpatches them.
//
//   HOOKTEST_DIR=<scratch dir>  HOOKTEST_PHASE=decomp|trace|gsfail|state|pumpgun  [HOOKTEST_DLL=<h2hook.dll>]  fnlab_host.exe <hitman2.exe> hooktest.dll
// tools/hook_selftest.py wraps this. Nothing here executes game code except ZGEOM_vf003 (a one-line flag test) on a scratch object.
#include <windows.h>
#include <float.h>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "map_game.h"

static int g_fail = 0, g_checks = 0;
#define CHECK(cond, ...)                                                          \
    do {                                                                          \
        ++g_checks;                                                               \
        if (!(cond)) { ++g_fail; printf("  FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } \
    } while (0)

static const uintptr_t kBase = 0x00400000, kEnd = 0x006DE000;
static std::vector<uint8_t> g_snap;                         // the pristine image, taken before h2hook.dll is loaded
static const uintptr_t kGeomFlag = 0x0043B920;              // ZGEOM_vf003: bool __thiscall (this): bit 5 of the dword at +0x14

static std::string Slurp(const char* path) {
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return std::string();
    std::string s;
    char buf[1 << 14];
    DWORD got;
    while (ReadFile(h, buf, sizeof buf, &got, nullptr) && got) s.append(buf, got);
    CloseHandle(h);
    return s;
}

static void WriteIni(const std::string& text) {             // temp file + replace: the watcher never sees a half-written ini
    FILE* f = fopen("h2re.ini.tmp", "wb");
    fwrite(text.data(), 1, text.size(), f);
    fclose(f);
    MoveFileExA("h2re.ini.tmp", "h2re.ini", MOVEFILE_REPLACE_EXISTING);
}

struct Row { uint32_t addr = 0; std::string state, area, name, rest; bool x87 = false, played = false, retrisk = false, entryEax = false; int tier = 0; uint32_t hits = 0; };
struct Status { int reload = 0; size_t on = 0; std::vector<Row> rows; };

static bool ReadStatus(Status* st) {
    const std::string s = Slurp("h2re_decomp.txt");
    *st = Status();
    size_t pos = 0;
    while (pos < s.size()) {
        size_t nl = s.find('\n', pos);
        if (nl == std::string::npos) return false;           // file still being written
        const std::string line = s.substr(pos, nl - pos);
        pos = nl + 1;
        if (line.empty()) continue;
        if (line[0] == '#') { sscanf(line.c_str(), "# reload %d", &st->reload); continue; }
        char state[16] = {}, area[32] = {}, name[128] = {};
        unsigned addr = 0;
        int used = 0;
        int tier = 0;
        unsigned hits = 0;
        if (sscanf(line.c_str(), "%x %15s %31s t%d %127s h=%u %n", &addr, state, area, &tier, name, &hits, &used) < 6) return false;
        Row r;
        r.addr = addr; r.state = state; r.area = area; r.name = name; r.tier = tier; r.hits = hits;
        std::string rest = line.substr(used > 0 ? used : line.size());
        for (bool more = true; more;) {
            more = false;
            if (rest.compare(0, 7, "played ") == 0) { r.played = true; rest.erase(0, 7); more = true; }
            if (rest.compare(0, 8, "retrisk ") == 0) { r.retrisk = true; rest.erase(0, 8); more = true; }
            if (rest.compare(0, 9, "entryeax ") == 0) { r.entryEax = true; rest.erase(0, 9); more = true; }
            if (rest.compare(0, 4, "x87 ") == 0)    { r.x87 = true;    rest.erase(0, 4); more = true; }
        }
        r.rest = rest;
        if (r.state == "ON") ++st->on;
        st->rows.push_back(r);
    }
    return !st->rows.empty();
}

template <class F> static bool WaitUntil(F pred, DWORD ms) {
    const DWORD t0 = GetTickCount();
    for (;;) {
        if (pred()) return true;
        if (GetTickCount() - t0 > ms) return false;
        Sleep(40);
    }
}

// Write the ini and wait until the DLL has processed it (the status file carries a reload counter).
static Status Apply(const std::string& ini) {
    Status before;
    ReadStatus(&before);
    WriteIni(ini);
    Status now;
    const bool ok = WaitUntil([&] { return ReadStatus(&now) && now.reload > before.reload; }, 8000);
    CHECK(ok, "the DLL did not reload h2re.ini within 8 s");
    return now;
}

static bool Patched(uintptr_t addr) { return memcmp(reinterpret_cast<void*>(addr), &g_snap[addr - kBase], 8) != 0; }
static size_t CountPatched(const Status& st) {
    size_t n = 0;
    for (const Row& r : st.rows) n += Patched(r.addr);
    return n;
}
static const Row* Find(const Status& st, const char* name) {
    for (const Row& r : st.rows) if (r.name == name) return &r;
    return nullptr;
}
static bool NameHasClass(const std::string& name, const char* cls) {
    const size_t n = strlen(cls);
    return name.size() > n && _strnicmp(name.c_str(), cls, n) == 0 && name[n] == '_';
}
// The status file and the real code must agree: ON <=> the first bytes are replaced.
static void CheckConsistent(const Status& st, const char* what) {
    size_t wrong = 0;
    for (const Row& r : st.rows) if ((r.state == "ON") != Patched(r.addr)) { if (++wrong <= 3) printf("    %08X %s says %s but patched=%d\n", r.addr, r.name.c_str(), r.state.c_str(), Patched(r.addr)); }
    CHECK(wrong == 0, "%s: %zu rows disagree with the code bytes", what, wrong);
}

typedef bool(__thiscall* FlagFn)(void*);
static bool CallGeom(uint32_t flags) {
    alignas(16) uint8_t obj[0x40] = {};
    memcpy(obj + 0x14, &flags, 4);
    return reinterpret_cast<FlagFn>(kGeomFlag)(obj);
}

// ---- a __cdecl function behind the hook stub (EditPrint 0x00415BA0: `uint32_t __cdecl (uint32_t arg)` = obj->vf11(obj, 0x00683524, arg) with obj = [0x006A8C5C]) ----
static const uintptr_t kEditPrint = 0x00415BA0;
static uint32_t g_epObj = 0, g_epFmt = 0, g_epArg = 0, g_epCalls = 0;
static uint32_t __cdecl EditPrintSlot11(uint32_t obj, uint32_t fmt, uint32_t arg) {
    g_epObj = obj; g_epFmt = fmt; g_epArg = arg; ++g_epCalls;
    return arg ^ 0x5A5A1234u;
}
// Calls the game address like the game's callers do (push, call, add esp,4) and reports the stack pointer drift and the argument slot after the call.
static uint32_t CallEditPrint(uint32_t arg, int32_t* espDrift, uint32_t* slotAfter) {
    uint32_t r = 0, slot = 0;
    int32_t drift = 0;
    __asm {
        mov  esi, esp
        push arg
        mov  eax, kEditPrint
        call eax
        mov  r, eax
        mov  ecx, [esp]
        mov  slot, ecx
        add  esp, 4
        mov  ecx, esp
        sub  ecx, esi
        mov  drift, ecx
    }
    *espDrift = drift; *slotAfter = slot;
    return r;
}

static std::atomic<bool> g_stop{false};
static std::atomic<long long> g_calls{0}, g_wrong{0};
static DWORD WINAPI Hammer(LPVOID) {                          // calls a function that is being hooked and unhooked underneath it
    while (!g_stop.load()) {
        for (int i = 0; i < 1000; ++i) {
            if (CallGeom(0x20) != true || CallGeom(0x00) != false || CallGeom(0xFFFFFFDF) != false) g_wrong.fetch_add(1);
        }
        g_calls.fetch_add(3000);
    }
    return 0;
}

static std::string LogText() { return Slurp("h2re.log"); }

static void TriggerFault() {                                   // an access violation that is handled right here (no C++ objects: __try is allowed)
    __try { *reinterpret_cast<volatile int*>(0x10) = 1; } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
static bool LogHas(const char* needle) { return LogText().find(needle) != std::string::npos; }

// Calls a __thiscall function with no stack arguments with a chosen EAX at entry; returns EAX at its RET.
static uint32_t __declspec(noinline) CallWithEax(uintptr_t fn, void* thisPtr, uint32_t eaxIn) {
    uint32_t r = 0;
    __asm {
        mov ecx, thisPtr
        mov eax, eaxIn
        call fn
        mov r, eax
    }
    return r;
}

static void PhaseDecomp(const std::string& dllPath) {
    WriteIni("[decomp]\nEnabled=0\nAll=1\n[fpu]\nProbeMs=100\nMainEipSeconds=600\n");
    HMODULE hook = LoadLibraryA(dllPath.c_str());
    CHECK(hook != nullptr, "LoadLibrary(h2hook.dll) failed (%lu)", GetLastError());
    if (!hook) return;
    Status st;
    CHECK(WaitUntil([&] { return ReadStatus(&st) && st.reload >= 1; }, 15000), "no h2re_decomp.txt after 15 s");
    printf("  table: %zu verified functions, %zu hooked at start\n", st.rows.size(), st.on);
    size_t tableCount = 0;                                      // what the DLL itself says: "decomp: N lab-verified functions available"
    {
        const std::string log = LogText();
        for (size_t pos = log.find("decomp: "); pos != std::string::npos && !tableCount; pos = log.find("decomp: ", pos + 1))
            sscanf(log.c_str() + pos + 8, "%zu lab-verified", &tableCount);
    }
    CHECK(st.rows.size() == tableCount, "status file has %zu rows, the DLL reports %zu verified functions", st.rows.size(), tableCount);
    CHECK(st.on == 0 && CountPatched(st) == 0, "Enabled=0 must leave every function untouched (patched: %zu)", CountPatched(st));
    CHECK(LogHas("hooked  0043EE00 AllocEntity"), "the built-in AllocEntity hook did not install against the pristine bytes");

    // --- one function by name ---
    st = Apply("[decomp]\nEnabled=1\nZGEOM_vf003=1\n");
    const Row* g = Find(st, "ZGEOM_vf003");
    CHECK(g && g->state == "ON", "ZGEOM_vf003 not ON");
    CHECK(st.on == 1 && CountPatched(st) == 1, "exactly one function must be hooked (on=%zu patched=%zu)", st.on, CountPatched(st));
    CheckConsistent(st, "single");
    {
        const uint8_t* c = reinterpret_cast<const uint8_t*>(kGeomFlag);
        CHECK(c[0] == 0xE9, "a hooked function starts with JMP rel32 (got %02X)", c[0]);
        // game function -> JMP -> counting stub (push eax; mov eax,1; lock xadd [seq],eax; mov [last],eax; pop eax; lock inc [counter]; jmp impl)
        //   -> the reimplementation inside h2hook.dll
        const uintptr_t stub = kGeomFlag + 5 + *reinterpret_cast<const int32_t*>(c + 1);
        const uint8_t* sb = reinterpret_cast<const uint8_t*>(stub);
        // stub tail after the counting part (offset 27): `jmp impl` (E9) or, for a leaf whose original preserves ECX/EDX, the wrapper
        //   push edx ; push ecx ; [mov edx,eax] ; N/4 x push dword [esp+N+8] ; call impl (E8) ; ...
        CHECK(sb[0] == 0x50 && sb[1] == 0xB8 && sb[6] == 0xF0 && sb[19] == 0x58 && sb[20] == 0xF0 && sb[21] == 0xFF && sb[22] == 0x05 && (sb[27] == 0xE9 || sb[27] == 0x52),
              "the JMP must land on the counting stub (bytes %02X %02X ... %02X ... %02X %02X %02X ... %02X)", sb[0], sb[1], sb[6], sb[19], sb[20], sb[21], sb[27]);
        const uint8_t* tail = sb + 27;
        if (*tail == 0x52) {
            CHECK(tail[1] == 0x51, "wrapper stub: push edx ; push ecx");
            tail += 2;
            if (tail[0] == 0x8B && tail[1] == 0xD0) tail += 2;
            while (tail[0] == 0xFF && tail[1] == 0x74 && tail[2] == 0x24) tail += 4;
            CHECK(*tail == 0xE8, "wrapper stub: call impl (got %02X)", *tail);
        }
        const uintptr_t target = reinterpret_cast<uintptr_t>(tail) + 5 + *reinterpret_cast<const int32_t*>(tail + 1);
        HMODULE where = nullptr;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(target), &where);
        CHECK(where == hook, "the counting stub must jump into h2hook.dll (landed at %08X)", (unsigned)target);
        CHECK(CallGeom(0x20) == true && CallGeom(0x00) == false && CallGeom(0xFFFFFFDF) == false && CallGeom(0x1F) == false,
              "hooked ZGEOM_vf003 returns wrong results");
        // the counting stub in front of the reimplementation: 1000 more calls must show up in h2re_decomp.txt (refreshed every 2 s)
        for (int i = 0; i < 1000; ++i) CallGeom(0x20);
        uint32_t hits = 0;
        CHECK(WaitUntil([&] { Status s2; if (!ReadStatus(&s2)) return false; const Row* r = Find(s2, "ZGEOM_vf003"); hits = r ? r->hits : 0; return hits >= 1004; }, 8000),
              "call counter of ZGEOM_vf003 is %u, expected at least 1004", hits);
        // diagnostics: the exception logger names the faulting code; the main-thread sampler sees this thread spinning in a hooked function
        TriggerFault();
        CHECK(LogHas("diag: EXCEPTION C0000005 access violation (write of 00000010)") && LogHas("hooktest.dll+0x"),
              "the exception logger did not log the handled access violation with its code address");
        CHECK(LogHas("hooked functions that ran most recently") && LogHas("1. ZGEOM_vf003 "),
              "the exception logger did not list ZGEOM_vf003 as the most recently run hooked function");
        const DWORD spinEnd = GetTickCount() + 2500;
        while (GetTickCount() < spinEnd) for (int i = 0; i < 2000; ++i) CallGeom(0x20);
        CHECK(WaitUntil([&] { return LogHas("eip: main thread EIP=") && LogHas("(stack unchanged"); }, 4000),
              "the sampler did not report the spinning main thread");
        CHECK(LogHas("eip:   [esp+") && LogHas("ZGEOM_vf003"), "the sampler did not name ZGEOM_vf003 / list the call chain");
    }
    // --- off again, on again (the same hook is reused), master switch ---
    st = Apply("[decomp]\nEnabled=1\nZGEOM_vf003=0\n");
    CHECK(st.on == 0 && CountPatched(st) == 0, "ZGEOM_vf003=0 must restore the original bytes");
    CHECK(CallGeom(0x20) == true && CallGeom(0x00) == false, "original ZGEOM_vf003 returns wrong results after switching off");
    st = Apply("[decomp]\nEnabled=1\n0043B920=1\n");
    CHECK(st.on == 1 && Patched(kGeomFlag), "address key 0043B920=1 must hook ZGEOM_vf003");
    // --- a __cdecl reimplementation: the stub copies the argument, calls it, drops the copy and returns with a plain RET (the caller pops) ---
    {
        static uint32_t vt[16] = {};
        static uint32_t obj[4] = {};
        vt[11] = reinterpret_cast<uint32_t>(&EditPrintSlot11);
        obj[0] = reinterpret_cast<uint32_t>(vt);
        uint32_t* const global = reinterpret_cast<uint32_t*>(0x006A8C5C);
        DWORD oldProt = 0;
        VirtualProtect(global, 4, PAGE_READWRITE, &oldProt);
        const uint32_t saved = *global;
        *global = reinterpret_cast<uint32_t>(obj);
        st = Apply("[decomp]\nEnabled=1\n");
        int32_t d0 = 0, d1 = 0; uint32_t s0 = 0, s1 = 0;
        const uint32_t r0 = CallEditPrint(0xC0FFEE01u, &d0, &s0);               // the original
        const uint32_t a0 = g_epArg, f0 = g_epFmt, o0 = g_epObj;
        CHECK(g_epCalls == 1 && r0 == (0xC0FFEE01u ^ 0x5A5A1234u) && a0 == 0xC0FFEE01u && f0 == 0x00683524u && o0 == reinterpret_cast<uint32_t>(obj),
              "the original EditPrint does not behave as read: r %08X arg %08X fmt %08X obj %08X calls %u", r0, a0, f0, o0, g_epCalls);
        st = Apply("[decomp]\nEnabled=1\nEditPrint=1\n");
        const Row* ep = Find(st, "EditPrint");
        CHECK(ep && ep->state == "ON" && Patched(kEditPrint), "EditPrint (__cdecl) not ON");
        if (ep && ep->state == "ON") {
            const uint8_t* c = reinterpret_cast<const uint8_t*>(kEditPrint);
            const uint8_t* tail = reinterpret_cast<const uint8_t*>(kEditPrint + 5 + *reinterpret_cast<const int32_t*>(c + 1)) + 27;
            // push edx ; push ecx ; push dword [esp+12] ; call impl ; lea esp,[esp+4] (the copy) ; lea esp,[esp+4] x2 (ECX/EDX not restored: the original has a call) ; ret
            const bool shape = tail[0] == 0x52 && tail[1] == 0x51 && tail[2] == 0xFF && tail[3] == 0x74 && tail[4] == 0x24 && tail[5] == 0x0C && tail[6] == 0xE8
                            && tail[11] == 0x8D && tail[12] == 0x64 && tail[13] == 0x24 && tail[14] == 0x04 && tail[23] == 0xC3;
            CHECK(shape, "cdecl wrapper stub has an unexpected shape (%02X %02X %02X .. %02X .. %02X .. %02X)", tail[0], tail[1], tail[2], tail[6], tail[11], tail[23]);
            g_epCalls = 0;
            const uint32_t r1 = CallEditPrint(0xC0FFEE01u, &d1, &s1);           // ours, through the stub
            CHECK(g_epCalls == 1 && r1 == r0 && g_epArg == a0 && g_epFmt == f0 && g_epObj == o0,
                  "hooked EditPrint differs: r %08X/%08X arg %08X/%08X fmt %08X/%08X obj %08X/%08X calls %u", r1, r0, g_epArg, a0, g_epFmt, f0, g_epObj, o0, g_epCalls);
            CHECK(d0 == 0 && d1 == 0, "stack pointer drift after a cdecl call: original %d, hooked %d", d0, d1);
            CHECK(s0 == 0xC0FFEE01u && s1 == 0xC0FFEE01u, "the caller's argument slot changed: original %08X, hooked %08X", s0, s1);
            uint32_t badAt = 0xFFFFFFFFu;
            for (uint32_t k = 0; k < 2000 && badAt == 0xFFFFFFFFu; ++k) { int32_t d = 0; uint32_t s = 0; if (CallEditPrint(k, &d, &s) != (k ^ 0x5A5A1234u) || d != 0 || s != k) badAt = k; }
            CHECK(badAt == 0xFFFFFFFFu, "hooked EditPrint wrong at call %u", badAt);
        }
        st = Apply("[decomp]\nEnabled=1\nEditPrint=0\n");
        CHECK(st.on == 0 && CountPatched(st) == 0, "EditPrint=0 must restore the original bytes");
        *global = saved;
        VirtualProtect(global, 4, oldProt, &oldProt);
    }
    st = Apply("[decomp]\nEnabled=0\nZGEOM_vf003=1\nAll=1\n");
    CHECK(st.on == 0 && CountPatched(st) == 0, "Enabled=0 must override every other key");

    // --- groups ---
    st = Apply("[decomp]\nEnabled=1\n@x87=1\n");
    size_t x87Rows = 0, x87On = 0, x87Failed = 0, badOn = 0;
    for (const Row& r : st.rows) { x87Rows += r.x87; if (r.x87 && r.state == "FAIL") ++x87Failed; if (r.state == "ON") { ++x87On; badOn += !r.x87; } }
    printf("  @x87: %zu x87 functions, %zu hooked, %zu could not be hooked\n", x87Rows, x87On, x87Failed);
    CHECK(badOn == 0, "@x87=1 hooked %zu non-x87 functions", badOn);
    CHECK(x87On > 0 && x87On == x87Rows - x87Failed, "x87 group: %zu rows, %zu on, %zu failed", x87Rows, x87On, x87Failed);
    CheckConsistent(st, "@x87");

    st = Apply("[decomp]\nEnabled=1\n@ZGEOM=1\n");
    size_t wrongClass = 0, geomRows = 0;
    for (const Row& r : st.rows) { geomRows += NameHasClass(r.name, "ZGEOM"); if (r.state == "ON" && !NameHasClass(r.name, "ZGEOM")) ++wrongClass; }
    CHECK(wrongClass == 0 && st.on > 0 && st.on <= geomRows, "@ZGEOM=1 hooked %zu (of %zu ZGEOM rows), %zu outside the class", st.on, geomRows, wrongClass);

    st = Apply("[decomp]\nEnabled=1\n@items=1\n");
    size_t wrongArea = 0, itemRows = 0;
    for (const Row& r : st.rows) { itemRows += r.area == "items"; if (r.state == "ON" && r.area != "items") ++wrongArea; }
    CHECK(wrongArea == 0 && st.on > 0 && st.on <= itemRows, "@items=1 hooked %zu (of %zu), %zu outside the area", st.on, itemRows, wrongArea);

    // --- intersections: "@a+b" selects the functions in both groups ---
    st = Apply("[decomp]\nEnabled=1\n@x87+tier1=1\n");
    size_t interRows = 0, interWrong = 0;
    for (const Row& r : st.rows) { const bool in = r.x87 && r.tier == 1; interRows += in; if (r.state == "ON" && !in) ++interWrong; }
    CHECK(interWrong == 0 && st.on == interRows && st.on > 0, "@x87+tier1: %zu hooked, %zu expected, %zu outside", st.on, interRows, interWrong);
    st = Apply("[decomp]\nEnabled=1\n@played+tier2=1\n");
    size_t playedRows = 0, playedWrong = 0;
    for (const Row& r : st.rows) { const bool in = r.played && r.tier == 2; playedRows += in; if (r.state == "ON" && !in) ++playedWrong; }
    printf("  @played+tier2: %zu hooked of %zu expected\n", st.on, playedRows);
    CHECK(playedWrong == 0 && st.on == playedRows, "@played+tier2: %zu hooked, %zu expected, %zu outside", st.on, playedRows, playedWrong);

    // --- @ready = played and not return-audit risk ---
    st = Apply("[decomp]\nEnabled=1\n@ready=1\n");
    size_t readyRows = 0, readyWrong = 0, riskRows = 0;
    for (const Row& r : st.rows) { const bool in = r.played && !r.retrisk; readyRows += in; riskRows += r.retrisk; if (r.state == "ON" && !in) ++readyWrong; }
    printf("  @ready: %zu hooked (expected %zu); %zu rows are return-audit risks\n", st.on, readyRows, riskRows);
    CHECK(readyWrong == 0 && st.on == readyRows, "@ready: %zu hooked, %zu expected, %zu outside", st.on, readyRows, readyWrong);
    st = Apply("[decomp]\nEnabled=1\n@retrisk=1\n");
    size_t rr = 0, rrWrong = 0;
    for (const Row& r : st.rows) { rr += r.retrisk; if (r.state == "ON" && !r.retrisk) ++rrWrong; }
    CHECK(rrWrong == 0 && st.on == rr, "@retrisk: %zu hooked, %zu expected", st.on, rr);

    // --- entry EAX: a function whose reimplementation takes the CALLER's EAX as `entryEax` (table flag 8) gets it through the stub (mov edx,eax) ---
    {
        size_t withFlag = 0;
        for (const Row& r : st.rows) withFlag += r.entryEax;
        printf("  %zu functions return the caller's EAX on some path (entryEax stub)\n", withFlag);
        CHECK(withFlag > 0, "no table row carries the entryeax flag");
        // ZCONTROL_vf175 (0x004BF5B0, plain RET): `if (this->0x70 == 0x20) return this.vf180(..); else return <caller's EAX untouched>`
        static const uintptr_t kFn = 0x004BF5B0;
        alignas(16) uint8_t obj[0x100] = {};                              // [0x70] = 0: the "EAX untouched" path
        auto callWithEax = [&](uint32_t k) { return CallWithEax(kFn, obj, k); };
        CHECK(callWithEax(0x12345678u) == 0x12345678u && callWithEax(0xCAFEBABEu) == 0xCAFEBABEu, "original ZCONTROL_vf175 does not hand back the caller's EAX");
        st = Apply("[decomp]\nEnabled=1\nZCONTROL_vf175=1\n");
        bool on = false;
        for (const Row& r : st.rows) if (r.name == "ZCONTROL_vf175") on = (r.state == "ON") && r.entryEax;
        CHECK(on, "ZCONTROL_vf175 not ON with the entryeax flag");
        CHECK(callWithEax(0x12345678u) == 0x12345678u && callWithEax(0xCAFEBABEu) == 0xCAFEBABEu && callWithEax(0u) == 0u,
              "hooked ZCONTROL_vf175 does not return the caller's EAX (the stub's mov edx,eax is missing or broken)");
        st = Apply("[decomp]\nEnabled=1\n");
        CHECK(callWithEax(0x0BADF00Du) == 0x0BADF00Du, "ZCONTROL_vf175 wrong after switching off");
    }

    // --- vetoes: a group at 0 beats a group at 1; a function key beats groups ---
    std::string uiName;
    for (const Row& r : st.rows) if (r.area == "ui") { uiName = r.name; break; }
    st = Apply("[decomp]\nEnabled=1\nAll=1\n@ui=0\n" + uiName + "=1\nZGEOM_vf003=0\n");
    size_t uiOn = 0, uiOther = 0;
    for (const Row& r : st.rows) if (r.area == "ui") { if (r.state == "ON") { ++uiOn; uiOther += r.name != uiName; } }
    CHECK(uiOn == 1 && uiOther == 0, "@ui=0 with %s=1: expected only that one ui function ON, got %zu (%zu others)", uiName.c_str(), uiOn, uiOther);
    CHECK(Find(st, "ZGEOM_vf003")->state != "ON", "ZGEOM_vf003=0 must beat All=1");

    // --- everything ---
    st = Apply("[decomp]\nEnabled=1\nAll=1\n");
    size_t failed = 0;
    for (const Row& r : st.rows) if (r.state == "FAIL") { ++failed; printf("    FAIL %08X %s %s\n", r.addr, r.name.c_str(), r.rest.c_str()); }
    printf("  All=1: %zu of %zu hooked, %zu could not be hooked\n", st.on, st.rows.size(), failed);
    CHECK(failed == 0, "%zu functions could not be hooked", failed);
    CHECK(st.on + failed == st.rows.size(), "every row must be ON or FAIL under All=1");
    CheckConsistent(st, "All=1");
    CHECK(CallGeom(0x20) == true && CallGeom(0x00) == false, "ZGEOM_vf003 wrong while everything is hooked");
    st = Apply("[decomp]\nEnabled=0\n");
    CHECK(st.on == 0 && CountPatched(st) == 0, "Enabled=0 must restore all %zu original functions (still patched: %zu)", st.rows.size(), CountPatched(st));
    CheckConsistent(st, "all off");

    // --- bad input is reported, never fatal ---
    st = Apply("[decomp]\nEnabled=1\nZGEO_vf003=1\nAll=banana\n@nogroup=1\n");
    CHECK(st.on == 0, "typos must not hook anything");
    CHECK(LogHas("unknown key 'zgeo_vf003'") && LogHas("bad value for all") && LogHas("unknown key '@nogroup'"), "typos were not reported in h2re.log");

    // --- the older [hooks] veto still works ---
    st = Apply("[decomp]\nEnabled=1\nZGEOM_vf003=1\n[hooks]\n0043B920=0\n");
    CHECK(st.on == 0 && !Patched(kGeomFlag), "[hooks] 0043B920=0 must keep ZGEOM_vf003 off");

    // --- hooking and unhooking under load: a thread calls ZGEOM_vf003 in a loop while the switch flips 12 times ---
    WriteIni("[decomp]\nEnabled=1\nZGEOM_vf003=1\n");
    HANDLE hammer = CreateThread(nullptr, 0, Hammer, nullptr, 0, nullptr);
    for (int i = 0; i < 12; ++i) {
        st = Apply(i % 2 ? "[decomp]\nEnabled=1\nAll=1\n" : "[decomp]\nEnabled=0\n");
    }
    g_stop = true;
    WaitForSingleObject(hammer, 5000);
    CloseHandle(hammer);
    printf("  stress: %lld calls while flipping, %lld wrong results\n", g_calls.load(), g_wrong.load());
    CHECK(g_wrong.load() == 0 && g_calls.load() > 0, "wrong results while hooks flipped under load");

    // --- FPU probe: the control word of THIS thread is logged and changes are noticed ---
    char tid[16];
    sprintf(tid, "thread %04lX", GetCurrentThreadId());
    const std::string base = std::string("fpu: ") + tid;
    CHECK(WaitUntil([&] { return LogText().find(base + " (main) control word 0x027F") != std::string::npos; }, 4000),
          "probe did not log this thread's default control word 0x027F");
    _control87(_PC_24, _MCW_PC);
    CHECK(WaitUntil([&] { return LogText().find("precision 24-bit") != std::string::npos; }, 4000), "probe did not notice the switch to 24-bit precision");
    _control87(_PC_64, _MCW_PC);
    CHECK(WaitUntil([&] { return LogText().find("precision 64-bit") != std::string::npos; }, 4000), "probe did not notice the switch to 64-bit precision");
    _control87(_PC_53, _MCW_PC);
    CHECK(LogHas("CHANGED"), "probe did not log a CHANGED line");
}

static void PhaseTrace(const std::string& dllPath) {
    // h2trace.txt (all verified functions) was written by tools/hook_selftest.py; decomp tries to hook everything, so every traced function
    // must be refused with "owned by the tracer" while the few MinHook rejects remain hookable by decomp.
    WriteIni("[decomp]\nEnabled=1\nAll=1\n[trace]\nper_segment_budget=5\n[fpu]\nProbe=0\n");
    HMODULE hook = LoadLibraryA(dllPath.c_str());
    CHECK(hook != nullptr, "LoadLibrary(h2hook.dll) failed (%lu)", GetLastError());
    if (!hook) return;
    Status st;
    CHECK(WaitUntil([&] { return ReadStatus(&st) && st.reload >= 1; }, 15000), "no h2re_decomp.txt after 15 s");
    WaitUntil([&] { return LogHas("trace: ") && LogHas(" traced, "); }, 5000);
    const std::string log = LogText();
    for (size_t p = log.find("trace: "); p != std::string::npos; p = log.find("trace: ", p + 1)) {
        const size_t e = log.find('\n', p);
        const std::string line = log.substr(p, e - p);
        if (line.find(" traced, ") != std::string::npos) printf("  %s\n", line.c_str());
    }
    size_t rejects = 0;
    for (size_t p = log.find("trace: reject"); p != std::string::npos; p = log.find("trace: reject", p + 1)) {
        ++rejects;
        if (rejects <= 10) printf("  %s\n", log.substr(p, log.find('\n', p) - p).c_str());
    }
    size_t owned = 0, on = 0, other = 0;
    for (const Row& r : st.rows) {
        if (r.state == "FAIL" && r.rest.find("owned by the tracer") != std::string::npos) ++owned;
        else if (r.state == "ON") ++on;
        else ++other;
    }
    printf("  decomp with the tracer active: %zu refused (tracer owns them), %zu hooked, %zu other; tracer rejects: %zu\n", owned, on, other, rejects);
    // Not every row is traced: the generator never lists a function that branches into its own first 5 bytes (the tracer's patch would be jumped into:
    // FUN_00440270 / FUN_00429fd0, sessions zi-b / zi-c). Those rows, and MinHook's rejects, stay free for decomp, which hooks them (All=1).
    size_t listed = 0;
    {
        const std::string tl = Slurp("h2trace.txt");
        for (size_t p = 0; p < tl.size();) {
            if (isxdigit(static_cast<unsigned char>(tl[p]))) ++listed;
            const size_t e = tl.find('\n', p);
            p = e == std::string::npos ? tl.size() : e + 1;
        }
    }
    const size_t unlisted = st.rows.size() - listed;
    printf("  tracer list: %zu of %zu rows (%zu never traced)\n", listed, st.rows.size(), unlisted);
    CHECK(listed > 0 && listed <= st.rows.size() && unlisted <= 16, "tracer list has %zu lines for %zu rows", listed, st.rows.size());
    CHECK(owned + rejects == listed, "every listed function must be traced or rejected (owned %zu rejects %zu listed %zu)", owned, rejects, listed);
    CHECK(on == unlisted + rejects && other == 0, "rows the tracer does not own must be hooked by decomp (on %zu unlisted %zu rejects %zu other %zu)", on, unlisted, rejects, other);
    CHECK(owned > 0, "the tracer hooked nothing");

    // calls through the tracer, under two precision settings
    CHECK(CallGeom(0x20) == true && CallGeom(0) == false, "ZGEOM_vf003 wrong through the tracer");
    for (int i = 0; i < 99; ++i) CallGeom(0x20);                     // 101 calls at 53-bit precision
    _control87(_PC_24, _MCW_PC);
    for (int i = 0; i < 50; ++i) CallGeom(0x20);                     // 50 at 24-bit
    _control87(_PC_53, _MCW_PC);
    bool seen = false;
    std::string line;
    WaitUntil([&] {
        const std::string s = Slurp("h2trace_summary.txt");
        const size_t p = s.find("0043B920 ZGEOM_vf003");
        if (p == std::string::npos) return false;
        line = s.substr(p, s.find('\n', p) - p);
        seen = line.find(" 151 ") != std::string::npos;
        return seen;
    }, 8000);
    printf("  summary line: %s\n", line.c_str());
    CHECK(seen, "tracer count for ZGEOM_vf003 should be 151");
    CHECK(line.find("pc=24 53") != std::string::npos, "tracer should have seen both 24-bit and 53-bit precision");
}

// A reimplementation whose buffer is too small for what the game's own code writes ends in a /GS stack-cookie fast-fail. The DLL must name the
// function in h2re.log first. ZWaypointCover_vf129 keeps a 12-byte local and passes its address to obj.vf34; this mock writes 64 bytes into it.
// The process dies with 0xC0000409 on purpose; tools/hook_selftest.py checks the exit code and the log.
static void __fastcall OverrunSlot34(void*, void*, uint32_t* v) { for (int k = 0; k < 16; ++k) v[k] = 0xDEADBEEFu; }
static uint32_t __fastcall Slot128True(void*, void*, void*, uint32_t, uint32_t) { return 1; }

static void PhaseGsFail(const std::string& dllPath) {
    WriteIni("[decomp]\nEnabled=1\nZWaypointCover_vf129=1\n[fpu]\nProbe=0\n");
    HMODULE hook = LoadLibraryA(dllPath.c_str());
    CHECK(hook != nullptr, "LoadLibrary(h2hook.dll) failed (%lu)", GetLastError());
    if (!hook) return;
    Status st;
    CHECK(WaitUntil([&] {
        if (!ReadStatus(&st)) return false;
        for (const Row& r : st.rows) if (r.name == "ZWaypointCover_vf129") return r.state == "ON";
        return false;
    }, 15000), "ZWaypointCover_vf129 never reached ON");
    void* objVt[64] = {};
    objVt[34] = (void*)&OverrunSlot34;
    void* selfVt[256] = {};
    selfVt[128] = (void*)&Slot128True;
    struct Obj { void** vt; uint8_t pad[0x40]; } obj = {objVt, {}}, self = {selfVt, {}};
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    printf("  calling the hooked ZWaypointCover_vf129 with a callee that overruns its buffer (expecting the process to die with 0xC0000409)\n");
    fflush(stdout);
    const uint32_t r = ((Fn)0x0050EE30)(&self, &obj, 1, 2);
    printf("  NOT REACHED: the call returned %u\n", r);
    g_fail++;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------
// state: the [bot] StateExport feed (src/bot/StateExport.cpp) against a FAKE engine built on the heap and pointed at from g_pSysInterface (0x6A8C64):
// an engine database with flags + scene name, an entity manager with a node table, a hero with a parent node, hands, a weapon + template + ammo,
// two NPCs (one with a body, one dead and without), garbage / unmapped table entries. Nothing of the game runs.
// ---------------------------------------------------------------------------------------------------------------------------------------------
static uint8_t* FakeAlloc(size_t n) {         // big objects get their own pages (the test makes one unreadable); VirtualAlloc memory is zeroed
    if (n >= 0x1000) return static_cast<uint8_t*>(VirtualAlloc(nullptr, (n + 0xFFF) & ~size_t(0xFFF), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    return static_cast<uint8_t*>(calloc(1, n));
}
template <class T> static void FW(void* base, size_t off, T v) { memcpy(static_cast<uint8_t*>(base) + off, &v, sizeof v); }
static uint32_t FU(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
static void FakeMat(uint8_t* node, const float* r0, const float* r1, const float* r2) {     // rows are stored reversed: r0 = image of Z, r1 = Y, r2 = X
    memcpy(node + 0, r0, 12); memcpy(node + 12, r1, 12); memcpy(node + 24, r2, 12);
}
static void FakePos(uint8_t* node, float x, float y, float z) { FW(node, 0x24, x); FW(node, 0x28, y); FW(node, 0x2C, z); }
static std::string ExeDirOfHost() {
    char p[MAX_PATH]; GetModuleFileNameA(nullptr, p, MAX_PATH);
    std::string s(p); return s.substr(0, s.find_last_of('\\'));
}
static bool JsonBalanced(const std::string& j) {
    int br = 0, sq = 0; bool inStr = false;
    for (size_t i = 0; i < j.size(); ++i) {
        const char c = j[i];
        if (inStr) { if (c == '\\') ++i; else if (c == '"') inStr = false; continue; }
        if (c == '"') inStr = true; else if (c == '{') ++br; else if (c == '}') --br; else if (c == '[') ++sq; else if (c == ']') --sq;
        if (br < 0 || sq < 0) return false;
    }
    return br == 0 && sq == 0 && !inStr && j.find("nan") == std::string::npos && j.find("inf") == std::string::npos;
}

static void PhaseState(const std::string& dllPath) {
    const std::string stateFile = ExeDirOfHost() + "\\h2re_state.json";
    DeleteFileA(stateFile.c_str());
    // ---- the fake engine
    uint8_t* sysIf = FakeAlloc(0x200);
    uint8_t* edb   = FakeAlloc(0x6000);
    uint8_t* mgr   = FakeAlloc(0x100);
    uint8_t* pool  = FakeAlloc(0x40);
    uint32_t* table = reinterpret_cast<uint32_t*>(FakeAlloc(256 * 4));
    FW(sysIf, 0x98, FU(edb));
    FW(edb, 4, FU(mgr));
    FW(mgr, 8, FU(pool)); FW(mgr, 0xC, FU(table));
    FW(pool, 0x10, uint32_t(0xFF));
    // static node array (the scene file's nodes): 64 records of 0x70 bytes, all "free" (+0x3C bit 0x4000000) until a geom claims one
    uint8_t* sblock = FakeAlloc(64 * 0x70 + 0x1000);
    uint8_t* holder = FakeAlloc(0x20);
    FW(holder, 4, FU(sblock)); FW(mgr, 0x14, FU(holder)); FW(mgr, 0x61, uint32_t(64));
    for (int i = 0; i < 64; ++i) FW(sblock + i * 0x70, 0x3C, uint32_t(0x4000000));
    static const char sceneName[] = "C1-1\\TestMission";
    FW(edb, 0xBB7, FU(sceneName));
    FW(edb, 0x5D0F, int32_t(1));
    FW(reinterpret_cast<void*>(uintptr_t(0x006A8C64)), 0, FU(sysIf));
    static const float ID0[3] = {0, 0, 1}, ID1[3] = {0, 1, 0}, ID2[3] = {1, 0, 0};          // identity in this engine's reversed-row layout
    auto makeGeom = [&](size_t size, uint32_t vt, const char* name, int idx) {
        uint8_t* g = FakeAlloc(size);
        uint8_t* n = FakeAlloc(0x80);
        FW(g, 0, vt); FW(g, 4, FU(name)); FW(g, 8, FU(n));
        FW(n, 0x54, FU(g));
        FakeMat(n, ID0, ID1, ID2);
        table[idx] = FU(n);
        return std::make_pair(g, n);
    };
    auto makeStatic = [&](size_t size, uint32_t vt, const char* name, int slot, bool claim = true) {
        uint8_t* g = FakeAlloc(size);
        uint8_t* n = sblock + slot * 0x70;
        FW(g, 0, vt); FW(g, 4, FU(name)); FW(g, 8, FU(n));
        FW(n, 0x54, FU(g));
        FakeMat(n, ID0, ID1, ID2);
        if (claim) FW(n, 0x3C, uint32_t(0));
        return std::make_pair(g, n);
    };
    // hero: yaw 90 (forward = local -Z -> world +X), local position (1000,0,2000) under a parent node translated by (100,0,0) -> world (1100,0,2000)
    auto hero = makeStatic(0x1263, 0x00658B60, "Hitman", 3);
    { static const float r0[3] = {-1, 0, 0}, r1[3] = {0, 1, 0}, r2[3] = {0, 0, 1}; FakeMat(hero.second, r0, r1, r2); }
    FakePos(hero.second, 1000, 0, 2000);
    uint8_t* parentNode = FakeAlloc(0x80);
    FakeMat(parentNode, ID0, ID1, ID2); FakePos(parentNode, 100, 0, 0);
    FW(hero.second, 0x50, FU(parentNode));
    FW(hero.first, 0xD72, 50.0f); FW(hero.first, 0xD76, 120.0f);
    // weapon, template, ammo; refs carry generation bits above the 0xFF index mask
    auto tmpl = makeGeom(0x12B, 0x00656AE0, "Silverballers", 21);
    auto ammo = makeGeom(0x90, 0x00649A08, "SB_clip", 22);
    FW(ammo.first, 0x82, int32_t(7));
    auto weap = makeStatic(0x110, 0x00656E68, "SB_inst", 7);
    FW(weap.first, 0x60, uint32_t(0x00450000 | 21));
    FW(weap.first, 0x92, uint32_t(0x00670000 | 22));
    FW(weap.first, 0x96, uint32_t(1));
    (void)tmpl;
    FW(hero.first, 0x374 + 0x51, uint32_t(0x40000000 | (7 * 0x70))); FW(hero.first, 0x374 + 0x55, uint8_t(1));
    // NPC 1: alive, has a body (pos (1400,0,2000), identity), holds the same weapon in its right hand
    auto npc1 = makeStatic(0x7B5 + 0x20, 0x00657910, "Guard1", 5);
    { uint8_t* body = FakeAlloc(0x80); FW(body, 0, 1400.0f); FW(body, 4, 0.0f); FW(body, 8, 2000.0f); FakeMat(body + 0xC, ID0, ID1, ID2);   // matrix lives at +0xC
      FW(npc1.first, 0x54B, FU(body)); }
    FW(npc1.first, 0x574, uint32_t(1));
    FW(npc1.first, 0x374 + 0x51, uint32_t(0x40000000 | (7 * 0x70))); FW(npc1.first, 0x374 + 0x55, uint8_t(1));
    // NPC 2: dead, no body, node position (1100,0,1500)
    auto npc2 = makeGeom(0x7B5 + 0x20, 0x00657910, "Corpse2", 31);
    FakePos(npc2.second, 1100, 0, 1500);
    FW(npc2.first, 0x574, uint32_t(0));
    // a FREE static slot that still has a valid-looking NPC in it must not be counted; a table entry pointing into the static block must not duplicate the hero
    auto ghost = makeStatic(0x7B5 + 0x20, 0x00657910, "Ghost", 9, false);
    (void)ghost;
    table[40] = FU(hero.second);
    // garbage the scan must survive: a small integer, a pointer into reserved-but-unmapped memory, nodes whose geom pointer is unmapped / tiny
    void* hole = VirtualAlloc(nullptr, 0x10000, MEM_RESERVE, PAGE_NOACCESS);
    CHECK(hole != nullptr, "VirtualAlloc(reserve) failed");
    table[200] = 0x41;
    table[201] = FU(hole);
    { uint8_t* n = FakeAlloc(0x80); FW(n, 0x54, FU(hole)); table[202] = FU(n); }
    { uint8_t* n = FakeAlloc(0x80); FW(n, 0x54, uint32_t(0x00010000)); table[203] = FU(n); }

    WriteIni("[bot]\nStateExport=1\nStateMs=50\nStateNpcs=4\nStateRaw=1\n[fpu]\nProbe=0\n");
    HMODULE hook = LoadLibraryA(dllPath.c_str());
    CHECK(hook != nullptr, "LoadLibrary(h2hook.dll) failed (%lu)", GetLastError());
    if (!hook) return;
    std::string j;
    CHECK(WaitUntil([&] { j = Slurp(stateFile.c_str()); return !j.empty() && j.find("\"mode\":\"level\"") != std::string::npos; }, 15000), "no level-mode h2re_state.json after 15 s");
    printf("  state: %s", j.c_str());
    CHECK(JsonBalanced(j), "the JSON is not balanced / contains nan or inf");
    auto has = [&](const char* needle) { const bool ok = j.find(needle) != std::string::npos; CHECK(ok, "state lacks %s", needle); };
    has("\"level\":\"C1-1\\\\TestMission\"");
    has("\"depth\":1");
    has("\"units\":\"cm\"");
    has("\"hero\":{\"pos\":[1100.0,0.0,2000.0]");
    has("\"yaw\":90.0");
    has("\"hp\":50.0,\"hpmax\":120.0,\"dead\":false");
    has("\"item\":\"Silverballers\"");
    has("\"ammo\":7,\"w96\":1");
    has("\"npcs_total\":2,\"npcs_alive\":1");
    has("\"static\":64,\"geoms\":6,\"actors\":2,\"heroes\":1");
    has("\"name\":\"Guard1\",\"pos\":[1400.0,0.0,2000.0],\"dist\":300,\"dist_h\":300,\"dy\":0,\"bearing\":0,\"yaw\":0,\"alive\":true");
    has("\"name\":\"Corpse2\",\"pos\":[1100.0,0.0,1500.0],\"dist\":500,\"dist_h\":500,\"dy\":0,\"bearing\":-90,\"yaw\":0,\"alive\":false");
    has("\"src\":\"body\"");
    has("\"raw\":{\"from\":\"0xB61\"");
    has("\"raw\":{\"from\":\"0x530\"");
    has("\"src\":\"node\"");
    CHECK(j.find("Guard1") < j.find("Corpse2"), "NPCs must be sorted nearest first");
    CHECK(LogHas("StateExport: first file written"), "no 'first file written' line in h2re.log");

    // ---- mode transitions
    auto modeIs = [&](const char* m) {
        std::string want = std::string("\"mode\":\"") + m + "\"";
        return WaitUntil([&] { j = Slurp(stateFile.c_str()); return j.find(want) != std::string::npos; }, 4000);
    };
    FW(edb, 0xB9C, uint8_t(1));  CHECK(modeIs("paused"), "paused flag -> mode paused");   FW(edb, 0xB9C, uint8_t(0));
    FW(edb, 0xBAA, uint8_t(1));  CHECK(modeIs("loading"), "loading flag -> mode loading"); FW(edb, 0xBAA, uint8_t(0));
    FW(edb, 0xBA9, uint8_t(1));  CHECK(modeIs("loading"), "scene change flag -> mode loading"); FW(edb, 0xBA9, uint8_t(0));
    FW(hero.second, 0x3C, uint32_t(0x4000000));      // the hero's static slot is freed
    CHECK(modeIs("menu"), "no hero -> mode menu");
    CHECK(j.find("\"hero\":null") != std::string::npos, "no hero -> hero:null");
    FW(hero.second, 0x3C, uint32_t(0));              CHECK(modeIs("level"), "hero back -> mode level");
    // a dead hero and a moving hero
    FW(hero.first, 0xD72, -3.0f);
    CHECK(WaitUntil([&] { j = Slurp(stateFile.c_str()); return j.find("\"dead\":true") != std::string::npos; }, 4000), "hp<=0 -> dead:true");
    FW(hero.first, 0xD72, 50.0f);
    FW(hero.second, 0x24, 1000.0f);
    for (int i = 0; i < 20; ++i) { Sleep(50); FW(hero.second, 0x24, 1000.0f + 40.0f * (i + 1)); }      // 800 cm/s along +X while facing +X
    j = Slurp(stateFile.c_str());
    CHECK(j.find("\"vel\":[") != std::string::npos, "no velocity after the hero moved");
    { const size_t k = j.find("\"vel_fwd\":"); int vf = 0, vr = 99999; if (k != std::string::npos) sscanf(j.c_str() + k, "\"vel_fwd\":%d,\"vel_right\":%d", &vf, &vr);
      CHECK(vf > 300 && vr > -20 && vr < 20, "moving along the facing direction: vel_fwd=%d vel_right=%d", vf, vr); }
    CHECK(j.find("\"vel_local\":[0.00,0.00,-1.00]") != std::string::npos, "moving along the facing direction: vel_local should be (0,0,-1) (forward = local -Z); got: %s", j.c_str());

    // ---- the tracked hero vanishes while the scan runs: an unreadable hero geom must not crash anything
    { DWORD old; VirtualProtect(hero.first, 0x1000, PAGE_NOACCESS, &old); }      // the hero's first page (vtable, node link) becomes unreadable
    CHECK(WaitUntil([&] { j = Slurp(stateFile.c_str()); return j.find("\"hero\":null") != std::string::npos; }, 4000), "unreadable hero object -> hero:null");
    CHECK(LogHas("h2hook ready"), "DLL still alive");
    { DWORD old; VirtualProtect(hero.first, 0x1000, PAGE_READWRITE, &old); }

    // ---- switch it off again: the file must stop changing
    WriteIni("[bot]\nStateExport=0\n[fpu]\nProbe=0\n");
    Sleep(1500);
    const std::string a = Slurp(stateFile.c_str());
    Sleep(500);
    const std::string b = Slurp(stateFile.c_str());
    CHECK(a == b && !a.empty(), "StateExport=0 must stop the writes");
    DeleteFileA(stateFile.c_str());
}

// ---------------------------------------------------------------------------------------------------------------------------------------------
// pumpgun: src/weapons/PumpShotgun.cpp. Its 12 hooks install against the pristine bytes; then the hooked addresses are called with fake objects
// (hero, weapon, templates, scene). Engine functions that would need the whole engine are replaced by a jump to a fake, placed behind the bytes the
// hooks check. This tests OUR logic and calling conventions; it says nothing about how the weapon looks, sounds or behaves in the game.
// ---------------------------------------------------------------------------------------------------------------------------------------------
namespace pg {
static const char kOurs[] = "RiflePumpAction", kSpas[] = "RifleFranchiSpas12";
struct RefTab { void** vt; int n; uint32_t refs[8]; };
static void* g_tabVt[32];
static uint32_t __fastcall TabInit(void*, void*, int* run) { run[0] = 0; run[1] = 0; return 0; }
static uint32_t __fastcall TabNext(RefTab* t, void*, int* run) { if (run[1] >= t->n) { run[0] = 0; return 0; } run[0] = 1; return t->refs[run[1]++]; }
static uint32_t __fastcall TabAdd(RefTab* t, void*, uint32_t ref) { t->refs[t->n++] = ref; return 0; }
static int __fastcall TabCount(RefTab* t, void*) { return t->n; }

static void *g_tmplVt[256], *g_itemVt[256], *g_heroVt[512], *g_comVt[64], *g_ikVt[8];
static uint8_t *g_group, *g_donor, *g_made, *g_item, *g_hero, *g_edb, *g_sys, *g_anim;
static RefTab *g_madeAmmo, *g_madeParts;
static int g_dups, g_state6, g_state0, g_sound, g_soundId, g_blend, g_setChamber, g_chamberCalls, g_addItem, g_addAmmo, g_use, g_aim;
static float g_frac = -1, g_minFrac = 9, g_blendTime;
static int g_rounds = 8, g_chambered = 0, g_busy = 0, g_owned = 0;
static void* g_held;
static int g_reserve = 0, g_state5, g_loadSounds, g_setAmmo;

static uint32_t __fastcall Trap(void* self, void*) { printf("  FAIL: unexpected virtual call on %p\n", self); fflush(stdout); TerminateProcess(GetCurrentProcess(), 9); return 0; }
static uint32_t __fastcall IsKind(void*, void*, uint32_t) { return 1; }
static uint32_t __fastcall Zero0(void*, void*) { return 0; }
static uint32_t __fastcall One0(void*, void*) { return 1; }
static uint32_t __fastcall TmplChamberSound(uint8_t* t, void*) { uint32_t v; memcpy(&v, t + 0x90, 4); return v; }
static uint32_t __fastcall TmplLoadSound(uint8_t* t, void*) { uint32_t v; memcpy(&v, t + 0xA8, 4); return v; }
static void* __fastcall DupInit(void*, void*, void* parent, const float* a, const float* b, void* c, const char* name, const char* type, int deep) {
    ++g_dups;
    CHECK(parent == g_group && !a && !b && !c && !strcmp(name, kOurs) && !type && deep == 1, "DuplicateInit arguments");
    g_made = FakeAlloc(0x200);
    FW(g_made, 0, FU(g_tmplVt)); FW(g_made, 4, FU(name));
    g_madeAmmo  = new RefTab{g_tabVt, 1, {0x77}};                          // the class CopyData copies the ammo list, not the parts
    g_madeParts = new RefTab{g_tabVt, 0, {}};
    FW(g_made, 0xBC, FU(g_madeAmmo)); FW(g_made, 0xE3, FU(g_madeParts));
    return g_made;
}
static void* __fastcall FindGeom(void* self, void*, const char* name, void*) {
    if (self != g_group) return nullptr;
    if (!_stricmp(name, kSpas)) return g_donor;
    return g_made && !_stricmp(name, kOurs) ? g_made : nullptr;
}
static uint32_t __fastcall ComGetVal(void*, void*, const char* name, uint32_t* ref) { CHECK(!strcmp(name, "WeaponsGroup"), "GetVal name"); *ref = FU(g_group); return 1; }
static uint32_t __fastcall Same(void*, void*, uint32_t v) { return v; }    // refs are the pointers themselves here
static bool g_lookupInLoad = false;
static uint32_t __fastcall GeomLoad(void*, void*, void*) {
    typedef void*(__thiscall* F)(void*, const char*, void*);
    g_lookupInLoad = reinterpret_cast<F>(0x004410E0)(g_group, kOurs, nullptr) != nullptr;
    return 0x1234;
}
static uint32_t __fastcall Attach(void*, void*, void*) { return 0x4321; }

static void*    __fastcall ItemTemplate(void*, void*) { return g_made; }
static uint32_t __fastcall ItemState(void*, void*, int st, int com) { CHECK(com == 0, "SetState com"); if (st == 5) ++g_state5; if (st == 6) ++g_state6; if (st == 0) ++g_state0; return 0; }
static uint32_t __fastcall ItemSound(void*, void*, uint32_t id) { if (id == 0x10A8) { ++g_loadSounds; return 0; } ++g_sound; g_soundId = id; return 0; }
static uint32_t __fastcall ItemChambered(void*, void*) { return g_chambered; }
static uint32_t __fastcall ItemSetChambered(void*, void*, uint32_t b) { ++g_setChamber; g_chambered = b & 0xFF; return 0; }
static uint32_t __fastcall ItemRounds(void*, void*) { return g_rounds; }
static uint32_t __fastcall ItemSetRounds(void*, void*, int n) { g_rounds = n; return 0; }
static uint32_t __fastcall ItemMag(void*, void*) { return 8; }

static void*    __fastcall HeroHeld(void*, void*) { return g_held; }
static uint32_t __fastcall HeroBusy(void*, void*, int) { return g_busy; }
static uint32_t __fastcall HeroChamber(void*, void*, void* item) { CHECK(item == g_item, "Chamber item"); ++g_chamberCalls; return 0; }
static void*    __fastcall HeroAnim(void*, void*, const char* name) { CHECK(!strcmp(name, "Ub_Reload_Shotgun"), "anim name %s", name); return g_anim; }
static uint32_t __fastcall HeroBlend(void*, void*, void* anim, float frac, float blend, int rel, uint32_t one) {
    CHECK(anim == g_anim && rel == 0 && one == 1, "SetBoneFrameBlend arguments");
    ++g_blend; g_frac = frac; if (frac < g_minFrac) g_minFrac = frac; g_blendTime = blend; return 0;
}
static uint32_t __fastcall HeroGetAmmo(void*, void*, void* item) { CHECK(item == g_item, "GetAmmoFor item"); return g_edb[0xB98] ? 999 : g_reserve; }
static uint32_t __fastcall HeroSetAmmo(void*, void*, void* item, int n) { CHECK(item == g_item, "SetAmmoFor item"); ++g_setAmmo; g_reserve = n; return 0; }
static uint32_t __fastcall HeroAim(void*, void*, int v) { CHECK(v == 0, "aim"); ++g_aim; return 0; }
static uint32_t __fastcall HeroUse(void*, void*, void* item, int how) { CHECK(item == g_item && how == 1, "UseItem arguments"); ++g_use; g_held = item; return 0; }
static uint32_t __fastcall HeroSend(void*, void*, uint32_t msg, uint32_t, uint32_t) { CHECK(msg == 0x99, "message"); return 0; }
static uint32_t __fastcall MakeMsg(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t) { return 0x99; }
static uint32_t __fastcall InInventory(void*, void*, const char* name, int byTemplate) { CHECK(!strcmp(name, kOurs) && (byTemplate & 0xFF) == 1, "IsItemInInventory arguments"); return g_owned ? FU(g_item) : 0; }
static uint32_t __fastcall AddItem(uint8_t* level, void*, uint32_t ref, const char* name) {
    uint32_t a, b; memcpy(&a, level + 0x6E, 4); memcpy(&b, level + 0x94, 4);
    CHECK(ref == 0 && !strcmp(name, kOurs) && a == FU(g_hero) && b == FU(g_hero), "AddItem arguments");
    ++g_addItem; g_owned = 1; g_rounds = 0; return FU(g_item);
}
static uint32_t __fastcall AddAmmo(void*, void*, void* item) { CHECK(item == g_item, "AddAmmoFor item"); ++g_addAmmo; return 0; }
static uint32_t __fastcall ControlWeapon(void*, void*) { return 0xABCD; }

static void Jump(uintptr_t at, std::initializer_list<uint8_t> before, void* to) {
    DWORD old;
    VirtualProtect(reinterpret_cast<void*>(at), 32, PAGE_EXECUTE_READWRITE, &old);
    uint8_t* p = reinterpret_cast<uint8_t*>(at);
    for (uint8_t b : before) *p++ = b;
    *p = 0xE9;
    FW(p, 1, uint32_t(FU(to) - (FU(p) + 5)));
}
} // namespace pg

static void PhasePumpgun(const std::string& dllPath) {
    using namespace pg;
    // ---- code: fakes behind the first 8 bytes (which the hooks check); the pushed registers are undone first
    Jump(0x004410E8, {0x5F, 0x8B, 0xCB, 0x5E, 0x5D, 0x5B}, (void*)&pg::FindGeom);        // pop edi; mov ecx,ebx; pop esi; pop ebp; pop ebx
    Jump(0x00426D38, {0x83, 0xC4, 0x04}, (void*)&pg::GeomLoad);
    Jump(0x0042758D, {0x83, 0xC4, 0x08}, (void*)&pg::Attach);
    Jump(0x0051C7A8, {0x5E, 0x5D, 0x5B, 0x83, 0xC4, 0x10}, (void*)&pg::ControlWeapon);
    Jump(0x00424310, {}, (void*)&pg::Same);
    Jump(0x00424330, {}, (void*)&pg::Same);
    Jump(0x004206E0, {}, (void*)&pg::MakeMsg);
    Jump(0x0051A4A0, {}, (void*)&pg::InInventory);
    Jump(0x00507D20, {}, (void*)&pg::AddItem);
    Jump(0x00507F50, {}, (void*)&pg::AddAmmo);
    // ---- objects
    for (void*& f : g_tmplVt) f = (void*)&Trap;
    for (void*& f : g_itemVt) f = (void*)&Trap;
    for (void*& f : g_heroVt) f = (void*)&Trap;
    g_tabVt[0x48 / 4] = (void*)&TabInit; g_tabVt[0x50 / 4] = (void*)&TabNext; g_tabVt[0x04 / 4] = (void*)&TabAdd; g_tabVt[0x14 / 4] = (void*)&TabCount;
    g_tmplVt[0x1CC / 4] = (void*)&IsKind; g_tmplVt[0x1A8 / 4] = (void*)&DupInit; g_tmplVt[0x364 / 4] = (void*)&TmplChamberSound; g_tmplVt[0x310 / 4] = (void*)&Zero0;
    g_itemVt[0x1CC / 4] = (void*)&IsKind; g_itemVt[0x2AC / 4] = (void*)&ItemState; g_itemVt[0x2C4 / 4] = (void*)&ItemTemplate; g_itemVt[0x32C / 4] = (void*)&ItemTemplate;
    g_itemVt[0x2D8 / 4] = (void*)&ItemSound; g_itemVt[0x300 / 4] = (void*)&Zero0; g_itemVt[0x30C / 4] = (void*)&Zero0; g_itemVt[0x330 / 4] = (void*)&ItemChambered;
    g_itemVt[0x334 / 4] = (void*)&ItemSetChambered; g_itemVt[0x338 / 4] = (void*)&ItemRounds; g_itemVt[0x33C / 4] = (void*)&ItemSetRounds; g_itemVt[0x340 / 4] = (void*)&ItemMag;
    g_heroVt[0x4D4 / 4] = (void*)&HeroHeld; g_heroVt[0x4D8 / 4] = (void*)&Zero0; g_heroVt[0x4DC / 4] = (void*)&Zero0; g_heroVt[0x3BC / 4] = (void*)&HeroBusy;
    g_heroVt[0x4C0 / 4] = (void*)&HeroChamber; g_heroVt[0x338 / 4] = (void*)&HeroAnim; g_heroVt[0x230 / 4] = (void*)&HeroBlend; g_heroVt[0x438 / 4] = (void*)&HeroAim;
    g_heroVt[0x4AC / 4] = (void*)&HeroUse; g_heroVt[0x118 / 4] = (void*)&HeroSend; g_heroVt[0x4FC / 4] = (void*)&One0;      // 0x4FC true: the original ControlHands returns at once
    g_heroVt[0x528 / 4] = (void*)&HeroGetAmmo; g_heroVt[0x52C / 4] = (void*)&HeroSetAmmo; g_heroVt[0x1CC / 4] = (void*)&IsKind; g_tmplVt[0x378 / 4] = (void*)&TmplLoadSound;
    g_comVt[0x88 / 4] = (void*)&ComGetVal;
    g_sys = FakeAlloc(0x2000); g_edb = FakeAlloc(0x6000); g_group = FakeAlloc(0x100); g_donor = FakeAlloc(0x200); g_item = FakeAlloc(0x200); g_hero = FakeAlloc(0x2000);
    g_anim = FakeAlloc(0x80);
    uint8_t* menu = FakeAlloc(0x200);
    FW(g_sys, 0x98, FU(g_edb)); FW(g_sys, 0x170C, FU(menu)); FW(g_edb, 0x1C4B, FU(g_comVt)); FW(g_edb, 0xBAC, uint8_t(1));
    FW(reinterpret_cast<void*>(uintptr_t(0x006A8C64)), 0, FU(g_sys));
    FW(g_donor, 0, FU(g_tmplVt)); FW(g_donor, 4, FU(kSpas));
    for (int off = 0x5C; off < 0xB4; off += 4) FW(g_donor, off, uint32_t(0x1000 + off));
    FW(g_donor, 0xE0, uint8_t(1)); FW(g_donor, 0xE1, uint8_t(1)); FW(g_donor, 0xEB, uint32_t(0x55));
    RefTab donorAmmo{g_tabVt, 1, {0x77}}, donorParts{g_tabVt, 3, {1, 2, 3}};
    FW(g_donor, 0xBC, FU(&donorAmmo)); FW(g_donor, 0xE3, FU(&donorParts));
    FW(g_item, 0, FU(g_itemVt)); FW(g_hero, 0, FU(g_heroVt)); FW(g_hero, 0x1186, int32_t(8));
    FW(g_anim, 0x5C, int32_t(5)); FW(g_anim, 0x64, int32_t(25)); FW(g_anim, 0x6C, int32_t(25));

    const std::string kIniOn = "[pumpgun]\nEnable=1\nGiveKey=0\nPumpDelayMs=150\nPumpMs=550\nAnimFromMs=200\nAnimToMs=700\nSoundAtPercent=35\n";
    WriteIni(kIniOn + "[fpu]\nProbe=0\n");
    HMODULE hook = LoadLibraryA(dllPath.c_str());
    CHECK(hook != nullptr, "LoadLibrary(h2hook.dll) failed (%lu)", GetLastError());
    if (!hook) return;
    CHECK(WaitUntil([&] { return LogHas("h2hook ready"); }, 30000), "the DLL never got ready");
    static const uintptr_t kHooks[] = {0x004410E0, 0x00426D30, 0x00427580, 0x0042A870, 0x00485FA0, 0x00525550, 0x0051C7A0, 0x0051C470, 0x005258C0, 0x00525890, 0x0051E7E0, 0x0054A280};
    for (uintptr_t a : kHooks) CHECK(Patched(a), "%08X is not hooked", unsigned(a));

    // ---- creation on demand
    typedef void*(__thiscall * Find)(void*, const char*, void*);
    typedef uint32_t(__thiscall * T0)(void*);
    typedef uint32_t(__thiscall * T1)(void*, const void*);
    const Find find = (Find)0x004410E0;
    CHECK(find(g_group, "Nothing", nullptr) == nullptr && g_dups == 0, "an unknown name must stay unknown");
    CHECK(find(g_hero, kOurs, nullptr) == nullptr && g_dups == 0, "another group must not create the weapon");
    FW(g_edb, 0xBAC, uint8_t(0));
    CHECK(find(g_group, kOurs, nullptr) == nullptr && g_dups == 0, "nothing is created before the scene runs");
    FW(g_edb, 0xBAC, uint8_t(1));
    CHECK(((T1)0x00426D30)(g_group, nullptr) == 0x1234 && !g_lookupInLoad && g_dups == 0, "nothing is created inside ZGeomBuffer::Load");
    void* made = find(g_group, kOurs, nullptr);
    CHECK(made && made == g_made && g_dups == 1, "the weapon was not created");
    if (!made) return;
    CHECK(find(g_group, kOurs, nullptr) == made && g_dups == 1, "the second lookup must find the first copy");
    auto I = [](void* p, int off) { int32_t v; memcpy(&v, static_cast<uint8_t*>(p) + off, 4); return v; };
    auto F = [](void* p, int off) { float v; memcpy(&v, static_cast<uint8_t*>(p) + off, 4); return v; };
    auto specs = [&](const char* when) {
        CHECK(I(g_made, 0xB4) == 1 && I(g_made, 0xB8) == 6 && I(g_made, 0xC0) == 8 && F(g_made, 0xC4) == 6000.0f && F(g_made, 0xC8) == 2.0f && F(g_made, 0xCC) == 2500.0f
              && F(g_made, 0xD0) == 5000.0f && F(g_made, 0xD4) == 2.0f && F(g_made, 0xD8) == 2.0f && F(g_made, 0xDC) == 0.1f && I(g_made, 0xEF) == 50, "%s: specs", when);
        for (int off : {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x78, 0x84, 0x90, 0xB0}) CHECK(I(g_made, off) == I(g_donor, off), "%s: field +%X not copied", when, off);
        CHECK(g_madeAmmo->n == 1 && g_madeAmmo->refs[0] == 0x77 && g_madeParts->n == 3 && g_madeParts->refs[2] == 3, "%s: ammo %d parts %d", when, g_madeAmmo->n, g_madeParts->n);
        CHECK(!strcmp(reinterpret_cast<const char*>(uintptr_t(uint32_t(I(g_made, 4)))), kOurs), "%s: name", when);
    };
    specs("created");
    CHECK(I(g_donor, 0xB4) == 0x1000 + 0xB0 + 4 || I(g_donor, 0xB4) == 0, "the SPAS template itself must not change");

    // ---- a save restores the object without its stats
    for (int off = 0x5C; off < 0xBC; off += 4) FW(g_made, off, uint32_t(0));
    for (int off = 0xC0; off < 0xE0; off += 4) FW(g_made, off, uint32_t(0));
    g_madeAmmo->n = 0; g_madeParts->n = 0;
    CHECK(((T1)0x00427580)(g_group, nullptr) == 0x4321, "AttachGeoms result");
    specs("after a load");
    CHECK(g_made[0xE0] == 1 && g_made[0xE1] == 1, "after a load: flags");

    // ---- lookups by weapon name (the original code runs)
    static uint32_t anims[24][12];
    for (auto& a : anims) { a[0] = FU(kSpas); a[6] = 0xBEEF; }
    FW(reinterpret_cast<void*>(uintptr_t(0x006AFD7C)), 0, FU(anims)); *reinterpret_cast<uint8_t*>(0x006AFD78) = 1;       // the table counts as built
    CHECK(((T0)0x00525890)((void*)kOurs) == 0xBEEF, "GetAnimFor(our name)");
    uint8_t action[0x100] = {};
    FW(action, 0x5D, uint32_t(0xCAFE));
    CHECK(((T1)0x005258C0)(action, g_made) == 0xCAFE && I(action, 0x2C) == int32_t(FU(kSpas)) && I(action, 0x44) == 0xBEEF, "GetReloadAnim(our template)");
    ((T1)0x0051E7E0)(g_hero, g_item);
    uint8_t ourRecoil[0x18]; memcpy(ourRecoil, g_hero + 0x119A, 0x18);
    const uint32_t keep = I(g_made, 4);
    CHECK(!strcmp(reinterpret_cast<const char*>(uintptr_t(keep)), kOurs), "the template got its own name back");
    FW(g_made, 4, FU(kSpas)); ((T1)0x0051E7E0)(g_hero, g_item); FW(g_made, 4, keep);
    CHECK(!memcmp(ourRecoil, g_hero + 0x119A, 0x18), "recoil differs from the SPAS");

    // ---- texts: a small tree in the engine's format, searched by the original code. Node = {count, (count-1) dword offsets, then entries "name\0" + node}; leaf = {1, text}
    auto leaf = [](const char* name, const char* text) { return std::string(name) + '\0' + '\1' + text + '\0'; };
    auto dir1 = [](const char* name, const std::string& child) { return std::string(name) + '\0' + '\1' + child; };
    typedef const char*(__stdcall * Look)(const char*, const void*);
    const Look look = (Look)0x0042A870;
    auto text = [&](const std::string& root, const char* path) { const char* r = look(path, root.data()); return std::string(!r ? "(null)" : *r == 1 ? r + 1 : "(no type byte)"); };
    const std::string shortTree  = '\1' + dir1("AllLevels", dir1("Items", dir1("ShortNames", leaf(kSpas, "SPAS 12"))));
    const std::string detailTree = '\1' + dir1("AllLevels", dir1("Items", dir1("Details", dir1(kSpas, leaf("Caliber", "12 gauge")))));
    CHECK(text(shortTree, "AllLevels/Items/ShortNames/RifleFranchiSpas12") == "SPAS 12", "the test tree does not work: %s", text(shortTree, "AllLevels/Items/ShortNames/RifleFranchiSpas12").c_str());
    CHECK(text(shortTree, "AllLevels/Items/ShortNames/RiflePumpAction") == "SP12 Pump", "short name");
    CHECK(text(detailTree, "AllLevels/Items/Details/RiflePumpAction/Caliber") == "12 gauge", "details come from the SPAS");
    CHECK(text(detailTree, "AllLevels/Items/Details/RiflePumpAction/Nope") == "(null)", "a missing text stays missing");

    // ---- the pump: ZActionChamberItem::Execute puts the start time 307 ticks ahead; one Update per 16 ms of game time
    g_ikVt[4] = (void*)+[](void*, void*) -> uint32_t { return FU(g_item); };
    static uint32_t ik[2]; ik[0] = FU(g_ikVt);
    uint8_t act[0x40] = {};
    FW(act, 0x08, FU(g_hero)); FW(act, 0x0C, FU(ik));
    auto pump = [&](int t0) {
        FW(act, 0x2C, int32_t(t0 + 307));
        g_state6 = g_state0 = g_sound = g_blend = g_setChamber = 0; g_minFrac = 9; g_chambered = 0;
        for (int ms = 0; ms < 5000; ms += 16) { FW(g_sys, 0x38, int32_t(t0 + ms * 1024 / 1000)); if (!(((T0)0x00485FA0)(act) & 0xFF)) return ms; }
        return -1;
    };
    for (int t0 : {5000, 9000}) {
        const int ms = pump(t0);
        CHECK(ms >= 700 && ms <= 720, "the pump took %d ms, expected 700", ms);
        CHECK(g_chambered == 1 && g_setChamber == 1 && g_state0 == 1 && g_state6 > 20, "round chambered once, state 6 then 0 (%d %d %d)", g_setChamber, g_state0, g_state6);
        CHECK(g_sound == 1 && g_soundId == I(g_donor, 0x90), "one Chamber sound, got %d of %X", g_sound, g_soundId);
        CHECK(g_blend > 20 && g_minFrac >= 0.2f && g_minFrac < 0.24f && g_frac > 0.66f && g_frac <= 0.7f && g_blendTime == 0.2f, "animation slice %f..%f blend %f", g_minFrac, g_frac, g_blendTime);
    }
    FW(menu, 0xF5, uint32_t(1)); g_blend = 0; FW(act, 0x2C, int32_t(1000 + 307)); FW(g_sys, 0x38, int32_t(9000));
    CHECK((((T0)0x00485FA0)(act) & 0xFF) == 1 && g_blend == 0, "a paused game must hold the pump");
    FW(menu, 0xF5, uint32_t(0));
    { uint8_t* a = g_anim; g_anim = nullptr; g_blend = 0; const int ms = pump(20000); g_anim = a; CHECK(ms >= 700 && ms <= 720 && g_blend == 0 && g_chambered == 1, "a missing animation must still chamber (%d ms)", ms); }

    // ---- the reload: 400 ms per shell + 150 ms back between shells, then the 550 ms pump; the real ReloadWeapon finishes
    uint8_t rel[0x100] = {};
    FW(rel, 0x08, FU(g_hero)); FW(rel, 0x0C, FU(ik));
    int clock = 40000;
    auto reload = [&](int rounds, int reserve, int stopAfterMs) {
        clock += 100000; g_rounds = rounds; g_reserve = reserve; g_chambered = 0;
        g_state5 = g_state0 = g_sound = g_loadSounds = g_blend = g_setAmmo = 0; g_minFrac = 9;
        FW(rel, 0x28, int32_t(clock + 307)); g_hero[0x1181] = 0;
        int last = rounds;
        for (int ms = 0; ms < 20000; ms += 16) {
            FW(g_sys, 0x38, int32_t(clock + ms * 1024 / 1000));
            const bool running = ((T0)0x00525550)(rel) & 0xFF;
            CHECK(g_rounds - last <= 1 || !running, "more than one shell in a frame"); last = g_rounds;
            if (!running) return ms;
            if (stopAfterMs && ms >= stopAfterMs) return ms;
        }
        return -1;
    };
    auto expect = [](int shells) { return 300 + (shells ? shells * 550 - 150 : 0) + 550; };
    struct { int rounds, reserve, shells; } cases[] = {{0, 40, 8}, {5, 40, 3}, {0, 3, 3}, {7, 1, 1}, {8, 10, 0}};
    for (auto& c : cases) {
        const int ms = reload(c.rounds, c.reserve, 0);
        CHECK(ms >= expect(c.shells) - 2 && ms <= expect(c.shells) + 34, "reload %d+%d took %d ms, expected %d", c.rounds, c.reserve, ms, expect(c.shells));
        CHECK(g_loadSounds == c.shells && g_sound == 1 && g_soundId == I(g_donor, 0x90), "reload %d+%d: %d Load sounds, %d Chamber", c.rounds, c.reserve, g_loadSounds, g_sound);
        CHECK(g_rounds == c.rounds + c.shells && g_reserve == c.reserve - c.shells && g_chambered == 1, "reload %d+%d: now %d+%d chambered %d", c.rounds, c.reserve, g_rounds, g_reserve, g_chambered);
        CHECK(g_state5 > 10 && g_state0 == 1 && g_frac > 0.66f && g_frac <= 0.7f && (c.shells ? g_minFrac < 0.03f : g_minFrac >= 0.33f), "reload %d+%d: state %d/%d poses %f..%f", c.rounds, c.reserve, g_state5, g_state0, g_minFrac, g_frac);
        CHECK(!c.shells || g_hero[0x1181] == 1, "the hero must recount his ammo");
    }
    reload(0, 40, 300 + 2 * 550 + 300);                                    // interrupted after the third shell went in
    CHECK(g_rounds == 3 && g_reserve == 37 && g_chambered == 0, "interrupted reload keeps the loaded shells: %d+%d", g_rounds, g_reserve);
    { const int ms = reload(0, 40, 0); CHECK(ms > 0 && g_rounds == 8 && g_loadSounds == 8, "a new reload after an interrupted one starts afresh"); }
    g_edb[0xB98] = 1; { reload(0, 0, 0); CHECK(g_rounds == 8 && g_loadSounds == 8 && g_setAmmo == 1, "infinite ammo: %d rounds, SetAmmoFor %d times (only the original's)", g_rounds, g_setAmmo); } g_edb[0xB98] = 0;

    // ---- the last magazine (no reserve ammo): real 0x0051D6D0 behind our ControlWeapon hook
    g_held = g_item;
    auto control = [&](int reserve, int rounds, int chambered, int busy) {
        FW(g_hero, 0x1182, int32_t(reserve)); g_rounds = rounds; g_chambered = chambered; g_busy = busy; g_chamberCalls = 0;
        CHECK(((T0)0x0051C7A0)(g_hero) == 0xABCD, "ControlWeapon result");
        return g_chamberCalls;
    };
    CHECK(control(0, 5, 0, 0) == 1, "last magazine, chamber empty: must pump");
    CHECK(control(0, 5, 1, 0) == 0, "round chambered: no pump");
    CHECK(control(0, 0, 0, 0) == 0, "empty gun: no pump");
    CHECK(control(0, 5, 0, 1) == 0, "hands busy: no second pump");
    CHECK(control(8, 5, 0, 0) == 0, "with reserve ammo the original does it");
    FW(g_made, 4, FU(kSpas)); CHECK(control(0, 5, 0, 0) == 0, "other weapons are not touched"); FW(g_made, 4, keep);
    g_busy = 0;

    // ---- getting it: GiveAtStart, one second after the hero appears; not twice
    g_held = nullptr;
    WriteIni(kIniOn + "GiveAtStart=1\n[fpu]\nProbe=0\n");
    Sleep(700);
    for (int i = 0; i < 300; ++i) { FW(g_sys, 0x38, int32_t(30000 + i * 16)); ((T0)0x0051C470)(g_hero); }
    CHECK(g_addItem == 1 && g_use == 1 && g_rounds == 8 && g_held == g_item, "GiveAtStart: added %d used %d rounds %d", g_addItem, g_use, g_rounds);
    CHECK(!LogHas("pumpgun: exception"), "an exception was swallowed, see h2re.log");
    // ---- the [decomp] switch must leave the 12 addresses to us
    WriteIni(kIniOn + "[decomp]\nEnabled=1\nAll=1\n[fpu]\nProbe=0\n");
    Status st;
    CHECK(WaitUntil([&] { return ReadStatus(&st) && st.on > 1000; }, 60000), "All=1 did not switch on (%zu)", st.on);
    size_t rows = 0;
    for (const Row& r : st.rows) for (uintptr_t a : kHooks) if (r.addr == a) { ++rows; CHECK(r.state != "ON", "%08X %s was taken over by [decomp]", r.addr, r.name.c_str()); }
    printf("  All=1: %zu functions on; %zu of our 12 addresses have a [decomp] row, all left to the mod\n", st.on, rows);
}

extern "C" __declspec(dllexport) int __cdecl RunLab(const char* exePath) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const char* dir = getenv("HOOKTEST_DIR");
    const char* phase = getenv("HOOKTEST_PHASE");
    if (!dir || !phase) { puts("HOOKTEST: set HOOKTEST_DIR and HOOKTEST_PHASE"); TerminateProcess(GetCurrentProcess(), 2); }
    char self[MAX_PATH];
    GetModuleFileNameA(nullptr, self, MAX_PATH);
    std::string dll = getenv("HOOKTEST_DLL") ? getenv("HOOKTEST_DLL") : std::string(self).substr(0, std::string(self).find_last_of('\\')) + "\\h2hook.dll";
    if (!MapGame(exePath)) TerminateProcess(GetCurrentProcess(), 3);
    g_snap.assign(reinterpret_cast<uint8_t*>(kBase), reinterpret_cast<uint8_t*>(kEnd));
    SetCurrentDirectoryA(dir);
    printf("HOOKTEST phase %s in %s\n", phase, dir);
    if (!strcmp(phase, "decomp")) PhaseDecomp(dll);
    else if (!strcmp(phase, "trace")) PhaseTrace(dll);
    else if (!strcmp(phase, "gsfail")) PhaseGsFail(dll);
    else if (!strcmp(phase, "state")) PhaseState(dll);
    else if (!strcmp(phase, "pumpgun")) PhasePumpgun(dll);
    else { printf("unknown phase %s\n", phase); g_fail++; }
    printf("HOOKTEST %s: %s (%d checks, %d failed)\n", phase, g_fail ? "FAIL" : "PASS", g_checks, g_fail);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_fail ? 1 : 0);
    return 0;
}
