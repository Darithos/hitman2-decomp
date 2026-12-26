// Differential test: ZROOM_vf127 (0x0044E3D0) against the original code. Both calls are mocked: the destructor body 0x0044E3F0 (__thiscall, no stack args) and the
// free routine 0x0043EE40 (__cdecl, one stack arg that the CALLER pops: a mismatch in the argument count or in the cleanup would corrupt the stack). The flag argument is
// a full dword in the lab (the original tests only bit 0 of the byte at esp+8), so all other bits are randomised. EAX must be `this` on both paths.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf127.cpp"

namespace {
uint32_t __cdecl Mock43EE40(uint32_t a) {
    lab::rec(0x0043EE40, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044E3D0, 30, ZROOM_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044E3D0;
    lab::CallMocks cm;
    cm.mock(0x0044E3F0, (void*)&lab::MockU32<0x0044E3F0>::fn);
    cm.mock(0x0043EE40, (void*)&Mock43EE40);
    cm.sites({0x0044E3D3, 0x0044E3E0});                                               // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        if (i % 3 == 0) flags = (flags & ~1u);                                        // delete flag clear
        else if (i % 3 == 1) flags |= 1u;                                             // delete flag set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZROOM_vf127(self, nullptr, flags); });
    }
}
