// Differential test: FUN_005c72d0 (0x005C72D0, __thiscall, one stack argument `tree`, RET 4). Node array of 8 nodes x 0x10 bytes (tree[0] = base, tree[0xC] = stride 0x10; a node id k is the node at base + 16k): word[0]
// parent id, words +2..+8 child ids, dword +0xC. Early exits (id 0, dword +0xC != 0, a child != 0) return the caller's EAX / the dword / the loop index; the match path calls the mocked recursion (0x005C72D0 at
// site 0x005C733E, 1 stack argument, RET 4) and the mocked 0x005C1C00 (site 0x005C734A, __thiscall 1 stack argument, RET 4, entered with EAX = this) whose naked pass-through returns its entry EAX / only AL
// replaced / random, so the full EAX is compared (original entered through lab::EaxThunk).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005c72d0.cpp"

namespace {
uint32_t __cdecl H1c00_72d0(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x005C1C00u, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1c00_72d0() {     // __thiscall, 1 stack arg, RET 4, EAX = entry value
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H1c00_72d0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005C72D0, 135, FUN_005c72d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005C72D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C72D0, (void*)&lab::MockU32<0x005C72D0, void*>::fn);
    cm.mock(0x005C1C00, (void*)&M1c00_72d0);
    cm.sites({0x005C733E, 0x005C734A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t nodes[8 * 0x10];
    alignas(16) uint8_t tree[0x20];
    lab::Scene sc;
    sc.add(nodes, sizeof nodes);
    sc.add(tree, sizeof tree);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, tree, sizeof tree);
        lab::putp(tree, 0, nodes);
        lab::put32(tree, 0xc, 0x10);
        const uint32_t t = 1 + c.rng.below(7);                     // the node `this`
        uint8_t* self = nodes + 0x10 * t;
        const uint32_t sel = c.rng.below(10);
        const uint32_t p = sel == 0 ? 0 : 1 + c.rng.below(7);       // parent id (0: early return)
        *(uint16_t*)(self + 0) = (uint16_t)p;
        const uint32_t sel2 = c.rng.below(10);
        if (sel2 != 0) lab::put32(self, 0xc, 0);                    // empty (else the dword is non-zero random)
        const uint32_t sel3 = c.rng.below(8);
        for (int j = 0; j < 4; ++j) *(uint16_t*)(self + 2 + 2 * j) = (sel3 == 0 && j == (int)c.rng.below(4)) ? (uint16_t)(1 + c.rng.below(7)) : 0;
        if (sel3 != 0 && sel3 != 1) {}                              // else children stay zero
        // parent's child slots: refer to `this` (id t) in one slot half of the time
        if (p != 0 && p != t) {
            uint8_t* par = nodes + 0x10 * p;
            for (int j = 0; j < 4; ++j) *(uint16_t*)(par + 2 + 2 * j) = (uint16_t)c.rng.below(8);
            if (c.rng.below(4) != 0) *(uint16_t*)(par + 2 + 2 * c.rng.below(4)) = (uint16_t)t;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tree); }, [&] { return h2::impl::FUN_005c72d0(self, k, tree); });
    }
}
