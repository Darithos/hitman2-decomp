// Differential test: ZItemTemplateWeapon_vf127 (0x00474F60) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
// 0x00474F80 (thiscall, destructor body) and 0x0043EE40 (cdecl, free). EAX must be `this`; the flags argument gets random upper bits (only bit 0 counts).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf127.cpp"

namespace {
void __cdecl M43EE40(void* p) { lab::rec(0x0043EE40, nullptr, p); }
}

LAB_TEST(0x00474F60, 30, ZItemTemplateWeapon_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00474F60;
    lab::CallMocks cm;
    cm.mock(0x00474F80, (void*)&lab::MockVoid<0x00474F80>::fn);
    cm.mock(0x0043EE40, (void*)&M43EE40);
    cm.sites({0x00474F63, 0x00474F70});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZItemTemplateWeapon_vf127(self, nullptr, flags); });
    }
}
