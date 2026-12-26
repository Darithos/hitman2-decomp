// Differential test: FUN_005e8590 (0x005E8590, __thiscall, no argument, plain RET) against the original code: the total length of a chain of nodes (+0x98 = next) = the sum of
// 0x005E7A90(node+0x58). The original is RECURSIVE (it calls itself at 0x005E85A7, which the test leaves real); mine is the equivalent loop. The shared call site of 0x005E7A90 (0x005E8596)
// is mocked (__thiscall, no argument, naked EDX-preserving: logs ECX = node+0x58, random full EAX), so the logs show the same receivers in the same order at every level. Chains of 1..5 nodes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e8590.cpp"

namespace {
// 0x005E7A90 is `mov eax,[ecx+8] ; sub eax,[ecx+4] ; ret`: it leaves EDX alone and the ORIGINAL keeps the node pointer in EDX across the call (`mov edx,ecx` ... `mov ecx,[edx+0x98]`),
// so the mock is a NAKED stand-in that preserves EDX (a C++ __fastcall mock may clobber it).
uint32_t __cdecl M7A90_H(void* self) {
    lab::rec(0x005E7A90, self);
    return lab::ret32();
}
__declspec(naked) void M7A90() {                    // __thiscall, no argument, plain RET; EDX preserved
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

LAB_TEST(0x005E8590, 34, FUN_005e8590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E8590;
    lab::CallMocks cm;
    cm.mock(0x005E7A90, (void*)&M7A90);
    cm.sites({0x005E8596});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t node[5][0xA0];
    lab::Scene sc;
    for (auto& n : node) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        const int len = 1 + (int)c.rng.below(5);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        for (int k = 0; k < 5; ++k) lab::putp(node[k], 0x98, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node[0]); }, [&] { return h2::impl::FUN_005e8590(node[0], nullptr); });
    }
}
