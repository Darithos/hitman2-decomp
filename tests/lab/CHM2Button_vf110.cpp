// Differential test: CHM2Button_vf110 (0x00534310) against the original code. Lab v2: both direct calls are mocked (__thiscall, 1 stack arg, RET 4):
// 0x004BEA70 (ZBUTTON part, result ignored by the original) and 0x00533CD0 (this+0xB4 part, its result is the function's EAX). Each mock logs this + the stream
// argument, scribbles scripted dwords into its own `this` (so the post-state shows which pointer was used) and returns a scripted full 32-bit value.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_vf110.cpp"

namespace {
uint32_t __fastcall Mock4BEA70(void* self, void*, uint32_t stream) {
    lab::rec(0x004BEA70, self, stream);
    for (size_t k = 0; k < 0xC4; k += 4) lab::put32(self, k, lab::ret32());      // the whole object (the ZBUTTON part may touch anything)
    return lab::ret32();
}
uint32_t __fastcall Mock533CD0(void* self, void*, uint32_t stream) {
    lab::rec(0x00533CD0, self, stream);
    lab::put32(self, 4, lab::ret32());                                           // the +0xB4 sub-object: dwords +4, +8, +C
    lab::put32(self, 8, lab::ret32());
    lab::put32(self, 12, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00534310, 31, CHM2Button_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00534310;
    lab::CallMocks cm;
    cm.mock(0x004BEA70, (void*)&Mock4BEA70);
    cm.mock(0x00533CD0, (void*)&Mock533CD0);
    cm.sites({0x00534319, 0x00534325});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::CHM2Button_vf110(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
