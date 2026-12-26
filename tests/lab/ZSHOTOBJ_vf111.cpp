// Differential test: ZSHOTOBJ_vf111 (0x004864C0): if dword[ dword[a+0xC] + 0x23 ] == 0x200017 copy dwords +0x18/+0x1C from a into this; tail call (E9 site 0x004864E0) to 0x0043C870(this, a).
//   0x0043C870  __thiscall, one stack argument, overwrites EAX first (`mov eax,[ecx]`): MockU32 (random full EAX).
//   a, a's +0xC object and this are separate mock blocks (a == this in one case in eight).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHOTOBJ_vf111.cpp"

LAB_TEST(0x004864C0, 37, ZSHOTOBJ_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004864C0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, uint32_t>::fn);
    cm.sites({0x004864E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], src[0x40], typ[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(typ, sizeof typ);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, typ, sizeof typ);
        lab::putp(src, 0xC, typ);
        lab::put32(typ, 0x23, c.rng.coin() ? 0x200017u : (c.rng.coin() ? 0x200016u : c.rng.u32()));
        uint8_t* a = src;
        if (c.rng.below(8) == 0) { a = self; lab::putp(self, 0xC, typ); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSHOTOBJ_vf111(self, nullptr, a); });
    }
}
