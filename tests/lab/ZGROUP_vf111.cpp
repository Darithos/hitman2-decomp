// Differential test: ZGROUP_vf111 (0x0043F960) against the original code: copies src->0x3C/0x40/0x38, keeps only bit 0x800 of this->0x30 and merges src->0x30 without that bit
// (the intermediate store to this->0x30 is observable when src == this: the cases include that alias), then `jmp 0x0043C870` (TAIL CALL, ECX = this, the src argument
// re-stored unchanged). The jmp site is rewired to a mock of the callee (__thiscall, 1 stack argument, RET 4) that logs this, src and the fields the stores must already have
// written when the call happens; its random full EAX must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf111.cpp"

namespace {
uint32_t __fastcall M43C870(void* self, void*, void* src) {
    lab::rec(0x0043C870, self, src);
    for (int off : {0x30, 0x38, 0x3C, 0x40}) lab::g_env.log.push_back(lab::get32(self, off));       // the stores precede the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043F960, 59, ZGROUP_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043F960;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&M43C870);
    cm.sites({0x0043F996});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t other[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        const uint32_t m = c.rng.below(6);
        if (m == 0) { lab::put32(self, 0x30, 0x800); lab::put32(other, 0x30, 0xFFFFFFFFu); }
        else if (m == 1) { lab::put32(self, 0x30, 0xFFFFF7FFu); lab::put32(other, 0x30, 0x800); }
        else if (m == 2) { lab::put32(self, 0x30, 0); lab::put32(other, 0x30, 0); }
        void* const src = (c.rng.below(5) == 0) ? (void*)self : (void*)other;           // src == this: the second read of src->0x30 sees the intermediate store
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZGROUP_vf111(self, nullptr, src); });
    }
}
