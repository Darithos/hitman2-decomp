// Differential test: ZENVIRONMENT_vf005 (0x004432C0) against the original code. The callee 0x00442AE0 (__thiscall, one stack arg, ECX passed through) is mocked.
// The original only rewrites AL (`test al,al; setnz al`), so EAX bits 8..31 are the callee's: the mock returns random upper bytes and AL = 0 / 1 / other non-zero,
// and the FULL EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZENVIRONMENT_vf005.cpp"

namespace {
uint32_t __fastcall Mock442AE0(void* self, void* /*edx*/, uint32_t arg) {
    lab::rec(0x00442AE0, self, arg);
    const uint32_t r = lab::ret32();
    switch ((r >> 3) & 3) {
        case 0: return r & 0xFFFFFF00u;            // AL = 0, upper bytes random
        case 1: return (r & 0xFFFFFF00u) | 1u;
        case 2: return (r & 0xFFFFFF00u) | (r & 0xFFu) | 0x80u;   // AL non-zero, not 1
        default: return 0u;                        // plain 0
    }
}
} // namespace

LAB_TEST(0x004432C0, 18, ZENVIRONMENT_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004432C0;
    lab::CallMocks cm;
    cm.mock(0x00442AE0, (void*)&Mock442AE0);
    cm.sites({0x004432C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZENVIRONMENT_vf005(self, nullptr, arg); });
    }
}
