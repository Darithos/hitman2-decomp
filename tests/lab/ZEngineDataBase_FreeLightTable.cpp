// Differential test: ZEngineDataBase_FreeLightTable (0x0041FD80) against the original code. Lab v2: the direct calls 0x0042A210 (__thiscall, no args) and
// 0x004029D0 (__cdecl, one arg, the caller pops it) are mocked. EAX is compared on both paths; the null path returns the caller's EAX on entry
// (lab::EaxThunk).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_FreeLightTable.cpp"

namespace {
uint32_t __cdecl FreeLightTable_FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x0041FD80, 43, ZEngineDataBase_FreeLightTable) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041FD80);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0042A210, (void*)&lab::MockU32<0x0042A210>::fn);
    cm.mock(0x004029D0, (void*)&FreeLightTable_FreeMock);
    cm.sites({0x0041FD90, 0x0041FD96});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x5D1F, (i & 1) ? (c.rng.u32() | 1u) : 0u);   // unaligned field; the value is only passed on to the mocks
        if ((i & 7) == 1) lab::put32(self, 0x5D1F, 0x00000100u);        // a non-zero value with a zero low byte
        const uint32_t k = c.rng.u32();                                  // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_FreeLightTable(self, k); });
    }
}
