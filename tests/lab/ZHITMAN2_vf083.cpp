// Differential test: ZHITMAN2_vf083 (0x00513370) against the original. Lab v2 + global fixtures: g_pSysInterface (sysif.h; +0x7A0 = -1 / 0 / 1 / 2 / other), the dwords
// 0x0068EA48..0x0068EA5F (one declaration, randomised), and 0x006A8C88 (a FUNCTION pointer global: a mock that logs ECX, or null).
// The null case executes the original's `int3` (0x005133FE): a vectored handler installed by this test steps over an int3 byte (EIP + 1, as a debugger that continues would)
// and counts it; the count is logged after each run, so ours must break exactly as often (its __debugbreak()).
// Direct calls mocked: 0x45C3D0, 0x424310, 0x520A90, 0x422270 / 0x422260 (-> the settings object), 0x4206E0 (x2, RET 16), 0x5BE310 (RET 4).
// Virtual: this (71: 3 args, 61 -> e or null, 9 -> A, 157: 4 args), e (20: 3 args), A (9 -> B), the chain objects (144: by name -> d / a random value / x2 / y-or-null),
// the settings object (34: writes the out dword: 2, 3 or random; logs the pointer's previous value = 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf083.cpp"

namespace {
uint8_t *g_A, *g_B, *g_d, *g_x2, *g_y, *g_e, *g_set;
volatile LONG g_breaks = 0;
LONG CALLBACK BreakStepper(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* p = (const uint8_t*)(uintptr_t)e->ContextRecord->Eip;
    if (*p != 0xCC) return EXCEPTION_CONTINUE_SEARCH;
    e->ContextRecord->Eip += 1;
    InterlockedIncrement(&g_breaks);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __fastcall MFn(void* ecx, void*) { lab::rec(0x6A8C88u, ecx); }
uint32_t __fastcall M34(void* self, void*, uint32_t name, uint32_t p) {
    lab::rec(34, self, name, lab::get32((void*)(uintptr_t)p, 0));
    const uint32_t k = lab::ret32() % 4;
    lab::put32((void*)(uintptr_t)p, 0, k == 0 ? 2u : k == 1 ? 3u : lab::ret32());
    return lab::ret32();
}
void* __fastcall MSet(void* self, void*) { lab::rec(0x422270u, self); return g_set; }
void* __fastcall MSet2(void* self, void*) { lab::rec(0x422260u, self); return g_set; }
void* __fastcall M61(void* self, void*, uint32_t a, uint32_t b) { lab::rec(61, self, a, b); return (lab::ret32() & 3) ? g_e : nullptr; }
void* __fastcall M9(void* self, void*) { lab::rec(9, self); return self == g_A ? g_B : g_A; }
uint32_t __fastcall M144(void* self, void*, uint32_t name, uint32_t z) {
    lab::rec(144, self, name, z);
    if (name == 0x0068F330u) return (uint32_t)(uintptr_t)g_d;
    if (name == 0x0068F324u) return (uint32_t)(uintptr_t)g_x2;
    if (name == 0x0068F320u) return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_y : 0u;
    return lab::ret32();
}
}

LAB_TEST(0x00513370, 677, ZHITMAN2_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00513370;
    lab::CallMocks cm;
    cm.mock(0x0045C3D0, (void*)&lab::MockU32<0x0045C3D0>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00520A90, (void*)&lab::MockU32<0x00520A90>::fn);
    cm.mock(0x00422270, (void*)&MSet);
    cm.mock(0x00422260, (void*)&MSet2);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005BE310, (void*)&lab::MockU32<0x005BE310, uint32_t>::fn);
    cm.sites({0x00513374, 0x00513385, 0x00513408, 0x00513419, 0x00513465, 0x005134B9, 0x005134FA, 0x00513573, 0x005135A2});
    if (!cm.ok()) c.fail("call mock setup failed");
    void* const veh = AddVectoredExceptionHandler(1, BreakStepper);
    alignas(16) uint8_t self[0x1240];
    alignas(16) uint8_t A[0x40], B[0x40], d[0x40], x2[0x40], y[0x40], e[0x40], set[0x40];
    g_A = A; g_B = B; g_d = d; g_x2 = x2; g_y = y; g_e = e; g_set = set;
    lab::MockVT vtThis, vtE, vtA, vtC, vtS;
    vtThis.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    vtThis.set(61, (void*)&M61);
    vtThis.set(9, (void*)&M9);
    vtThis.set(157, (void*)&lab::MockU32<157, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtE.set(20, (void*)&lab::MockU32<20, uint32_t, uint32_t, uint32_t>::fn);
    vtA.set(9, (void*)&M9);
    vtA.set(144, (void*)&M144);
    vtC.set(144, (void*)&M144);
    vtS.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (uint8_t* p : {A, B, d, x2, y, e, set}) sc.add(p, 0x40);
    sys.declare(sc);
    sc.global(0x0068EA48, 0x18);
    sc.globalPtr(0x006A8C88, (void*)&MFn, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint8_t* p : {A, B, d, x2, y, e, set}) lab::fill(c.rng, p, 0x40);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(e, 0, vtE.slot);
        lab::putp(A, 0, vtA.slot);
        lab::putp(B, 0, vtA.slot);
        lab::putp(d, 0, vtC.slot);
        lab::putp(x2, 0, vtC.slot);
        lab::putp(set, 0, vtS.slot);
        const uint32_t k = c.rng.below(7);
        lab::put32(sys.blk, 0x7A0, k == 0 ? 0xFFFFFFFFu : k == 1 ? 0u : k == 2 ? 1u : k == 3 ? 2u : k == 4 ? 3u : c.rng.u32());
        sc.globalPtr(0x006A8C88, (c.rng.below(3) == 0) ? nullptr : (void*)&MFn, 0);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_breaks = 0; const uint32_t r = original(self); lab::rec(0xB4EA4u, nullptr, (uint32_t)g_breaks); return r; },
                  [&] { g_breaks = 0; const uint32_t r = h2::impl::ZHITMAN2_vf083(self, nullptr); lab::rec(0xB4EA4u, nullptr, (uint32_t)g_breaks); return r; });
    }
    RemoveVectoredExceptionHandler(veh);
}
