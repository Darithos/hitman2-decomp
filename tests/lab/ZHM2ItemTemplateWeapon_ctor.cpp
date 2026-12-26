// Differential test: ZHM2ItemTemplateWeapon_ctor (0x00503E00) against the original code. The base constructor 0x00474C60 is mocked: it logs (this, a1, a2, a3) and
// scribbles over the first dwords of the object (including +0), so the post-state shows that the vtable is stored AFTER the base call.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemTemplateWeapon_ctor.cpp"

static uint32_t __fastcall ZHM2ItemTemplateWeapon_ctor_baseMock(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {   // __thiscall callee, RET 12
    lab::rec(0x00474C60, self, a1, a2, a3);
    for (unsigned off = 0; off < 0x20; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();
}

LAB_TEST(0x00503E00, 37, ZHM2ItemTemplateWeapon_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00503E00;
    lab::CallMocks cm;
    cm.mock(0x00474C60, (void*)&ZHM2ItemTemplateWeapon_ctor_baseMock);
    cm.sites({0x00503E14});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::impl::ZHM2ItemTemplateWeapon_ctor(self, nullptr, a1, a2, a3))); });   // EAX = this
    }
}
