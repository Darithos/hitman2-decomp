// Differential test: ZLoadGame_FreeAll (0x0042B7E0) against the original code. Lab v2: the direct call 0x004029D0 (__cdecl, one stack arg, the caller pops it) is mocked.
// EAX is compared in full on both paths: the callee's result when it was called, else the (zero) pointer the original loaded.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZLoadGame_FreeAll.cpp"

namespace {
const uint8_t* g_self = nullptr;                              // the load object: the mock logs its +0xC (the original stores 0 there only AFTER the call)
uint32_t __cdecl FreeMock(uint32_t p) {                       // plain RET: the original does `add esp, 4` itself
    lab::rec(0x004029D0, nullptr, p, lab::get32(g_self, 0xC));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042B7E0, 28, ZLoadGame_FreeAll) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042B7E0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.sites({0x0042B7EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x10, 0);         // no buffer: no call, EAX = 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLoadGame_FreeAll(self, nullptr); });
    }
    g_self = nullptr;
}
