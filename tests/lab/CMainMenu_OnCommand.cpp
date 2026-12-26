// Differential test: CMainMenu_OnCommand (0x0054D730, __thiscall, one stack argument (the command id), RET 4; jump table -> switch) against the original code.
// Every id of the table is driven (1, 2, 3, 4, 5, 31, 99, 100, 101), plus ids with no case (0, 6..30, 32..98, 102, random). Every mock whose EAX can reach the RET (or is tested)
// is a NAKED pass-through that logs ECX, the entry EAX and every popped dword and returns the entry EAX / AL replaced / random / 0:
//   direct 0x0054D960 (RET 4), 0x0041CD80, 0x0054DB30, 0x0054D9C0 (no stack argument); virtual G slot 39 (RET 8), G slot 26 (RET 12), W slot 183 (RET 4), this slot 35 (RET 4).
// 0x00422260 (no argument; ECX logged) returns the block G; this slot 33 (no argument) returns the block W. Global: g_pSysInterface (lab::SysIf; +0x98 the engine object).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMainMenu_OnCommand.cpp"

namespace {
uint8_t* g_g_54d730 = nullptr;
uint8_t* g_w_54d730 = nullptr;
uint32_t g_out_54d730 = 0;
void __cdecl H_54d730(uint32_t tag, void* ecxIn, uint32_t eaxIn, uint32_t n, const uint32_t* args) {
    lab::rec(tag, ecxIn, eaxIn, n);
    for (uint32_t k = 0; k < n; ++k) lab::g_env.log.push_back(args[k]);
    switch (lab::ret32() % 4) {
        case 0: g_out_54d730 = eaxIn; break;
        case 1: g_out_54d730 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_out_54d730 = 0; break;
        default: g_out_54d730 = lab::ret32(); break;
    }
}
#define PASS_54D730(NAME, TAG, N)                                  \
    __declspec(naked) void NAME() {                                \
        __asm { lea  edx, [esp + 4] }                              \
        __asm { push edx }                                         \
        __asm { push N }                                           \
        __asm { push eax }                                         \
        __asm { push ecx }                                         \
        __asm { push TAG }                                         \
        __asm { call H_54d730 }                                    \
        __asm { add  esp, 20 }                                     \
        __asm { mov  eax, dword ptr [g_out_54d730] }               \
        __asm { ret  4 * N }                                       \
    }
PASS_54D730(M960_54d730, 0x0054D960, 1)
PASS_54D730(Mcd80_54d730, 0x0041CD80, 0)
PASS_54D730(Mdb30_54d730, 0x0054DB30, 0)
PASS_54D730(M9c0_54d730, 0x0054D9C0, 0)
PASS_54D730(M39_54d730, 39, 2)
PASS_54D730(M26_54d730, 26, 3)
PASS_54D730(M183_54d730, 183, 1)
PASS_54D730(M35_54d730, 35, 1)
uint32_t __fastcall M422260_54d730(void* self, void*) { lab::rec(0x00422260u, self); return (uint32_t)(uintptr_t)g_g_54d730; }
uint32_t __fastcall M33_54d730(void* self, void*) { lab::rec(33, self); return (uint32_t)(uintptr_t)g_w_54d730; }
} // namespace

LAB_TEST(0x0054D730, 361, CMainMenu_OnCommand) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0054D730;
    lab::CallMocks cm;
    cm.mock(0x00422260, (void*)&M422260_54d730);
    cm.mock(0x0054D960, (void*)&M960_54d730);
    cm.mock(0x0041CD80, (void*)&Mcd80_54d730);
    cm.mock(0x0054DB30, (void*)&Mdb30_54d730);
    cm.mock(0x0054D9C0, (void*)&M9c0_54d730);
    cm.sites({0x0054D75B, 0x0054D7DA, 0x0054D7F1, 0x0054D84A, 0x0054D861, 0x0054D875, 0x0054D88E});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t g[0x40];
    alignas(16) uint8_t w[0x40];
    g_g_54d730 = g;
    g_w_54d730 = w;
    lab::MockVT svt, gvt, wvt;
    svt.set(33, (void*)&M33_54d730);
    svt.set(35, (void*)&M35_54d730);
    gvt.set(39, (void*)&M39_54d730);
    gvt.set(26, (void*)&M26_54d730);
    wvt.set(183, (void*)&M183_54d730);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g, sizeof g);
    sc.add(w, sizeof w);
    sys.declare(sc);
    const uint32_t ids[] = {1, 2, 3, 4, 5, 31, 99, 100, 101};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g, sizeof g);
        lab::fill(c.rng, w, sizeof w);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(g, 0, gvt.slot);
        lab::putp(w, 0, wvt.slot);
        uint32_t id;
        switch (c.rng.below(6)) {
            case 0: id = 0; break;
            case 1: id = c.rng.below(110); break;
            case 2: id = c.rng.u32(); break;
            default: id = ids[c.rng.below(9)]; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::CMainMenu_OnCommand(self, nullptr, id); });
    }
}
