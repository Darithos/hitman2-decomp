// Differential test: ZLINEOBJ_vf155 (0x004C0B90) against the original code, with a mock slot that advances the cursor by 1..3 bytes.
#include "lab.h"
#include "../../src/engine/ZLINEOBJ_vf155.cpp"

namespace {
// slot 154: takes the address of the caller's cursor; logs the cursor's value (the text pointer), advances it by 1..3 bytes and returns a number
int32_t __fastcall Slot154(void* self, void*, const uint8_t** cursor) {
    lab::rec(154, self, *cursor);
    *cursor += 1 + lab::ret32() % 3;
    return (int32_t)lab::ret32();
}
} // namespace

LAB_TEST(0x004C0B90, 73, ZLINEOBJ_vf155) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x004C0B90;
    lab::MockVT vt;
    vt.set(154, (void*)&Slot154);
    alignas(16) uint8_t self[0x40], text[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(text, sizeof text);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        memset(text, 0, sizeof text);
        const uint32_t len = c.rng.below(0x20);                    // a text of 0..31 non-zero bytes, then zeros (the cursor can step over the terminator)
        for (uint32_t k = 0; k < len; ++k) text[k] = (uint8_t)(1 + c.rng.below(255));
        lab::putp(self, 0, vt.slot);
        const uint32_t count = c.rng.below(10);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, text, count); }, [&] { return (uint32_t)h2::impl::ZLINEOBJ_vf155(self, nullptr, text, count); });
    }
}
