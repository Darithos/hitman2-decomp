// Differential test: ZTRACKLNKHM2_vf396 (0x0050CD40) against the original code. Lab v2:
//   * `this` has a mock vtable: slot 311 (+0x4DC, no args: zero about half of the time), slot 239 (+0x3BC, 1 arg: AL 0/1 with random junk in bits 8..31), slot 240 (+0x3C0, 1 arg)
//   * direct callees: 0x004DFA10 (cdecl allocator, zero about 1 time in 4) and 0x00523CE0 (thiscall, 8 stack args, RET 32): the 6th argument is a pointer into the caller's frame (the
//     original's `push ecx` slot): the mock logs the dword it finds there (must be 0), then stores one random dword (sometimes 0) through it, and returns a random value
// EAX (full) is the stored dword (or 0): compared in full. a1 == 0 is driven, e == 0 comes from slot 311, AL != 0 from slot 239.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf396.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
lab::MockVT g_vt;

uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 0x00010000u);
}
uint32_t __fastcall M523CE0(void* self, void*, uint32_t k, uint32_t th, uint32_t a1, uint32_t e, uint32_t a2, uint32_t* out, uint32_t a3, uint32_t a4) {
    lab::rec(0x00523CE0, self, k, th, a1, e, a2, a3, a4);
    lab::g_env.log.push_back(*out);
    const uint32_t v = lab::ret32();
    *out = (v & 3) == 0 ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050CD40, 181, ZTRACKLNKHM2_vf396) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050CD40;
    g_vt.set(311, (void*)&lab::MockZ<311>::fn);
    g_vt.set(239, (void*)&lab::MockBool<239, uint32_t>::fn);
    g_vt.set(240, (void*)&lab::MockU32<240, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00523CE0, (void*)&M523CE0);
    cm.sites({0x0050CD8B, 0x0050CDC1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::putp(g_self, 0, g_vt.slot);
        const uint32_t a1 = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZTRACKLNKHM2_vf396(g_self, nullptr, a1, a2, a3, a4); });
    }
}
