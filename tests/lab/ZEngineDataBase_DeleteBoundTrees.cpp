// Differential test: ZEngineDataBase_DeleteBoundTrees (0x00420070) against the original code. Lab v2: the direct call 0x004029D0 (__cdecl, one arg, the
// caller pops it) is mocked. EAX is the free result when the buffer pointer is non-zero, else 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_DeleteBoundTrees.cpp"

namespace {
uint32_t __cdecl DeleteBoundTrees_FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00420070, 44, ZEngineDataBase_DeleteBoundTrees) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00420070;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&DeleteBoundTrees_FreeMock);
    cm.sites({0x0042007E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0xAE8, (i & 1) ? (c.rng.u32() | 1u) : 0u);   // never dereferenced: the mocked free only logs it
        if ((i & 7) == 1) lab::put32(self, 0xAE8, 0x00000100u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_DeleteBoundTrees(self, nullptr); });
    }
}
