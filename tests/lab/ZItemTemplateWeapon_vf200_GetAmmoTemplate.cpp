// Differential test: ZItemTemplateWeapon_vf200_GetAmmoTemplate (0x00475650).
//   * the table object at this+0xBC has a mock vtable: slot 12 (__thiscall, 1 stack arg, RET 4) returns a random full EAX (MockU32);
//   * g_pSysInterface (0x006A8C64) is the ready-made SysIf fixture (the engine object sits at sys+0x98);
//   * the tail jump `jmp 0x00424330` (site 0x0047566F) is mocked with a __thiscall RET 4 mock that logs ECX (= the engine object) and its argument (= the vcall RESULT, not the caller's index)
//     and returns a random full EAX, which both sides must return unchanged.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf200_GetAmmoTemplate.cpp"

LAB_TEST(0x00475650, 36, ZItemTemplateWeapon_vf200_GetAmmoTemplate) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00475650;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0047566F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtTab;
    vtTab.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t tab[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        sys.fill(c.rng);
        lab::putp(tab, 0, vtTab.slot);
        lab::putp(self, 0xBC, tab);
        const uint32_t index = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::ZItemTemplateWeapon_vf200_GetAmmoTemplate(self, nullptr, index); });
    }
}
