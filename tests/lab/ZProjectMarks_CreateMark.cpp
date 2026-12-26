// Differential test: ZProjectMarks_CreateMark (0x0044C260) against the original code. The only call, 0x0044C2A0 (__thiscall, RET 0x14, five stack arguments: a1, a2, a3, a3, buf), is mocked at
// 0x0044C28E by a mock that logs ECX and the four value arguments, logs the CONTENTS of the 16-byte scratch buffer it is given (the pointer itself is a stack address and differs between the
// runs), then overwrites all 16 bytes with scripted data (the callee may write the whole frame region, R2) and returns a random EAX. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZProjectMarks_CreateMark.cpp"

namespace {
uint32_t __fastcall M44C2A0(void* self, void*, uint32_t a, uint32_t b, uint32_t c3, uint32_t d, uint32_t* buf) {
    lab::rec(0x0044C2A0, self, a, b, c3, d);
    for (int i = 0; i < 4; ++i) lab::g_env.log.push_back(buf[i]);
    for (int i = 0; i < 4; ++i) buf[i] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044C260, 57, ZProjectMarks_CreateMark) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044C260;
    lab::CallMocks cm;
    cm.mock(0x0044C2A0, (void*)&M44C2A0);
    cm.sites({0x0044C28E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZProjectMarks_CreateMark(self, nullptr, a1, a2, a3, a4); });
    }
}
