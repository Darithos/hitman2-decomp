// Differential test: ZGROUP_vf167 (0x00440D80): loop over the child list this+0x50 (next = node+0x60); a node's object (node+0x54) is dispatched on bit 0x100000 of the unaligned dword
// [[obj+0xC]+0x23] (null object: the constant 0x200002 = bit clear): set -> obj.vf167() (+0x29C), clear -> 0x005BBB50(node, 0) (mocked direct call, site 0x00440DB9); then a computed
// TAIL JUMP to slot 0 of this with EAX = the vtable pointer.
//   * chains of 0..5 nodes, the first node may be null (no iteration), objects may be null, the flag bit is driven both ways and neighbouring bits (0x080000, 0x200000) are set/clear independently;
//   * slot 0 of this is a NAKED pass-through mock with the target's real convention (RET 0) that logs ECX and returns its ENTRY EAX unchanged half of the time: the original's EAX at the
//     jump is the vtable pointer (two different vtables alternate), so the reimplementation only matches if it preloads EAX the same way. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf167.cpp"

namespace {
uint32_t __cdecl H0(void* self, uint32_t eaxIn) {
    lab::rec(0u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock0() {
    __asm {
        push eax
        push ecx
        call H0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00440D80, 77, ZGROUP_vf167) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00440D80;
    lab::CallMocks cm;
    cm.mock(0x005BBB50, (void*)&lab::MockU32<0x005BBB50, uint32_t>::fn);
    cm.sites({0x00440DB9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    vtA.set(0, (void*)&Mock0);
    vtB.set(0, (void*)&Mock0);
    vtObj.set(167, (void*)&lab::MockU32<167>::fn);
    constexpr int N = 5;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t nodes[N][0x80];
    alignas(16) uint8_t objs[N][0x40];
    alignas(16) uint8_t cls[N][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < N; ++k) { sc.add(nodes[k], sizeof nodes[k]); sc.add(objs[k], sizeof objs[k]); sc.add(cls[k], sizeof cls[k]); }
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < N; ++k) {
            lab::fill(c.rng, nodes[k], sizeof nodes[k]);
            lab::fill(c.rng, objs[k], sizeof objs[k]);
            lab::fill(c.rng, cls[k], sizeof cls[k]);
            lab::putp(objs[k], 0, vtObj.slot);
            lab::putp(objs[k], 0xC, cls[k]);
            lab::putp(nodes[k], 0x54, c.rng.below(6) == 0 ? nullptr : (void*)objs[k]);
            lab::putp(nodes[k], 0x60, k + 1 < N && c.rng.below(5) != 0 ? (void*)nodes[k + 1] : nullptr);
            uint32_t fl = lab::get32(cls[k], 0x23);
            switch (c.rng.below(3)) { case 0: fl |= 0x100000u; break; case 1: fl &= ~0x100000u; break; default: break; }
            lab::put32(cls[k], 0x23, fl);
        }
        lab::putp(self, 0x50, c.rng.below(8) == 0 ? nullptr : (void*)nodes[0]);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGROUP_vf167(self, nullptr); });
    }
}
