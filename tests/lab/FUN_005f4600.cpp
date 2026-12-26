// Differential test: FUN_005f4600 (0x005F4600, constructor) against the original code (__thiscall, one stack argument, RET 4). The base constructor 0x005EC5A0 (__thiscall, one stack argument,
// RET 4) is mocked at its call site by a mock that logs ECX and the argument AND writes random dwords into the five fields the constructor then overwrites (+0, +0x63C6, +0x63CA, +0x63CE,
// +0x63D2), so the order "call first, stores after" is checked through the post-state. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f4600.cpp"

namespace {
uint32_t __fastcall MBase(void* self, void*, uint32_t a1) {
    lab::rec(0x005EC5A0, self, a1);
    uint8_t* s = static_cast<uint8_t*>(self);
    lab::put32(s, 0, lab::ret32());
    lab::put32(s, 0x63C6, lab::ret32());
    lab::put32(s, 0x63CA, lab::ret32());
    lab::put32(s, 0x63CE, lab::ret32());
    lab::put32(s, 0x63D2, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F4600, 51, FUN_005f4600) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F4600;
    lab::CallMocks cm;
    cm.mock(0x005EC5A0, (void*)&MBase);
    cm.sites({0x005F4608});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x63E0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f4600(self, nullptr, a1); });
    }
}
