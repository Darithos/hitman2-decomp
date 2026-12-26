// Differential test: ZBloodSpray_ctor (0x0042DE70) against the original code. Lab v2: the base constructor 0x0042CEE0 (__thiscall, RET 12 = 3 stack dwords) is mocked. It logs `this`, the
// three arguments (order and values) and every dword the constructor stores, as they are AT the call, then scribbles over the first 0xA0 bytes of the object, so the log shows that no
// store comes BEFORE the call and the post-state shows that the stores come AFTER it (only the dwords +0x00, +0x24, +0x38/+0x3C, +0x58/+0x5C, +0x78/+0x7C, +0x98/+0x9C are replaced by
// constants, everything else keeps the scribbled value). The full EAX (= this) is compared on two different objects.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSpray_ctor.cpp"

namespace {
uint32_t __fastcall BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0042CEE0, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x00));                      // the fields as they are AT the call (no store before it)
    lab::g_env.log.push_back(lab::get32(self, 0x24));
    for (unsigned off = 0x38; off < 0xA0; off += 0x20) {
        lab::g_env.log.push_back(lab::get32(self, off));
        lab::g_env.log.push_back(lab::get32(self, off + 4));
    }
    for (unsigned off = 0; off < 0xA0; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();                                                   // ignored by the original (it returns `this`)
}
} // namespace

LAB_TEST(0x0042DE70, 61, ZBloodSpray_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x0042DE70;
    lab::CallMocks cm;
    cm.mock(0x0042CEE0, (void*)&BaseMock);
    cm.sites({0x0042DE84});                                                // the `call 0x0042cee0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0xC0];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZBloodSpray_ctor(self, nullptr, a1, a2, a3); });
    }
}
