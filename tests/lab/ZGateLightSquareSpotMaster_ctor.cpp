// Differential test: ZGateLightSquareSpotMaster_ctor (0x00444450) against the original code. Mocked: the base constructor 0x00443260 (thiscall, 3 stack args, RET 12; it overwrites the WHOLE 0x20-byte
// object with scripted dwords so the exact set of dwords the constructor itself writes shows up in the post-state and the store order matters), the allocator 0x004DFA10
// (cdecl, 1 arg; 0 about half of the time) and 0x005ADE50 (thiscall, 2 args, random result: it is stored at this+0x1C). EAX = this (two objects: EAX must follow ECX).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGateLightSquareSpotMaster_ctor.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00443260, self, a, b, c);
    for (size_t k = 0; k < 0x20; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x00444450, 126, ZGateLightSquareSpotMaster_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00444450;
    lab::CallMocks cm;
    cm.mock(0x00443260, (void*)&MockBase);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x0044447E, 0x00444493, 0x004444AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x30];                                      // 0x20-byte object + guard bytes nobody may touch
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZGateLightSquareSpotMaster_ctor(self, nullptr, a0, a1, a2); });
    }
}
