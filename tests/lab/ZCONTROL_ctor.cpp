// Differential test: ZCONTROL_ctor (0x004BEF40) against the original code. Lab v2: the base constructor 0x004B9010 (__thiscall, RET 12 = 3 stack dwords)
// is mocked. It logs `this`, the three arguments (order and values) and the WHOLE object as it is at the call (so no store may come before the call), then
// scribbles over the whole object (the real base constructor writes the vtable and many fields), so the post-state shows that every store comes AFTER the
// call, that untouched bytes (0x78..0x84, 0x89, 0x8A, 0xA4..) stay as the mock left them and that the byte stores (0x88, 0x8B) are really single bytes.
// EAX (full 32 bits) must be `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_ctor.cpp"

namespace {
const uint32_t kObjSize = 0xB0;
uint32_t __fastcall ZCONTROL_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004B9010, self, a1, a2, a3);
    for (uint32_t off = 0; off < kObjSize; off += 4) lab::g_env.log.push_back(lab::get32(self, off));   // the object AS IT IS at the call
    for (uint32_t off = 0; off < kObjSize; off += 4) lab::put32(self, off, lab::ret32());              // scribble over everything
    return lab::ret32();                                                                              // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x004BEF40, 130, ZCONTROL_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x004BEF40;
    lab::CallMocks cm;
    cm.mock(0x004B9010, (void*)&ZCONTROL_ctor_BaseMock);
    cm.sites({0x004BEF54});                                                   // the `call 0x004b9010` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][kObjSize + 0x10];                              // two different `this` objects (+ slack after the end): EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return h2::impl::ZCONTROL_ctor(self, nullptr, a1, a2, a3); });
    }
}
