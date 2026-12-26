// fnlab.dll: maps the pristine exe over the host stub's image (see fnlab_host.cpp) and differential-tests reimplementations against the ORIGINAL
// functions, using mock objects for virtual calls. Only functions that touch no imports and no un-initialised globals can be called.
#include <windows.h>
#include <cmath>
#include <float.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "lab/lab.h"

// ---- mocks ---------------------------------------------------------------------------------------------------------------
static float g_nearDamage = 0, g_farDamage = 0;
static float __fastcall MockNearDamage(void*, void*) { return g_nearDamage; }   // ammo template vtable slot 194 (thiscall, no args, float in ST0)
static float __fastcall MockFarDamage(void*, void*)  { return g_farDamage; }    // slot 195
static void* g_ammoTemplate = nullptr;
static void* __fastcall MockGetTemplate(void*, void*) { return g_ammoTemplate; } // ammo item vtable slot 192

#include "map_game.h"

static int TestFtol() {
    int bad = 0;
    for (float v : {0.0f, 2.7f, -2.7f, 0.21f, 1.5f, 1e6f, -123456.78f}) {
        int r;
        void* fn = (void*)0x005A145C;
        __asm { fld dword ptr [v]
                call dword ptr [fn]
                mov r, eax }
        if (r != (int)v) { ++bad; printf("  __ftol(%g) = %d, expected %d\n", v, r, (int)v); }
    }
    printf("__ftol (0x5A145C): %s\n", bad ? "MISMATCH" : "matches (int) truncation on 7 values");
    return bad;
}

static int TestComputeDamage() {
    void* amVt[256] = {};  amVt[192] = (void*)MockGetTemplate;
    void* tplVt[256] = {}; tplVt[194] = (void*)MockNearDamage; tplVt[195] = (void*)MockFarDamage;
    struct Obj { void** vt; } ammoItem{amVt}, ammoTpl{tplVt};
    g_ammoTemplate = &ammoTpl;
    alignas(16) uint8_t weapon[0x130] = {};              // ZItemTemplateWeapon: near +0xCC, far +0xD0, damage mul +0xD4
    typedef float(__thiscall* Fn)(void* self, void* ammoItem, float dist);
    Fn original = (Fn)0x00475880;
    auto mine = [&](float d) -> float {                   // the same algorithm as src/weapons/ComputeDamageAtDistance.cpp
        const float nearR = *(float*)(weapon + 0xCC), farR = *(float*)(weapon + 0xD0), mul = *(float*)(weapon + 0xD4);
        if (d <= nearR) return g_nearDamage * mul;
        if (farR < d)   return g_farDamage * mul;
        return (g_nearDamage - ((d - nearR) / (farR - nearR)) * (g_nearDamage - g_farDamage)) * mul;
    };
    srand(12345);
    long n = 0, mism = 0;
    double worst = 0;
    for (int i = 0; i < 200000; ++i) {
        const float nearR = (float)(rand() % 6000), farR = nearR + 1.0f + (float)(rand() % 9000);
        *(float*)(weapon + 0xCC) = nearR; *(float*)(weapon + 0xD0) = farR; *(float*)(weapon + 0xD4) = 0.1f + (rand() % 400) / 100.0f;
        g_nearDamage = (float)(rand() % 5000) / 100.0f; g_farDamage = (float)(rand() % 5000) / 100.0f;
        const float d = (float)(rand() % 20000) + (rand() % 100) / 100.0f;
        const float o = original(weapon, &ammoItem, d), r = mine(d);
        const double err = std::fabs((double)o - r) / (1.0 + std::fabs((double)o));
        if (err > worst) worst = err;
        if (err > 1e-5) { if (++mism <= 5) printf("  MISMATCH d=%g near=%g far=%g: original=%.7g mine=%.7g\n", d, nearR, farR, o, r); }
        ++n;
    }
    printf("ComputeDamageAtDistance (0x475880): %ld random cases vs the original, %ld mismatches, worst relative error %.3g\n", n, mism, worst);
    return (int)mism;
}

// ---- registry, tracing, runner ----------------------------------------------------------------------------------------------
namespace lab {
std::vector<Test>& Registry() { static std::vector<Test> r; return r; }
Ctx* g_cur = nullptr;
}

// Instruction-level coverage of the ORIGINAL: TraceOn() sets the CPU trap flag, StepHandler records every EIP that lies inside the
// function under test, TraceOff() clears the flag again. Only calls wrapped in lab::Orig() are traced.
static volatile LONG g_tracing = 0;       // 1 = the original is being stepped (coverage), 2 = our reimplementation is being stepped (register check)

// Shadow call stack for the callee-saved register check. A frame is pushed when a step lands on the first instruction of a callee (the
// previous instruction was a CALL: ESP dropped by 4 and [ESP] is the address after it) and checked when a RET is about to run with ESP
// back at that frame's return address. Mode 2 checks every function outside the game image (our code, the mocks, the test's lambdas); real
// original callees (h2::callThis) are not ours to judge. Mode 1 only notes what the function under test itself does, so a register the
// ORIGINAL changes (a hand-written routine) is not held against ours.
struct ShadowFrame { uint32_t esp, ebx, esi, edi, ebp, entry; bool target; uint32_t site; };
// LABPOP: what each call made by the ORIGINAL function under test had popped when it returned (bytes of the callee's final RET n), per call site. In a test the callee is
// usually a mock, so this is the arity the MOCK gives the call; tools/audit_mock_pops.py compares it with the RET n of the real target (a mock that shares a misread nested
// call with the source makes the lab pass: ZLNKOBJ_vf146, ZTRACKLNKHM2_vf380).
struct PopSite { uint32_t site, mask; };                                         // mask bit n = the callee popped n arguments (n > 30 -> bit 31)
static PopSite g_pops[1024];                                     // int_r1224d: 512 -> 1024 (00569A90 has 567 call sites, 005D7B20 650)
static int g_npops = 0;
static void NotePop(uint32_t site, uint32_t bytes) {
    const uint32_t bit = 1u << ((bytes % 4u) || bytes / 4u > 30u ? 31u : bytes / 4u);
    for (int i = 0; i < g_npops; ++i) if (g_pops[i].site == site) { g_pops[i].mask |= bit; return; }
    if (g_npops < 1024) g_pops[g_npops++] = {site, bit};
}
static ShadowFrame g_frames[512];
static int g_nframes = 0, g_checkRegs = 1;
static uint32_t g_prevEip = 0, g_prevEsp = 0, g_mineSteps = 0;
static bool InGame(uint32_t a) { return a >= 0x00400000u && a < 0x006E0000u; }

static void ShadowStep(lab::Ctx* c, const CONTEXT* x, int mode) {
    const uint32_t eip = x->Eip, esp = x->Esp;
    if (g_prevEip && esp == g_prevEsp - 4) {                                      // did the previous instruction CALL?
        const uint32_t ret = *reinterpret_cast<const uint32_t*>(esp), len = ret - g_prevEip;
        const uint8_t* p = reinterpret_cast<const uint8_t*>(g_prevEip);
        if ((len == 5 && p[0] == 0xE8) || (len >= 2 && len <= 7 && p[0] == 0xFF && ((p[1] >> 3) & 7) == 2)) {
            if (g_nframes < 512) g_frames[g_nframes] = {esp, x->Ebx, x->Esi, x->Edi, x->Ebp, eip, eip == c->addr, g_prevEip};
            ++g_nframes;
        }
    }
    if (mode == 1 && eip == c->addr && g_nframes > 0 && g_nframes <= 512 && g_frames[g_nframes - 1].esp == esp) g_frames[g_nframes - 1].target = true;   // entered through a `jmp` thunk (lab::EaxThunk)
    const uint8_t op = *reinterpret_cast<const uint8_t*>(eip);
    if (op == 0xC3 || op == 0xC2) {
        while (g_nframes > 0 && (g_nframes > 512 || g_frames[g_nframes - 1].esp < esp)) --g_nframes;   // frames left without a RET
        if (g_nframes > 0 && g_frames[g_nframes - 1].esp == esp) {
            const ShadowFrame& f = g_frames[--g_nframes];
            const uint32_t mask = (f.ebx != x->Ebx ? 1u : 0u) | (f.esi != x->Esi ? 2u : 0u) | (f.edi != x->Edi ? 4u : 0u) | (f.ebp != x->Ebp ? 8u : 0u);
            if (mode == 1 && f.site >= c->addr && f.site - c->addr < c->size) NotePop(f.site, op == 0xC2 ? *reinterpret_cast<const uint16_t*>(eip + 1) : 0u);
            if (mode == 1) { if (f.target) c->origClobber |= mask; }
            else if ((mask & ~c->origClobber) && !InGame(f.entry)) {
                ++c->regBad;
                c->fail("callee-saved registers changed by our code (function entered at %08X, call depth %d):%s%s%s%s  EBX %08X->%08X ESI %08X->%08X EDI %08X->%08X EBP %08X->%08X",
                        f.entry, g_nframes, (mask & 1) ? " EBX" : "", (mask & 2) ? " ESI" : "", (mask & 4) ? " EDI" : "", (mask & 8) ? " EBP" : "",
                        f.ebx, (uint32_t)x->Ebx, f.esi, (uint32_t)x->Esi, f.edi, (uint32_t)x->Edi, f.ebp, (uint32_t)x->Ebp);
            }
        }
    }
    g_prevEip = eip; g_prevEsp = esp;
}

// Frame watch (lab::FrameWatch, round r1226a): while OUR code is stepped (mode 2), remember which stack bytes in a 2 KB window around our entry were
// written by an instruction at which shadow depth; a byte counts as ours when the function that owns the iterator's frame (or a caller) wrote it,
// not a mock (deeper) and not the trap's own exception dispatch (that writes below ESP only). lab::RefRunOverlap(it) asks it for the upper 8 bytes of a REFTAB iterator handed to a list mock:
// if our code wrote any of them, the buffer is smaller than the 12 bytes the real callee writes and holds our own data there.
static bool g_fw = false, g_fwArmed = false;
static uint8_t* g_fwLo = nullptr;
static uint8_t g_fwSnap[0x800], g_fwDepth[0x800];
static int g_fwHits = 0, g_fwByte = 0, g_fwD = 0;
static const void* g_fwAt = nullptr;
static void FrameWatchStep(const CONTEXT* x, int depth) {
    if (!g_fwArmed) {
        if (g_nframes < 1) return;
        g_fwLo = reinterpret_cast<uint8_t*>(x->Esp) - 0x780;
        MEMORY_BASIC_INFORMATION mi;                     // the window must be committed, readable stack (no guard page)
        if (!VirtualQuery(g_fwLo, &mi, sizeof mi) || mi.State != MEM_COMMIT || (mi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
            reinterpret_cast<uint8_t*>(mi.BaseAddress) + mi.RegionSize < g_fwLo + sizeof g_fwSnap) { g_fw = false; return; }
        memcpy(g_fwSnap, g_fwLo, sizeof g_fwSnap); memset(g_fwDepth, 0, sizeof g_fwDepth); g_fwArmed = true;
        return;
    }
    const uintptr_t esp = x->Esp;
    for (size_t i = 0; i < sizeof g_fwSnap; ++i)
        if (g_fwLo[i] != g_fwSnap[i]) {
            g_fwSnap[i] = g_fwLo[i];
            if (reinterpret_cast<uintptr_t>(g_fwLo + i) >= esp) g_fwDepth[i] = static_cast<uint8_t>(depth > 255 ? 255 : depth);
        }
}
namespace lab {
void FrameWatch(bool on) { g_fw = on; g_fwArmed = false; }
bool RefRunOverlap(const void* it) {
    if (!g_fw || !g_fwArmed || g_tracing != 2 || !g_cur) return false;
    const uint8_t* p = static_cast<const uint8_t*>(it) + 4;
    int owner = 0;                                       // depth of the function whose frame holds the iterator: frames entered above it
    for (int f = 0; f < g_nframes && f < 512; ++f) if (g_frames[f].esp > reinterpret_cast<uintptr_t>(it)) owner = f + 1;
    for (int k = 0; k < 8; ++k) {
        const ptrdiff_t i = p + k - g_fwLo;
        if (i < 0 || i >= static_cast<ptrdiff_t>(sizeof g_fwDepth)) continue;
        const int d = g_fwDepth[i];
        if (d >= 1 && d <= owner) {                     // reported by TraceOff (no printf while stepped: a syscall there kills the host)
            if (!g_fwHits++) { g_fwByte = 4 + k; g_fwAt = it; g_fwD = d; }
            return true;
        }
    }
    return false;
}
}

static LONG CALLBACK StepHandler(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP) return EXCEPTION_CONTINUE_SEARCH;
    const LONG mode = g_tracing;
    if (!mode) { e->ContextRecord->EFlags &= ~0x100u; return EXCEPTION_CONTINUE_EXECUTION; }
    const uint32_t eip = e->ContextRecord->Eip;
    lab::Ctx* c = lab::g_cur;
    if (c && mode == 1 && eip >= c->addr && eip - c->addr < sizeof c->hit) c->hit[eip - c->addr] = 1;
    const int depth0 = g_nframes;
    if (c && g_checkRegs) ShadowStep(c, e->ContextRecord, mode);
    if (mode == 2 && g_fw) FrameWatchStep(e->ContextRecord, depth0);
    if (mode == 2) ++g_mineSteps;
    e->ContextRecord->EFlags |= 0x100u;
    return EXCEPTION_CONTINUE_EXECUTION;
}
namespace lab {
__declspec(noinline) void TraceOn() {
    g_nframes = 0; g_prevEip = 0;
    g_tracing = 1;
    __asm { pushfd
            or dword ptr [esp], 0x100
            popfd }
}
__declspec(noinline) void TraceMineOn() {
    if (!g_checkRegs || g_mineSteps > 2000000u) return;   // step budget of ours per test (about 20 s): slow tests are still checked on their first cases and stay inside the watchdog
    g_nframes = 0; g_prevEip = 0; g_fwArmed = false;
    g_tracing = 2;
    __asm { pushfd
            or dword ptr [esp], 0x100
            popfd }
}
__declspec(noinline) void TraceOff() {
    g_tracing = 0;
    if (g_fwHits && g_cur) {
        g_cur->fail("RefRun overrun (%d list calls): byte +%d of the iterator at %p (a REFTAB slot 18 writes 12 bytes) was written by our own code at call depth %d: the buffer is too small",
                    g_fwHits, g_fwByte, g_fwAt, g_fwD);
        g_fwHits = 0;
    }
}
// The x87 tag word (FFFF = register stack empty). FNSTENV masks every x87 exception as a side effect: FLDENV puts the control word back.
__declspec(noinline) uint32_t X87Tags() {
    uint32_t env[7];
    __asm { fnstenv env
            fldenv env }
    return env[2] & 0xFFFFu;
}
}

static LONG CALLBACK CrashLogger(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode == 0xC0000005 || e->ExceptionRecord->ExceptionCode == 0xC0000409 || e->ExceptionRecord->ExceptionCode == 0xC000001D)
        printf("lab: EXCEPTION %08lx at %p (access address %p, kind %lu)\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress,
               e->ExceptionRecord->NumberParameters > 1 ? (void*)e->ExceptionRecord->ExceptionInformation[1] : nullptr,
               e->ExceptionRecord->NumberParameters > 0 ? (unsigned long)e->ExceptionRecord->ExceptionInformation[0] : 0ul);
    return EXCEPTION_CONTINUE_SEARCH;
}

// Legacy hand-written tests, kept as regression cases in the registry (no tracing / coverage for these).
static void LegacyFtol(lab::Ctx& c)    { c.cases = 7;      c.bad = TestFtol(); }
static void LegacyDamage(lab::Ctx& c)  { c.cases = 200000; c.bad = TestComputeDamage(); }
static lab::Registrar g_legacy1(0x005A145C, 0, "__ftol", LegacyFtol);
static lab::Registrar g_legacy2(0x00475880, 0, "ComputeDamageAtDistance", LegacyDamage);

static bool RunOne(const lab::Test& t, lab::Ctx& c, DWORD* code) {       // no C++ objects here: __try/__except is allowed
    __try { t.fn(c); return true; }
    __except (*code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static const char* g_running = "";
static volatile DWORD g_tick = 0;           // GetTickCount() when the current test started: the watchdog allows 180 s PER TEST, not per run
static DWORD WINAPI Watchdog(LPVOID) {
    for (;;) {
        Sleep(2000);
        if (GetTickCount() - g_tick > 180000) break;
    }
    printf("LABRESULT %s HANG\n", g_running);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), 3);
    return 0;
}

static bool Wanted(uint32_t addr, const char* only) {            // FNLAB_ONLY=00474310,00474340 restricts the run
    if (!only || !*only) return true;
    char key[16]; snprintf(key, sizeof key, "%08X", addr);
    return strstr(only, key) != nullptr;
}

extern "C" __declspec(dllexport) int __cdecl RunLab(const char* exePath) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AddVectoredExceptionHandler(1, CrashLogger);
    AddVectoredExceptionHandler(1, StepHandler);
    puts("lab: RunLab entered");
    if (const char* pc = getenv("FNLAB_PC")) {            // run every test under another x87 precision control: the game's Direct3D may use 24-bit
        const int bits = atoi(pc);
        _control87(bits == 24 ? _PC_24 : bits == 64 ? _PC_64 : _PC_53, _MCW_PC);
        unsigned short cw;
        __asm { fnstcw cw }
        printf("lab: x87 precision control set to %d-bit (hardware control word %04X)\n", bits == 24 ? 24 : bits == 64 ? 64 : 53, (unsigned)cw);
    }
    int rc = 1;
    if (MapGame(exePath)) {
        g_tick = GetTickCount();
        CreateThread(nullptr, 0, Watchdog, nullptr, 0, nullptr);
        const char* only = getenv("FNLAB_ONLY");
        if (const char* nr = getenv("FNLAB_NOREGCHECK")) g_checkRegs = (*nr == 0 || *nr == '0');   // FNLAB_NOREGCHECK=1: no shadow-stack register check
        rc = 0;
        int pass = 0, fail = 0;
        for (const lab::Test& t : lab::Registry()) {
            if (!Wanted(t.addr, only)) continue;
            lab::Ctx c; c.addr = t.addr; c.size = t.size; c.name = t.name; c.rng = lab::Rng(t.addr ^ 0x9E3779B9u);
            lab::g_cur = &c;
            g_mineSteps = 0; g_npops = 0; g_fw = false; g_fwArmed = false; g_fwHits = 0;
            char id[64]; snprintf(id, sizeof id, "%08X", t.addr);
            g_running = id;
            g_tick = GetTickCount();
            DWORD code = 0;
            const bool ran = RunOne(t, c, &code);
            lab::TraceOff();
            lab::EndTestGlobals(c);                        // LABGLOB line + the image's globals back to their pristine values
            lab::g_cur = nullptr;
            const char* verdict = !ran ? "CRASH" : (c.bad || c.cases == 0) ? "FAIL" : "PASS";
            printf("LABRESULT %08X %s cases=%ld bad=%ld worst=%.3g name=%s%s\n", t.addr, verdict, c.cases, c.bad, c.worst, t.name, !ran ? " (exception)" : "");
            if (!ran) printf("  exception code %08lX\n", code);
            if (c.tracedMine || c.origClobber || c.regBad) printf("LABREG %08X stepped=%ld bad=%ld origclobber=%X\n", t.addr, c.tracedMine, c.regBad, c.origClobber);
            if (g_npops) {
                printf("LABPOP %08X", t.addr);
                for (int i = 0; i < g_npops; ++i) printf(" %X:%X", g_pops[i].site - t.addr, g_pops[i].mask);
                printf("\n");
            }
            if (t.size) {
                printf("LABCOV %08X %u", t.addr, t.size);
                for (uint32_t o = 0; o < t.size && o < sizeof c.hit; ++o) if (c.hit[o]) printf(" %X", o);
                printf("\n");
            }
            if (verdict[0] == 'P') ++pass; else { ++fail; rc = 1; }
        }
        printf("lab: %d passed, %d failed\n", pass, fail);
    }
    printf("LAB RESULT: %s\n", rc ? "FAIL" : "PASS");
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), rc ? 1 : 0);   // the stub's image has been overwritten: never return into it
    return rc;
}
