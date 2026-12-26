// Differential test: FUN_00440270 (0x00440270) against the original code: walk the chain `this, this.vf9(), ...` setting bit 0x10000 of the dword at +0x30 of each object. Each mock object has a
// vtable whose slot 9 (the Parent getter, __thiscall, no argument, plain RET) logs its ECX and returns the pointer stored in the object's dword +0x34 (the next block, or 0 at the end of
// the chain). The chain length is 0 (null this: EAX = the entry EAX) to 4. The original is entered with a chosen EAX (lab::EaxThunk); the full EAX is compared (0 after a walk).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00440270.cpp"

namespace {
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9, self);
    return *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(self) + 0x34);
}
} // namespace

LAB_TEST(0x00440270, 28, FUN_00440270) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00440270);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t blk[4][0x40];
    lab::Scene sc;
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        for (auto& b : blk) {
            lab::fill(c.rng, b, sizeof b);
            lab::putp(b, 0, vt.slot);
        }
        const uint32_t len = c.rng.below(5);                       // 0: this = null
        for (uint32_t j = 0; j < 4; ++j) lab::putp(blk[j], 0x34, j + 1 < len ? (void*)blk[j + 1] : nullptr);
        void* self = len ? (void*)blk[0] : nullptr;
        if (c.rng.below(4) == 0) {                                 // boundary values of the flag word
            const uint32_t v = c.rng.below(3) == 0 ? 0u : c.rng.below(2) ? 0x10000u : 0xFFFFFFFFu;
            for (auto& b : blk) lab::put32(b, 0x30, v);
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00440270(self, k); });
    }
}
