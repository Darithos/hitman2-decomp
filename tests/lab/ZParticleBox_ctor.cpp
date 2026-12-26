// Differential test: ZParticleBox_ctor (0x0044A040) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, 3 stack args, RET 12) is mocked; the
// mock logs this + the three arguments (in the order the callee sees them) and overwrites the WHOLE object with scripted bytes, so the order (base call first, then
// the field stores) and the exact set of bytes the constructor itself writes show up in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleBox_ctor.cpp"

namespace {
uint32_t __fastcall ZParticleBox_ctor_M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x00455100, self, a, b, c3);
    for (size_t k = 0; k < 0x80; ++k) static_cast<uint8_t*>(self)[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();                                                              // random full EAX: the original ignores it (mov eax, esi follows)
}
} // namespace

LAB_TEST(0x0044A040, 91, ZParticleBox_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);           // RET 12; EAX = this
    const Fn original = (Fn)0x0044A040;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&ZParticleBox_ctor_M455100);
    cm.sites({0x0044A054});                                                           // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];                                                 // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();         // three distinct values: the argument order is checked through the mock log
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return h2::impl::ZParticleBox_ctor(self, nullptr, a1, a2, a3); });
    }
}
