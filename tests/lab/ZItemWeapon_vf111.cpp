// Differential test: ZItemWeapon_vf111 (0x00475D40) against the original code. 0x004735B0 is mocked (tests/lab/callmock.h); slot 115 is a mock on the SOURCE object
// whose result has random upper bits and an AL that is zero about a third of the time (any non-zero AL counts as "yes"). The full EAX is the vf115 result on both paths.
// The mock also sometimes rewrites src+0x92, which the original reads only after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf111.cpp"

namespace {

uint8_t* g_src = nullptr;

uint32_t __fastcall Slot115(void* self, void*, uint32_t key) {
    lab::rec(115, self, key);
    uint32_t r = lab::ret32();
    if (((r >> 8) & 3) == 0) r &= 0xFFFFFF00u;                                // AL = 0 about 1/4 of the time (plus 1/256 by chance)
    if ((r >> 16) & 1) lab::put32(g_src, 0x92, lab::ret32());
    return r;
}

} // namespace

LAB_TEST(0x00475D40, 50, ZItemWeapon_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00475D40;
    lab::MockVT vt;
    vt.set(115, (void*)&Slot115);
    lab::CallMocks cm;
    cm.mock(0x004735B0, (void*)&lab::MockU32<0x004735B0, uint32_t>::fn);
    cm.sites({0x00475D49});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t src[0xC0];
    g_src = src;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(src, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZItemWeapon_vf111(self, nullptr, src); });
    }
}
