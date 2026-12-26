// Differential test: FUN_005efc00 (0x005EFC00, __stdcall(a1), RET 4, ECX not read). g_pSysInterface (0x006A8C64, a pointer global, the lab::SysIf fixture) -> engine object at +0x98 whose dword
// at +0xAD8 is the "current object" the chain walk stops at. Chain objects share one mock vtable: slot 9 (`call [vtbl+0x24]`, no argument) is a NAKED mock with two modes -- mode A returns one
// of four chain nodes, mode B returns the entry EAX unchanged (the vtable pointer, which the test makes the stop value, so the loop ends right away: shows the thunk preloads EAX).
// Slot 115 (`call [vtbl+0x1CC]`, one argument 0x100021) is a MockBool (AL random, junk above). EAX = the object reached, compared in full.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005efc00.cpp"

namespace {
int g_mode5efc00 = 0;
void* g_nodes5efc00[4];
uint32_t __cdecl N5efc00_H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(9, ecxIn, eaxIn);
    if (g_mode5efc00 == 1) return eaxIn;
    return (uint32_t)(uintptr_t)g_nodes5efc00[lab::ret32() % 4];
}
__declspec(naked) void N5efc00_M9() { __asm { push ecx
                                              push eax
                                              call N5efc00_H
                                              add  esp, 8
                                              ret } }
} // namespace

LAB_TEST(0x005EFC00, 90, FUN_005efc00) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005EFC00;
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(9, (void*)&N5efc00_M9);
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    alignas(16) uint8_t nodes[4][0x40];
    alignas(16) uint8_t first[0x40];
    lab::Scene sc;
    sc.add(first, sizeof first);
    for (int k = 0; k < 4; ++k) { sc.add(nodes[k], sizeof nodes[k]); g_nodes5efc00[k] = nodes[k]; }
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, first, sizeof first);
        lab::putp(first, 0, vt.slot);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, nodes[k], sizeof nodes[k]); lab::putp(nodes[k], 0, vt.slot); }
        g_mode5efc00 = (c.rng.below(4) == 0) ? 1 : 0;
        uint32_t target;
        if (g_mode5efc00 == 1) target = (uint32_t)(uintptr_t)vt.slot;                         // the thunk's EAX (vtable pointer) is the stop value
        else switch (c.rng.below(4)) {
            case 0: target = (uint32_t)(uintptr_t)nodes[c.rng.below(4)]; break;
            case 1: target = c.rng.u32(); break;                                              // never reached: the loop ends by vf115
            default: target = (uint32_t)(uintptr_t)nodes[c.rng.below(4)]; break;
        }
        lab::put32(sys.engine, 0xAD8, target);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(first); }, [&] { return h2::impl::FUN_005efc00(nullptr, nullptr, first); });
    }
}
