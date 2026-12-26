// Differential test: ZSlider_vf127 (0x004C2FC0) against the original code. Lab v2: both direct calls are mocked: 0x004C2FE0 (__thiscall, no stack args, plain RET; the destructor body)
// and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits are compared). Only bit 0 of the flags
// argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {
    lab::rec(0x004C2FE0, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C2FC0, 30, ZSlider_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C2FC0;
    lab::CallMocks cm;
    cm.mock(0x004C2FE0, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x004C2FC3, 0x004C2FD0});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::ZSlider_vf127(self, nullptr, flags); });
    }
}
