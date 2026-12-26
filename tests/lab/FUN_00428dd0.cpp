// Differential test: FUN_00428dd0 (0x00428DD0) against the original code. __thiscall, one stack argument (the stream object, RET 4). The table (8-byte entries) is at [this+0x44], the count at
// [this+0x4C] (0..6, also 0 = the empty path); the object's vtable slot 5 (`call [eax+0x14]`, one 4-byte argument = the ADDRESS of the entry's second dword) is a MockU32 (random result: it must
// not reach EAX). EAX = the reloaded count. The call log checks the order and the arguments (addresses inside the shared table block) of every iteration.
#include "lab.h"
#include "../../src/engine/FUN_00428dd0.cpp"

LAB_TEST(0x00428DD0, 47, FUN_00428dd0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00428DD0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t table[0x60];
    alignas(16) uint8_t obj[0x20];
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockU32<5, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x44, table);
        lab::putp(obj, 0, vt.slot);
        const uint32_t n = c.rng.below(8) == 0 ? 0u : c.rng.below(7);
        lab::put32(self, 0x4c, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_00428dd0(self, nullptr, obj); });
    }
}
