// Differential test: ZItem_vf127 (0x00473480) against the original code. 0x004734A0 (thiscall, no args) and 0x0043EE40 (__cdecl, one arg) are mocked.
// EAX must be this (compared in full), the flags' bit 0 selects the second call.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf127.cpp"

namespace {
// 0x0043EE40: __cdecl, one argument (the object), caller pops
void __cdecl Free43EE40(void* obj) { lab::rec(0x0043EE40, nullptr, obj); }
} // namespace

LAB_TEST(0x00473480, 30, ZItem_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00473480;
    lab::CallMocks cm;
    cm.mock(0x004734A0, (void*)&lab::MockU32<0x004734A0>::fn);
    cm.mock(0x0043EE40, (void*)&Free43EE40);
    cm.sites({0x00473483, 0x00473490});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZItem_vf127(self, nullptr, flags); });
    }
}
