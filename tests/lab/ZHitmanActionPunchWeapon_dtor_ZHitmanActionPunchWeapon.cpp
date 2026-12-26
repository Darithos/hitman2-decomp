// Differential test: ZHitmanActionPunchWeapon_dtor_ZHitmanActionPunchWeapon (0x00521F40, scalar deleting destructor, RET 4) against the original code. The destructor body 0x00526B80 (__thiscall, no stack argument, plain RET, reads ECX first)
// is mocked and logs ECX; operator delete 0x004029D0 (__cdecl, one stack argument, plain RET, reads no ECX) is mocked by a __cdecl mock that logs the pointer. The flag's bit 0 is driven both
// ways (random upper bits); EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHitmanActionPunchWeapon_dtor_ZHitmanActionPunchWeapon.cpp"

namespace {
void __cdecl M4029D0(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00521F40, 30, ZHitmanActionPunchWeapon_dtor_ZHitmanActionPunchWeapon) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00521F40;
    lab::CallMocks cm;
    cm.mock(0x00526B80, (void*)&lab::MockU32<0x00526B80>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x00521F43, 0x00521F50});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHitmanActionPunchWeapon_dtor_ZHitmanActionPunchWeapon(self, nullptr, flags); });
    }
}
