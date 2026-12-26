// Differential test: FUN_0040efc0 (0x0040EFC0) against the original code: a __thiscall method, two stack arguments (RET 8): `ok = this.vf8(a1, &out, a2)` (call [vt+0x20], three stack arguments pushed a2, &out, a1;
// target 0x0040EF30 pops 0xC) with an 8-byte local `out`; if AL != 0 the result is EDX:EAX = out[1]:out[0], else 0:0.
// The slot-8 mock (__fastcall, pops three dwords like the real target) logs `this`, a1 and a2 (the out pointer is a stack address: not comparable), fills ALL 8 bytes of the out region and returns an EAX whose
// AL is zero about half of the time and whose upper bits are random junk (only AL may decide). EAX is compared through Both(); EDX is captured from the 64-bit return of both sides and compared right after.
#include "lab.h"
#include "../../src/engine/FUN_0040efc0.cpp"

namespace {
uint32_t __fastcall Slot8(void* self, void*, uint32_t a1, uint32_t* out, uint32_t a2) {
    lab::rec(8, self, a1, a2);
    out[0] = lab::ret32();
    out[1] = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 1u) ? ((r & 0xFFFFFF00u) | (((r >> 1) & 0xFFu) | 1u)) : (r & 0xFFFFFF00u);
}
} // namespace

LAB_TEST(0x0040EFC0, 51, FUN_0040efc0) {
    typedef uint64_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040EFC0;
    lab::MockVT vt;
    vt.set(8, (void*)&Slot8);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        uint32_t hiO = 0, hiM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const uint64_t v = original(self, a1, a2); hiO = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); },
                  [&] { const uint64_t v = h2::impl::FUN_0040efc0(self, nullptr, a1, a2); hiM = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); });
        c.eq32(hiO, hiM, "EDX (high dword)");
    }
}
