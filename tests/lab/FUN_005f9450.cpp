// Differential test: FUN_005f9450 (0x005F9450) against the original code (__thiscall, one stack argument, RET 4): releases the hash entry of `key`. H = [this]; H->vf4(key) (AL tested; NAKED
// pass-through mock: logs ECX, the entry EAX = the vtable pointer, the argument; returns the entry EAX / AL-patched / random, so a path with AL == 0 returns the callee's EAX in full, 0xFF.. junk
// included). On AL != 0: idx = [[this+4] + ([H+0x10] & key)*4]; [this + idx*4 + 0xC] = [this+0x810]; [[this+8] + idx*0xE0 + 0xC] = 0; [this+0x810] = idx; [[this+4] + ([H+0x10] & key)*4] = -1;
// --[this+0x80C]; EAX = [H+0x10] & key. The table cells hold small indices so every write stays inside the test blocks; the mask is small.
#include "lab.h"
#include "../../src/engine/FUN_005f9450.cpp"

namespace {
uint32_t __cdecl S9450_H4(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(4, ecxv, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void S9450_M4() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call S9450_H4
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F9450, 96, FUN_005f9450) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9450;
    lab::MockVT vt;
    vt.set(4, (void*)&S9450_M4);
    alignas(16) uint8_t self[0x900], h[0x40], tbl[0x40], ent[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(h, sizeof h);
    sc.add(tbl, sizeof tbl);
    sc.add(ent, sizeof ent);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, h, sizeof h);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, ent, sizeof ent);
        lab::putp(h, 0, vt.slot);
        lab::put32(h, 0x10, c.rng.below(16));
        for (int j = 0; j < 16; ++j) lab::put32(tbl, 4 * j, c.rng.below(15));
        lab::putp(self, 0, h);
        lab::putp(self, 4, tbl);
        lab::putp(self, 8, ent);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005f9450(self, nullptr, key); });
    }
}
