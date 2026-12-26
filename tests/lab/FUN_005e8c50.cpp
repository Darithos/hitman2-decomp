// Differential test: FUN_005e8c50 (0x005E8C50, __thiscall, one argument, RET 4) against the original code. The result is AL (1 / 0) on top of EAX bits 8..31 that come from the LAST
// `add eax,esi` or, when no node was length-tested, from the CALLER's EAX: the original is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`) and all 32 bits are
// compared. 0x005E7A90 (`mov eax,[ecx+8] ; sub eax,[ecx+4] ; ret`, writes all of EAX) is mocked at its call site (0x005E8C62): logs ECX = node+0x58, returns a small number (0..7) three
// times out of four, else a random one. The node chain (1..4 nodes, +0x98 = next, start at +0x48) and the argument come from small value sets so `start > a` and `start + len > a` hit both
// ways, including equality; all-nodes-skipped chains (every start > a) exercise the entry-EAX path.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e8c50.cpp"

namespace {
// 0x005E7A90 leaves EDX alone and the original keeps the node pointer in EDX across the call: a NAKED stand-in that preserves EDX.
uint32_t __cdecl M7A90_H(void* self) {
    lab::rec(0x005E7A90, self);
    const uint32_t r = lab::ret32();
    return (r & 3) ? ((r >> 2) & 7u) : lab::ret32();
}
__declspec(naked) void M7A90() {
    __asm {
        push edx
        push ecx
        call M7A90_H
        add  esp, 4
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x005E8C50, 53, FUN_005e8c50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005E8C50);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005E7A90, (void*)&M7A90);
    cm.sites({0x005E8C62});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t node[4][0xA0];
    lab::Scene sc;
    for (auto& n : node) sc.add(n, sizeof n);
    for (int i = 0; i < 8000; ++i) {
        const int len = 1 + (int)c.rng.below(4);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        for (int k = 0; k < 4; ++k) {
            lab::putp(node[k], 0x98, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
            lab::put32(node[k], 0x48, (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(8));
        }
        const uint32_t a = (c.rng.below(10) == 0) ? c.rng.u32() : c.rng.below(10);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node[0], a); }, [&] { return h2::impl::FUN_005e8c50(node[0], k, a); });
    }
}
