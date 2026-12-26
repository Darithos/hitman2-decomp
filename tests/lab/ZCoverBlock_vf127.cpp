// Differential test: ZCoverBlock_vf127 (0x0050F370) against the original code. Lab v2: both direct calls are mocked: 0x0050F390 (__thiscall, no stack args, plain RET; in the exe a
// 5-byte `jmp 0x0050E8B0` stub) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits are
// compared). Only bit 0 of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCoverBlock_vf127.cpp"

namespace {
uint32_t __fastcall CoverBlock_MockDtorBody(void* self, void*) {
    lab::rec(0x0050F390, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl CoverBlock_MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050F370, 30, ZCoverBlock_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050F370;
    lab::CallMocks cm;
    cm.mock(0x0050F390, (void*)&CoverBlock_MockDtorBody);
    cm.mock(0x0043EE40, (void*)&CoverBlock_MockFree);
    cm.sites({0x0050F373, 0x0050F380});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x40];                                                // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZCoverBlock_vf127(self, nullptr, flags); });
    }
}
