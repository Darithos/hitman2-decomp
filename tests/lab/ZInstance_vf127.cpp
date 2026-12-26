// Differential test: ZInstance_vf127 (0x00442310, scalar deleting destructor) against the original code. Two direct calls are mocked: 0x00442330 (__thiscall, no stack args; its real code
// sets the vtable and tail-jumps to the ZGROUP destructor) and 0x0043EE40 (__cdecl, one stack arg = the allocator's free). Both sides log `this`/the argument and must make the same calls in
// the same order; only bit 0 of the flag byte decides whether the free happens; EAX must be `this` whatever the callees return.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_vf127.cpp"

namespace {
uint32_t __cdecl Mock_Free(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00442310, 30, ZInstance_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00442310;
    lab::CallMocks cm;
    cm.mock(0x00442330, (void*)&lab::MockU32<0x00442330>::fn);
    cm.mock(0x0043EE40, (void*)&Mock_Free);
    cm.sites({0x00442313, 0x00442320});                                              // the two calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 2u, 0x100u, 0x101u, 0xFFFFFF00u, 0xFFFFFFFFu, 0xFEu, 0xFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        // bit 0 of the LOW BYTE decides; the upper 24 bits of the argument must not matter
        const uint32_t flags = (i & 1) ? special[(i >> 1) % (sizeof special / sizeof special[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZInstance_vf127(self, nullptr, flags); });
    }
}
