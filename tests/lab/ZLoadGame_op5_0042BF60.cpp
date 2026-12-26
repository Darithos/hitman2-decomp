// Differential test: ZLoadGame_op5_0042BF60 (0x0042BF60) against the original code, with a mock vtable that supplies the length and the bytes.
#include "lab.h"
#include "../../src/game/ZLoadGame_op5_0042BF60.cpp"

namespace {
// Slot 6 is used twice: first to read the 4-byte length into a local (logged by value, not by address), then to read that many bytes into the caller's buffer.
const void* g_dst = nullptr;
uint32_t g_len = 0;
uint32_t __fastcall Slot6(void* self, void*, void* p, uint32_t n) {
    if (p == g_dst) {
        lab::rec(6, self, p, n);
        for (uint32_t i = 0; i < n && i < 0x30; ++i) static_cast<uint8_t*>(p)[i] = static_cast<uint8_t>(lab::ret32());
    } else {
        lab::rec(0x60, self, n);                                    // the length read: the pointer is a stack address, so only n is logged
        memcpy(p, &g_len, 4);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042BF60, 60, ZLoadGame_op5_0042BF60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BF60;
    lab::MockVT vt;
    vt.set(6, (void*)&Slot6);
    alignas(16) uint8_t self[0x40], dst[0x40];
    g_dst = dst;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, vt.slot);
        g_len = (c.rng.below(4) == 0) ? 0u : 1 + c.rng.below(0x30);   // empty string (dst[0] = 0) or up to 0x30 bytes
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZLoadGame_op5_0042BF60(self, nullptr, dst); });
    }
}
