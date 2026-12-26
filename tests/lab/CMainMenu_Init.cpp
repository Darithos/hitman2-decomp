// Differential test: CMainMenu_Init (0x0054D4B0; thiscall, two stack arguments, RET 8) against the original. Global fixture: g_pSysInterface (lab::SysIf; byte +0x60
// and the object at +0x1704 with its own mock vtable).
// Direct callees mocked (arity from each callee's RET n): 0x0054BD70 (ECX = this, 2 args, RET 8), 0x005C1430 (ECX = stream, RET 0, random full EAX),
// 0x004BE970 (ECX = the by-value GEOMREF slot, 1 arg, RET 4: logs the arg, writes a scripted dword at [ecx], returns ecx; the ECX address itself is a stack
// address and is not logged). Virtual: this slot 33 (RET 0, returns one of two ZWINDOWS mock objects), slot 22 (RET 4); ZWINDOWS slots 204 (RET 20: the
// by-value ref dword is logged as a value) and 184 (RET 4); [sys+0x1704] slot 3 (RET 12): a NAKED pass-through mock that sometimes returns its entry EAX
// or only AL written (the full EAX is compared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CMainMenu_Init.cpp"

namespace {
alignas(16) uint8_t g_self_54d4b0[0x100];
alignas(16) uint8_t g_wins_54d4b0[2][0x20];
alignas(16) uint8_t g_ev_54d4b0[0x20];
uint32_t g_out_54d4b0 = 0;

uint32_t __fastcall MRef_54d4b0(void* self, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    lab::put32(self, 0, lab::ret32());
    return (uint32_t)(uintptr_t)self;
}
void* __fastcall M33_54d4b0(void* self, void*) {
    lab::rec(33, self);
    return g_wins_54d4b0[lab::ret32() & 1];
}
void __cdecl H3_54d4b0(void* ecxIn, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(3, ecxIn, a, b, c3);
    switch (lab::ret32() % 3) {
        case 0: g_out_54d4b0 = eaxIn; break;
        case 1: g_out_54d4b0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_54d4b0 = lab::ret32(); break;
    }
}
__declspec(naked) void M3_54d4b0() {      // thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H3_54d4b0
        add  esp, 20
        mov  eax, dword ptr [g_out_54d4b0]
        ret  12
    }
}
} // namespace

LAB_TEST(0x0054D4B0, 273, CMainMenu_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0054D4B0;
    alignas(16) uint8_t window[0x20];
    alignas(16) uint8_t stream[0x20];
    lab::MockVT selfvt, winsvt, evvt;
    selfvt.set(33, (void*)&M33_54d4b0);
    selfvt.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    winsvt.set(204, (void*)&lab::MockU32<204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    winsvt.set(184, (void*)&lab::MockU32<184, uint32_t>::fn);
    evvt.set(3, (void*)&M3_54d4b0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_54d4b0, sizeof g_self_54d4b0);
    sc.add(g_wins_54d4b0, sizeof g_wins_54d4b0);
    sc.add(g_ev_54d4b0, sizeof g_ev_54d4b0);
    sc.add(window, sizeof window);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x004BE970, (void*)&MRef_54d4b0);
    cm.sites({0x0054D4BF, 0x0054D4C6, 0x0054D4D3, 0x0054D4E0, 0x0054D4ED, 0x0054D4FA, 0x0054D507, 0x0054D514, 0x0054D521, 0x0054D554});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_54d4b0, sizeof g_self_54d4b0);
        lab::fill(c.rng, g_wins_54d4b0, sizeof g_wins_54d4b0);
        lab::fill(c.rng, g_ev_54d4b0, sizeof g_ev_54d4b0);
        lab::fill(c.rng, window, sizeof window);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(g_self_54d4b0, 0, selfvt.slot);
        lab::putp(g_wins_54d4b0[0], 0, winsvt.slot);
        lab::putp(g_wins_54d4b0[1], 0, winsvt.slot);
        lab::putp(g_ev_54d4b0, 0, evvt.slot);
        lab::putp(sys.blk, 0x1704, g_ev_54d4b0);
        if (i & 1) sys.blk[0x60] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_54d4b0, window, stream); },
                  [&] { return h2::impl::CMainMenu_Init(g_self_54d4b0, nullptr, window, stream); });
    }
}
