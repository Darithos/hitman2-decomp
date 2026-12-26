// Differential test: ZGateLightOmni_vf127 (0x00443E10) against the original code. Lab v2: both direct calls are mocked: 0x00443E30 (__thiscall, no stack args, plain RET; in the exe a
// stub `mov [ecx],0x642CF0 ; jmp 0x00443630`) and 0x0043EE40 (__cdecl, one stack arg, the caller pops it). Neither result may reach EAX: the original returns `this` (the full 32 bits are
// compared). Only bit 0 of the low byte of the flags argument matters (`test byte ptr [esp+8],1`); the other bits and bytes are random, and bit 0 of the other bytes is set explicitly.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightOmni_vf127.cpp"

namespace {
uint32_t __fastcall ZGateLightOmni_vf127_MockDtorBody(void* self, void*) {
    lab::rec(0x00443E30, self);
    lab::put32(self, 0, lab::ret32());                                                // like the real one: writes the vtable pointer of the object
    return lab::ret32();
}
uint32_t __cdecl ZGateLightOmni_vf127_MockFree(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00443E10, 30, ZGateLightOmni_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00443E10;
    lab::CallMocks cm;
    cm.mock(0x00443E30, (void*)&ZGateLightOmni_vf127_MockDtorBody);
    cm.mock(0x0043EE40, (void*)&ZGateLightOmni_vf127_MockFree);
    cm.sites({0x00443E13, 0x00443E20});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    static const uint32_t special[] = {0u, 1u, 2u, 0x100u, 0x101u, 0xFFFFFF00u, 0xFFFFFFFFu, 0x80000001u, 0xFEu, 0xFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t flags = (i % 4 == 0) ? special[(i / 4) % (sizeof special / sizeof special[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZGateLightOmni_vf127(self, nullptr, flags); });
    }
}
