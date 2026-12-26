// Differential test: FUN_005565b0 (0x005565B0, vtable slot 13: handler with a word id and an object pointer, RET 8) against the original code. Virtual slot 34 (called through this's
// vtable with the object pointer as its one stack argument, targets 0x0054C000 RET 4) is a mock whose AL result is driven both ways (and whose upper EAX bits are random: only AL is tested).
// The id's low word is driven to equal [this+0x238] (word), to be 0x8000, and to be neither (with random upper halves); the case where [this+0x238] is itself 0x8000 is included (equal wins).
// EAX = 0 is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005565b0.cpp"

LAB_TEST(0x005565B0, 63, FUN_005565b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005565B0;
    lab::MockVT vt;
    vt.set(34, (void*)&lab::MockU32<34, void*>::fn);
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(5);
        uint32_t id;
        if (k == 0) id = (c.rng.u32() & 0xFFFF0000u) | (lab::get32(self, 0x238) & 0xFFFFu);       // equals the word at +0x238
        else if (k == 1) id = (c.rng.u32() & 0xFFFF0000u) | 0x8000u;                                // 0x8000
        else if (k == 2) { lab::put32(self, 0x238, 0x8000u | (lab::get32(self, 0x238) & 0xFFFF0000u)); id = (c.rng.u32() & 0xFFFF0000u) | 0x8000u; }   // both
        else id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, obj); }, [&] { return h2::impl::FUN_005565b0(self, nullptr, id, obj); });
    }
}
