// Differential test: ZItemTemplateAmmo_vf127 (0x004785E0) against the original code. Both direct callees are mocked (tests/lab/callmock.h):
//   0x00478600  __thiscall, no stack args (result ignored by the original; the mock leaves EAX undefined on purpose: the original's `mov eax,esi` must win)
//   0x0043EE40  __cdecl, 1 stack arg (the caller pops it; result ignored; the mock returns junk)
// EAX must be `this` on both paths (flag bit 0 set / clear), compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf127.cpp"

namespace {
uint32_t __cdecl ZItemTemplateAmmo_vf127_M43EE40(uint32_t a) {
    lab::rec(0x0043EE40, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004785E0, 30, ZItemTemplateAmmo_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                  // compare the raw EAX of the original with ours (the pointer, as a full 32-bit value)
    const Fn original = (Fn)0x004785E0;
    lab::CallMocks cm;
    cm.mock(0x00478600, (void*)&lab::MockVoid<0x00478600>::fn);
    cm.mock(0x0043EE40, (void*)&ZItemTemplateAmmo_vf127_M43EE40);
    cm.sites({0x004785E3, 0x004785F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        switch (i & 7) {                                                 // both outcomes of the bit-0 test, and values with other bits set
            case 0: flags = 1; break;
            case 1: flags = 0; break;
            case 2: flags = 0x100; break;
            case 3: flags = 0xFFFFFFFE; break;
            case 4: flags = 0xFFFFFFFF; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZItemTemplateAmmo_vf127(self, nullptr, flags); });
    }
}
