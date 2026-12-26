// Differential test: FUN_005f13e0 (0x005F13E0, constructor, __thiscall(this), plain RET) against the original code. The base constructor 0x005ECB70 (__thiscall, no stack argument, plain RET) is
// mocked at its call site 0x005F13E3 (MockU32: logs ECX, returns a random EAX which the function drops; the mock also writes into the object, so that the order "base constructor first, then the
// vtable and the cleared field" shows in the post-state). EAX = this is compared in full; the whole 0xA278-byte object block is compared afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f13e0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall MBase(void* self, void*) {
    lab::rec(0x005ECB70, self);
    lab::put32(g_self, 0, 0x65EF70u);                         // the base constructor's vtable store: must be overwritten by the derived one
    lab::put32(g_self, 0xA274, lab::ret32() | 1u);            // a non-zero value that the derived constructor must clear
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F13E0, 28, FUN_005f13e0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F13E0;
    lab::CallMocks cm;
    cm.mock(0x005ECB70, (void*)&MBase);
    cm.sites({0x005F13E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t selfBuf[0xA280];
    uint8_t* const self = selfBuf;
    g_self = self;
    lab::Scene sc;
    sc.add(self, 0xA280);
    for (int i = 0; i < 1500; ++i) {
        lab::fill(c.rng, self, 0xA280);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f13e0(self, nullptr); });
    }
}
