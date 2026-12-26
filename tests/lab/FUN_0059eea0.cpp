// Differential test: FUN_0059eea0 (0x0059EEA0) against the original code. __thiscall, 2 stack arguments (vector pointer, a2), RET 8; EAX = the last imul result in full.
// The helper 0x0059FA30 (thiscall, RET 8: out pointer, a2) is mocked with its own mock: it logs ECX (this passes through) and a2 and fills the 12-byte local with three NON-ZERO steps
// (a zero step would fault in the original too). The out pointer is a stack address and is not logged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059eea0.cpp"

namespace {
uint32_t __fastcall srh_eea0_Mock(void* self, void* /*edx*/, uint32_t* out, uint32_t a2) {
    lab::rec(0x0059FA30, self, a2);
    static const int32_t pick[] = {1, 2, 3, 5, 7, 16, 64, -1, -3, -16, 100, 1000, 0x7FFFFFFF, 65536, 65535, 32768};
    for (int k = 0; k < 3; ++k) {
        const uint32_t r = lab::ret32();
        int32_t v = (r & 8) ? pick[(r >> 4) % (sizeof pick / sizeof pick[0])] : static_cast<int32_t>(r >> 12) % 3000;
        if (v == 0) v = 4;
        out[k] = static_cast<uint32_t>(v);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059EEA0, 82, FUN_0059eea0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0059EEA0;
    lab::CallMocks cm;
    cm.mock(0x0059FA30, (void*)&srh_eea0_Mock);
    cm.sites({0x0059EEAE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t vec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(vec, sizeof vec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, vec, sizeof vec);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, vec, a2); }, [&] { return h2::impl::FUN_0059eea0(self, nullptr, vec, a2); });
    }
}
