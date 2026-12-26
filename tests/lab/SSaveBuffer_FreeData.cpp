// Differential test: SSaveBuffer_FreeData (0x0042AAC0): `p = [this] ; if (!p) return 0 ; ecx = [this+0xC] ; 0x0042ACA0(ecx, p)` (__thiscall, one stack argument, RET 4; mocked at its site 0x0042AACA,
// the log records ECX = [this+0xC] and p). EAX = the mock's result (all of EAX) or the exact 0 of the null path, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/SSaveBuffer_FreeData.cpp"

LAB_TEST(0x0042AAC0, 16, SSaveBuffer_FreeData) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042AAC0;
    lab::CallMocks cm;
    cm.mock(0x0042ACA0, (void*)&lab::MockU32<0x0042ACA0, uint32_t>::fn);
    cm.sites({0x0042AACA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::SSaveBuffer_FreeData(self, nullptr); });
    }
}
