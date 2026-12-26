// Differential test: ZRangeNotify_Command (0x004A01A0, __thiscall, two stack arguments id/arg, RET 8) against the original code. No globals.
// Mocked: 0x004A06C0, 0x004A0740, 0x004A07C0 (each __thiscall, one stack argument, RET 4, sites 004A01BD / 004A01DF / 004A0201); each mock logs this, the argument AND the byte at
// this+0xA1 (the busy flag must already be 1 when the handler runs). The id is the word at +0x9A / +0x9C / +0x9E (random upper half) or none of them; some cases make two of
// the words equal (the first match wins). EAX (always 0) compared in full; the flag byte is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRangeNotify_Command.cpp"

namespace {
template <uint32_t A> uint32_t __fastcall T_M(void* self, void*, uint32_t x) {
    lab::rec(A, self, x, static_cast<uint32_t>(static_cast<uint8_t*>(self)[0xA1]));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A01A0, 115, ZRangeNotify_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A01A0;
    lab::CallMocks cm;
    cm.mock(0x004A06C0, (void*)&T_M<0x004A06C0>);
    cm.mock(0x004A0740, (void*)&T_M<0x004A0740>);
    cm.mock(0x004A07C0, (void*)&T_M<0x004A07C0>);
    cm.sites({0x004A01BD, 0x004A01DF, 0x004A0201});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t w0 = c.rng.u32() & 0xFFFFu, w1 = c.rng.u32() & 0xFFFFu, w2 = c.rng.u32() & 0xFFFFu;
        const uint32_t dup = c.rng.below(5);
        lab::put32(self, 0x9A, w0 | (w1 << 16));                       // +0x9A = w0, +0x9C = w1
        self[0x9E] = static_cast<uint8_t>(w2); self[0x9F] = static_cast<uint8_t>(w2 >> 8);
        if (dup == 0) { self[0x9C] = self[0x9A]; self[0x9D] = self[0x9B]; }
        if (dup == 1) { self[0x9E] = self[0x9C]; self[0x9F] = self[0x9D]; }
        uint32_t id;
        switch (c.rng.below(5)) {
            case 0: id = w0; break;
            case 1: id = w1; break;
            case 2: id = w2; break;
            default: id = c.rng.u32() & 0xFFFFu; break;
        }
        if (c.rng.below(2)) id |= c.rng.u32() & 0xFFFF0000u;
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, arg); }, [&] { return h2::impl::ZRangeNotify_Command(self, nullptr, id, arg); });
    }
}
