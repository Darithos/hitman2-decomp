// Differential test: FUN_005b98a0 (0x005B98A0, __thiscall, no stack argument, plain RET) against the original code. Allocates an array (size this[0x220]*4) through the inlined operator_new
// (allocator pointer global 0x006A8C58 via the .rdata cell 0x006643CC: non-null -> slot 1 (one argument, RET 4, returns a heap block) / null -> CRT malloc 0x005A0D7B at 0x005B98C7, cdecl),
// stores the nodes of the list (head [0x21C], next [4]; 0..4 nodes) into it, walks each node's relative-offset chain (read-only; the node blocks are zero except the designated offset fields,
// so every path of the walk ends: first offset 0 / > 0 / < 0, second offset 0 / > 0 / < 0, third offset 0 / > 0), and frees the array through the allocator again: slot 3 (naked pass-through
// mock) / CRT free 0x005A0D12 at 0x005B9931 (naked cdecl pass-through mock). Both free mocks log their entry EAX (= the array pointer) and return it unchanged / with only AL replaced / random,
// so a missing EAX preload in the reimplementation fails. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b98a0.cpp"

namespace {
uint32_t sth_98a0_Res(uint32_t eaxIn) {
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sth_98a0_H3(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(3, self, a); return sth_98a0_Res(eaxIn); }
__declspec(naked) void sth_98a0_M3() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sth_98a0_H3
                                               add  esp, 12
                                               ret  4 } }
uint32_t __cdecl sth_98a0_HF(uint32_t eaxIn, uint32_t a) { lab::rec(0x005A0D12u, nullptr, a); return sth_98a0_Res(eaxIn); }
__declspec(naked) void sth_98a0_MF() { __asm { push dword ptr [esp + 4]
                                               push eax
                                               call sth_98a0_HF
                                               add  esp, 8
                                               ret } }
uint32_t __cdecl sth_98a0_Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x005B98A0, 152, FUN_005b98a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B98A0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&sth_98a0_Malloc);
    cm.mock(0x005A0D12, (void*)&sth_98a0_MF);
    cm.sites({0x005B98C7, 0x005B9931});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT avt;
    avt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    avt.set(3, (void*)&sth_98a0_M3);
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t heap[3][0x40];
    alignas(16) uint8_t nd[4][0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 3; ++k) sc.add(heap[k], 0x40);
    for (int k = 0; k < 4; ++k) sc.add(nd[k], 0x100);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int k = 0; k < 3; ++k) lab::g_retPtrs.push_back(heap[k]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, heap[k], 0x40);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t nn = c.rng.below(5);
        for (uint32_t k = 0; k < 4; ++k) {
            std::memset(nd[k], 0, 0x100);
            lab::put32(nd[k], 4, k + 1 < nn ? (uint32_t)(uintptr_t)nd[k + 1] : 0u);
            static const int32_t d1s[] = {0, 8, 0x10, -0x10};
            const int32_t d1 = d1s[c.rng.below(4)];
            lab::put32(nd[k], 0x18, (uint32_t)d1);
            if (d1 > 0) {
                static const int32_t d2s[] = {0, 8, -0x10};
                const int32_t d2 = d2s[c.rng.below(3)];
                lab::put32(nd[k], 0x28 + d1, (uint32_t)d2);
                if (d2 < 0) lab::put32(nd[k], 0x48 + d1, c.rng.coin() ? 0x10u : 0u);
            } else if (d1 < 0) {
                lab::put32(nd[k], 0x38, c.rng.coin() ? 0x10u : 0u);
            }
        }
        lab::put32(self, 0x21C, nn ? (uint32_t)(uintptr_t)nd[0] : 0u);
        lab::put32(self, 0x220, c.rng.below(9));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b98a0(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
