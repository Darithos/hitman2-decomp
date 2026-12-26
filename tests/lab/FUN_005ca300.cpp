// Differential test: FUN_005ca300 (0x005CA300) against the original code. thiscall, two stack arguments (a1 object pointer, a2 pattern), RET 8; EAX = the matching entry pointer or 0.
// 0x005B2020 (site 0x005CA33D) is a register-convention callee (ECX = string, EDX = pattern, plain RET, no stack arguments; it returns 0 for a match): mocked with a __fastcall(ecx, edx)
// that logs both and returns zero about a third of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ca300.cpp"

namespace {
uint32_t __fastcall sth_ca300_Match(uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005B2020u, nullptr, ecxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r | 1u;
}
} // namespace

LAB_TEST(0x005CA300, 106, FUN_005ca300) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005CA300;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&sth_ca300_Match);
    cm.sites({0x005CA33D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t a1[0x100];
    alignas(16) uint8_t data[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(data, sizeof data);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, data, sizeof data);
        const uint32_t e = 0x10u + 4u * c.rng.below(4);            // this[0x0C]
        lab::put32(self, 0x0C, e);
        lab::putp(a1, 0x80, data);
        const uint32_t count = c.rng.below(6);                     // table header at data + e
        lab::put32(data, e, count);
        for (uint32_t k = 0; k < 5; ++k) lab::putp(data, e + 4 + 4 * k, data + 0x80u + 4u * c.rng.below(0x20));   // entries hold ABSOLUTE pointers: (ptr + e) stays inside data
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005ca300(self, nullptr, a1, a2); });
    }
}
