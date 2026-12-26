// Differential test: ZGateLightSquareSpotMaster_vf127 (0x004444D0) against the original code. Lab v2: both direct calls are mocked: 0x004444F0 (__thiscall, no stack args, plain RET; the
// real one is an SEH-protected destructor body) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full
// 32 bits are compared). Only bit 0 of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightSquareSpotMaster_vf127.cpp"

namespace {
uint32_t __fastcall MockDtorBody(void* self, void*) {
    lab::rec(0x004444F0, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004444D0, 30, ZGateLightSquareSpotMaster_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004444D0;
    lab::CallMocks cm;
    cm.mock(0x004444F0, (void*)&MockDtorBody);
    cm.mock(0x0043EE40, (void*)&MockFree);
    cm.sites({0x004444D3, 0x004444E0});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[0x50];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        uint8_t* const self = buf + (i & 15);                                         // `this` at every low-nibble value: the returned pointer is compared bit for bit
        lab::fill(c.rng, buf, sizeof buf);
        uint32_t flags = c.rng.u32();
        if (i % 7 == 0) flags &= ~1u;                                                 // bit 0 clear with random other bits (incl. bit 1)
        if (i % 7 == 1) flags |= 1u;                                                  // bit 0 set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZGateLightSquareSpotMaster_vf127(self, nullptr, flags); });
    }
}
