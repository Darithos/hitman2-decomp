// Differential test: ZHITMAN2_vf380 (0x00521230) against the original code. Mocked: 0x0045F5E0 (thiscall, no args), the allocator 0x004DFA10 (cdecl, 1 arg; 0 about half of the time),
// the three constructors 0x0052B900 / 0x0052BA90 / 0x0052C220 (thiscall, 2 stack args, RET 8, random results: they are stored into the object), virtual slot 379 (this, 1 arg) and slot 386
// (this, 1 arg, random result: it is stored three times and the last one is returned). The object block covers every offset the function writes (up to +0x125E). The MSVC 6 exception
// frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf380.cpp"

namespace {
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00521230, 301, ZHITMAN2_vf380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00521230;
    lab::CallMocks cm;
    cm.mock(0x0045F5E0, (void*)&lab::MockU32<0x0045F5E0>::fn);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x0052B900, (void*)&lab::MockU32<0x0052B900, uint32_t, uint32_t>::fn);
    cm.mock(0x0052BA90, (void*)&lab::MockU32<0x0052BA90, uint32_t, uint32_t>::fn);
    cm.mock(0x0052C220, (void*)&lab::MockU32<0x0052C220, uint32_t, uint32_t>::fn);
    cm.sites({0x00521249, 0x00521250, 0x0052126D, 0x00521294, 0x005212B1, 0x005212D8, 0x005212F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(379, (void*)&lab::MockU32<379, uint32_t>::fn);
    vt.set(386, (void*)&lab::MockU32<386, uint32_t>::fn);
    alignas(16) uint8_t obj[2][0x1280];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf380(self, nullptr); });
    }
}
