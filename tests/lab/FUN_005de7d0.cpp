// Differential test: FUN_005de7d0 (0x005DE7D0, RET 8) against the original code. `this` gets the vtable 0x0065D648 stored; the first stack argument is an object whose vtable slot 23 ([+0x5C],
// one stack argument popped by the callee, result ignored) is a mock that logs ECX and the argument (= this+4); the second stack argument is unused (random). EAX = this is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005de7d0.cpp"

LAB_TEST(0x005DE7D0, 28, FUN_005de7d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005DE7D0;
    lab::MockVT vt;
    vt.set(23, (void*)&lab::MockU32<23, uint32_t>::fn);
    alignas(16) uint8_t obj[2][0x20];
    alignas(16) uint8_t reg[2][0x20];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    for (auto& o : reg) sc.add(o, sizeof o);
    for (int i = 0; i < 3000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        for (auto& o : reg) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        void* const self = obj[c.rng.u32() & 1];
        void* const rg = reg[c.rng.u32() & 1];
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rg, unused); },
                  [&] { return h2::impl::FUN_005de7d0(self, nullptr, rg, unused); });
    }
}
