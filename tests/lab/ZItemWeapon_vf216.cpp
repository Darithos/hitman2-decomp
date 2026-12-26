// Differential test: ZItemWeapon_vf216 (0x00477180) against the original code. Lab v2: the direct call 0x004746C0 is mocked (tests/lab/callmock.h).
// The callee mock also scribbles over the byte this+0xEE, so a store done BEFORE the call (instead of after it) would show up in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf216.cpp"

namespace {
uint32_t __fastcall Mock4746C0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004746C0, self, a, b);
    static_cast<uint8_t*>(self)[0xEE] = static_cast<uint8_t>(lab::ret32());      // the callee changes the flag byte: the store of 1 must come afterwards
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00477180, 35, ZItemWeapon_vf216) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477180;
    lab::MockVT vt;
    vt.set(206, (void*)&lab::MockZ<206>::fn);                                         // zero about half of the time
    lab::CallMocks cm;
    cm.mock(0x004746C0, (void*)&Mock4746C0);                                          // __thiscall callee, 2 stack args, result in EAX
    cm.sites({0x00477195});                                                           // the `call 0x004746c0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf216(self, nullptr); });
    }
}
