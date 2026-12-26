// Differential test: FUN_005f8d30 (0x005F8D30, constructor) against the original code (__thiscall, no argument, plain RET). The initialiser 0x005F8DA0 (__thiscall, no stack argument, plain
// RET) is mocked at its call site by a mock that logs ECX and writes random dwords into the five fields the constructor clears (+0, +4, +8, +0x80C, +0x810), so the order "stores first,
// call after" is checked through the post-state. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f8d30.cpp"

namespace {
uint32_t __fastcall MInit(void* self, void*) {
    lab::rec(0x005F8DA0, self);
    uint8_t* s = static_cast<uint8_t*>(self);
    lab::put32(s, 0, lab::ret32());
    lab::put32(s, 4, lab::ret32());
    lab::put32(s, 8, lab::ret32());
    lab::put32(s, 0x80C, lab::ret32());
    lab::put32(s, 0x810, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F8D30, 34, FUN_005f8d30) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F8D30;
    lab::CallMocks cm;
    cm.mock(0x005F8DA0, (void*)&MInit);
    cm.sites({0x005F8D49});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x830];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f8d30(self, nullptr); });
    }
}
