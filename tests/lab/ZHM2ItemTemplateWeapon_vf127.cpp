// Differential test: ZHM2ItemTemplateWeapon_vf127 (0x00503E40) against the original code. The base destructor thunk 0x00503E60 (__thiscall, no stack args) and the
// free routine 0x0043EE40 (__cdecl, one stack arg) are mocked; the call log shows whether the second call happens and with which argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemTemplateWeapon_vf127.cpp"

static uint32_t __cdecl ZHM2ItemTemplateWeapon_vf127_freeMock(uint32_t p) {            // __cdecl callee: the caller pops its argument
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}

LAB_TEST(0x00503E40, 30, ZHM2ItemTemplateWeapon_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00503E40;
    lab::CallMocks cm;
    cm.mock(0x00503E60, (void*)&lab::MockU32<0x00503E60>::fn);                         // __thiscall, no stack args
    cm.mock(0x0043EE40, (void*)&ZHM2ItemTemplateWeapon_vf127_freeMock);
    cm.sites({0x00503E43, 0x00503E50});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 2u, 3u, 0xFFFFFFFEu, 0xFFFFFFFFu, 0x100u, 0x101u, 0x80000000u, 0x80000001u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = (i % 3 == 0) ? special[c.rng.below(sizeof special / sizeof special[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::impl::ZHM2ItemTemplateWeapon_vf127(self, nullptr, flags))); });   // EAX = this
    }
}
