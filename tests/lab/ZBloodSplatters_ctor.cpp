// Differential test: ZBloodSplatters_ctor (0x0044D6F0) against the original code. The base constructor 0x0044BFB0 (__thiscall, 3 stack args, call site 0x0044D705) is mocked: it logs
// ECX + the three arguments and scribbles random bytes over the base-class part of the object (0x00..0x5F, which the real one writes), so the original's stores that overwrite
// those fields are observable. The whole 0x3A0-byte object is pre-filled with random bytes (the zeroed ranges and the unwritten gaps must come out identical). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSplatters_ctor.cpp"

namespace {
uint32_t __fastcall BaseCtor(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0044BFB0u, self, a, b, d);
    for (int i = 0; i < 0x60; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();                                     // the original ignores it (mov eax,esi at the end)
}
}

LAB_TEST(0x0044D6F0, 140, ZBloodSplatters_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044D6F0;
    lab::CallMocks cm;
    cm.mock(0x0044BFB0, (void*)&BaseCtor);
    cm.sites({0x0044D705});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x3A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZBloodSplatters_ctor(self, nullptr, a, b, d); });
    }
}
