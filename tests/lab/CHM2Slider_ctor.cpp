// Differential test: CHM2Slider_ctor (0x00534440) against the original code. Lab v2: the base constructor 0x004C2EF0 (__thiscall, RET 12 = 3 stack dwords)
// is mocked; it logs `this`, the three arguments (order and values) and the dwords the constructor stores (+0x00 and the UNALIGNED +0xE9) as they are AT the call,
// then scribbles over them (and over the byte at +0xE8 / +0xED that border the unaligned dword), so the log shows that no store comes BEFORE the call and the
// post-state that the stores come AFTER it, are exactly 4 bytes wide at +0xE9, and nothing else is written.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_ctor.cpp"

namespace {
uint32_t __fastcall CHM2Slider_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004C2EF0, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x00));                  // the fields as they are AT the call (no store before it)
    lab::g_env.log.push_back(lab::get32(self, 0xE9));
    lab::put32(self, 0x00, lab::ret32());                              // the real base constructor writes its own vtable and the fields around +0xE8
    lab::put32(self, 0xE9, lab::ret32());
    static_cast<uint8_t*>(self)[0xE8] = static_cast<uint8_t>(lab::ret32());
    static_cast<uint8_t*>(self)[0xED] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();                                               // ignored by the original (it returns `this`)
}
}

LAB_TEST(0x00534440, 57, CHM2Slider_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x00534440;
    lab::CallMocks cm;
    cm.mock(0x004C2EF0, (void*)&CHM2Slider_ctor_BaseMock);
    cm.sites({0x00534454});                                            // the `call 0x004c2ef0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];                                 // two different `this` objects (the class is 0xFD bytes): EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::CHM2Slider_ctor(self, nullptr, a1, a2, a3); });
    }
}
