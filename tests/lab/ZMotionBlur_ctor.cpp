// Differential test: ZMotionBlur_ctor (0x0042EDC0) against the original code. Lab v2: the one direct call 0x00455100 (ZSTDOBJ_ctor, __thiscall, three stack args, RET 12) is mocked: it logs
// `this` and the three arguments (so the argument ORDER is checked: the original pushes a3, a2, a1 and the callee sees a1 first) and floods the whole object with a scripted byte pattern plus
// random dwords at the offsets the constructor writes afterwards (+0x00, +0x18, +0x1C.., +0x98.., +0x46C), so every store of the constructor must override the mock's content in the right
// order. The object block is 0x4A0 bytes (the constructor writes up to +0x470) and all of it is compared after each run, so a store at a wrong offset / stride shows up. The original
// returns `this` in EAX (`mov eax,esi`, the base ctor result is ignored); all 32 bits are compared. The slot-pointer table holds addresses derived from the object address; both runs use the
// same block, so they are comparable.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMotionBlur_ctor.cpp"

namespace {
uint32_t __fastcall Blur_BaseCtor(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    memset(self, static_cast<int>(lab::ret32() & 0xFF), 0x4A0);      // the real ctor only writes the vtable of the base, but a mock must be allowed to touch everything
    static const uint32_t offs[] = {0x00, 0x18, 0x1C, 0x20, 0x58, 0x5C, 0x98, 0x99, 0xD9, 0x467, 0x46C, 0x470};
    for (uint32_t o : offs) lab::put32(self, o, lab::ret32());
    return lab::ret32();                                              // random: must not reach EAX
}
} // namespace

LAB_TEST(0x0042EDC0, 101, ZMotionBlur_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042EDC0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&Blur_BaseCtor);
    cm.sites({0x0042EDD4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[0x4B0];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 3000; ++i) {
        uint8_t* const self = buf + (i & 15);                         // `this` at every low-nibble value: the slot-pointer table (this + 0x5C + 0x41*i) is compared bit for bit
        lab::fill(c.rng, buf, 0x40);                                  // the rest is overwritten by the mock; the first bytes vary the pre-state anyway
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZMotionBlur_ctor(self, nullptr, a1, a2, a3); });
    }
}
