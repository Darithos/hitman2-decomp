// Differential test: ZCONTROL_vf181 (0x004BF9A0) against the original code. Lab v2: all direct callees are mocked at their nine sites: 0x004347F0 (zero for a null node, else 0/1 at random; full EAX),
// 0x005BDB40 (AL = 0/1 with junk upper bits, RET 4), 0x004BF8D0 (RET 8), 0x005BB070 (next node from a small pool of node blocks, sometimes null). The nodes' +0x54 point at child objects whose vtable has
// slot 139 (mocked, RET 4) and whose +0x24 is 0x80 about a third of the time. this+0x6C is zero a fifth of the time, the flag byte this+0x8B both ways, the selector a1 over every
// jump-table entry (1,2,4,8,0x10,0x20), the in-between values (3,5,7,...), 0, 0x21 and random. EAX = 1 / 0 (full).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf181.cpp"

namespace {
uint32_t __fastcall M4347F0(void* self, void*) {
    lab::rec(0x4347F0u, self);
    const uint32_t r = lab::ret32();
    return self == nullptr ? 0u : (r & 1);
}
uint32_t __fastcall M139(void* self, void*, uint32_t a) { lab::rec(139u, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004BF9A0, 259, ZCONTROL_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BF9A0;
    lab::CallMocks cm;
    cm.mock(0x004347F0, (void*)&M4347F0);
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.mock(0x004BF8D0, (void*)&lab::MockU32<0x004BF8D0, uint32_t, uint32_t>::fn);
    cm.mock(0x005BB070, (void*)&lab::MockPtr<0x005BB070>::fn);
    cm.sites({0x004BFA17, 0x004BFA27, 0x004BFA4F, 0x004BFA56, 0x004BFA5F, 0x004BFA73, 0x004BFA84, 0x004BFA8B, 0x004BFA94});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT cvt;
    cvt.set(139, (void*)&M139);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t node[3][0x80];
    alignas(16) uint8_t kid[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 3; ++k) { sc.add(node[k], sizeof node[k]); sc.add(kid[k], sizeof kid[k]); }
    static const uint32_t sels[] = {1, 2, 3, 4, 5, 7, 8, 9, 0x10, 0x20, 0x21, 0, 0xFFFFFFFFu, 0x40, 0x80000001u};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, node[k], sizeof node[k]);
            lab::fill(c.rng, kid[k], sizeof kid[k]);
            lab::putp(node[k], 0x54, kid[k]);
            lab::putp(kid[k], 0, cvt.slot);
            if (c.rng.below(3) == 0) lab::put32(kid[k], 0x24, 0x80);
        }
        lab::putp(self, 0x54, node[c.rng.below(3)]);
        if (c.rng.below(5) == 0) lab::put32(self, 0x6C, 0);
        else if (c.rng.below(3) != 0) lab::put32(self, 0x6C, c.rng.u32() | 1);
        if (c.rng.below(2)) self[0x8B] = 0;
        else if (c.rng.below(3) == 0) self[0x8B] = 1;
        lab::g_retPtrs = {node[0], node[1], node[2], nullptr, node[1]};
        const uint32_t a1 = (i % 4 == 3) ? c.rng.u32() : sels[c.rng.below(sizeof sels / sizeof sels[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCONTROL_vf181(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
