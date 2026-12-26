// Differential test: FUN_00489e80 (0x00489E80). __thiscall, no stack argument, plain RET. [this+0x12C] already set -> return it; else a virtual call (slot 70 = +0x118) on the object [this+0x6E]
// with (word global 0x006ABD3E, &this->0x12C, obj), then the slot is re-read and, if still 0, set to this+0xA8 with byte [this+0x88] = 1. The mock of slot 70 sometimes stores a value into the slot.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00489e80.cpp"

namespace {
uint32_t __fastcall soe_00489E80_M70(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(70, self, a, b, c);
    const uint32_t r = lab::ret32();
    if (r & 1) { const uint32_t v = (r & 2) ? 0u : (lab::ret32() | 1u); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(b)), &v, 4); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00489E80, 67, FUN_00489e80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00489E80;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t obj[0x100];
    lab::MockVT vt;
    vt.set(70, (void*)&soe_00489E80_M70);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.global(0x006ABD3E, 2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        sc.randomizeGlobals(c.rng);
        if (c.rng.u32() % 3 != 0) lab::put32(self, 0x12C, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00489e80(self, nullptr); });
    }
}
