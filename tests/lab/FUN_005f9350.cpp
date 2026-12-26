// Differential test: FUN_005f9350 (0x005F9350) against the original code (__thiscall, one stack argument, RET 4): hash lookup through the descriptor H = [this]: H->vf5(key) (AL tested; NAKED
// pass-through mock: logs ECX, the entry EAX and the argument, returns the entry EAX = the vtable pointer / AL-patched / random), then idx = [[this+4] + ([H+0x10] & key)*4]; idx == -1 -> 0, else
// idx*0xE0 + [this+8]. H is null a tenth of the time, key 0 a tenth; table entries are -1 a quarter of the time. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005f9350.cpp"

namespace {
uint32_t __cdecl S9350_H5(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(5, ecxv, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void S9350_M5() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call S9350_H5
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F9350, 90, FUN_005f9350) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9350;
    lab::MockVT vt;
    vt.set(5, (void*)&S9350_M5);
    alignas(16) uint8_t self[0x40], h[0x40], tbl[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(h, sizeof h);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, h, sizeof h);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(h, 0, vt.slot);
        lab::put32(h, 0x10, c.rng.below(16));                          // mask: index (mask & key) * 4 stays inside the 16-dword table
        for (int j = 0; j < 16; ++j) if (c.rng.below(4) == 0) lab::put32(tbl, 4 * j, 0xFFFFFFFFu);
        lab::putp(self, 0, c.rng.below(10) == 0 ? nullptr : h);
        lab::putp(self, 4, tbl);
        const uint32_t key = c.rng.below(10) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005f9350(self, nullptr, key); });
    }
}
