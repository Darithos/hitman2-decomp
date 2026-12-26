// Differential test: SSaveBuffer_AddData (0x0042AAD0, __thiscall(a, b), RET 8) against the original code. Mocked callees: 0x0042AC70 (__thiscall on [this+0xC], RET 4, returns a random
// chunk pointer), 0x0042C120 (TRUE register convention: ECX = chunk, EDX = [this+0xC]; the mock logs both), 0x0042AB20 (__thiscall on [this], RET 12: three stack arguments). The chunk
// pointer [this] is zero half of the time (chunk creation path). The high-water mark [this+4] is set one below / equal / one above / random relative to the new size. EAX = the new [this+8].
#include "lab.h"
#include "callmock.h"
#include "../../src/game/SSaveBuffer_AddData.cpp"

namespace {
uint32_t __fastcall TSsbReg(void* ecx, uint32_t edx) {
    lab::rec(0x0042C120, ecx, edx);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042AAD0, 80, SSaveBuffer_AddData) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042AAD0;
    lab::CallMocks cm;
    cm.mock(0x0042AC70, (void*)&lab::MockU32<0x0042AC70, uint32_t>::fn);
    cm.mock(0x0042C120, (void*)&TSsbReg);
    cm.mock(0x0042AB20, (void*)&lab::MockU32<0x0042AB20, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0042AAE0, 0x0042AAEC, 0x0042AB02});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self, 0, 0u);
        const uint32_t cur = (c.rng.below(4) == 0) ? 0xFFFFFFF0u + c.rng.below(16) : c.rng.u32();
        const uint32_t b = (c.rng.below(4) == 0) ? c.rng.below(32) : c.rng.u32();
        const uint32_t n = cur + b;
        lab::put32(self, 8, cur);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 4, n - 1u); break;
            case 1: lab::put32(self, 4, n); break;
            case 2: lab::put32(self, 4, n + 1u); break;
            default: break;
        }
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::SSaveBuffer_AddData(self, nullptr, a, b); });
    }
}
