// Differential test: ZSlider_vf180 (0x004C3750) against the original code. Mocks:
//   0x004BF930  ZCONTROL base, __thiscall(this, arg), RET 4, random EAX (ignored)
//   0x00429240  list-node check, __thiscall(ECX = node), no stack args: returns 0 for a null node, otherwise 0 about 1/3 of the time and a random non-zero dword else (the loop ends on 0)
//   child slot 115 ([eax+0x1CC], 1 stack arg = the flag mask): AL = 0/1 with RANDOM junk in bits 8..31 (the original tests only AL)
//   child slot 180 ([edx+0x2D0], 1 stack arg = the forwarded argument): random EAX (ignored)
// The list is 0..6 linked nodes (+0x54 child object, +0x60 next node). EAX must be exactly 0 on every path (compared in all 32 bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf180.cpp"

namespace {
uint32_t __fastcall M429240(void* node, void*) {
    lab::rec(0x00429240, node);
    const uint32_t r = lab::ret32();
    if (!node || (r % 3) == 0) return 0u;
    return r | 1u;
}
} // namespace

LAB_TEST(0x004C3750, 85, ZSlider_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C3750;
    typedef uint32_t U;
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, U>::fn);
    vt.set(180, (void*)&lab::MockU32<180, U>::fn);
    lab::CallMocks cm;
    cm.mock(0x004BF930, (void*)&lab::MockU32<0x004BF930, U>::fn);
    cm.mock(0x00429240, (void*)&M429240);
    cm.sites({0x004C375A, 0x004C3764, 0x004C3796});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t nodes[6][0x80];
    alignas(16) uint8_t kids[6][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    sc.add(kids, sizeof kids);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, kids, sizeof kids);
        const uint32_t n = (c.rng.below(6) == 0) ? 0u : 1 + c.rng.below(6);              // 0..6 nodes
        for (uint32_t j = 0; j < 6; ++j) {
            lab::putp(kids[j], 0, vt.slot);
            lab::putp(nodes[j], 0x54, kids[j]);
            lab::putp(nodes[j], 0x60, (j + 1 < n) ? (const void*)nodes[j + 1] : nullptr);
        }
        lab::putp(self, 0x50, n ? (const void*)nodes[0] : nullptr);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZSlider_vf180(self, nullptr, arg); });
    }
}
