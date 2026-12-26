// Differential test: ZTreeGroup_ctor (0x00455480) against the original code. Direct calls mocked (callmock.h):
//  * 0x0043EFB0 (ZGROUP ctor, thiscall, 3 stack args, RET 12): logs this + args, then OVERWRITES the first 0x84 bytes of the object with scripted random bytes and returns a random EAX
//    (the original ignores the result and returns this; the stores after the call must win over the mock's bytes, so a wrong store order / a missing store shows up in the post-state);
//  * 0x00456F30 (thiscall, no args): logs this and a hash of the object bytes [0, 0x84) at call time (so every store must have happened BEFORE this call), then writes five scripted dwords
//    at this+0x5D..0x70 (what the real callee does: it clears them) and returns a random EAX.
// The object is 0x83 bytes; the tail and a second object are guards (EAX must follow ECX). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_ctor.cpp"

namespace {
uint32_t Hash(const void* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M43EFB0(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x0043EFB0, self, a, b, c3);
    for (uint32_t i = 0; i < 0x84; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M456F30(void* self, void*) {
    lab::rec(0x00456F30, self, Hash(self, 0x84));
    for (uint32_t i = 0x5D; i < 0x71; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00455480, 115, ZTreeGroup_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00455480;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&M43EFB0);
    cm.mock(0x00456F30, (void*)&M456F30);
    cm.sites({0x004554AE, 0x004554DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x100];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1] + (c.rng.u32() & 3);          // the fields are unaligned anyway; vary the base alignment
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZTreeGroup_ctor(self, nullptr, a1, a2, a3); });
    }
}
