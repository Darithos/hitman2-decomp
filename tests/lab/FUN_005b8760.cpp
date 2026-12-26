// Differential test: FUN_005b8760 (0x005B8760) against the original code. __thiscall, one stack arg (RET 4; only its low byte is tested, the full dword is passed to vf4).
// this: child list head [+0x24] (0..4 child nodes linked through +0x30, each with a mock vtable slot 4 (1 arg, naked: logs ECX/arg/entry EAX, returns entry EAX / AL only / new)),
// entry list head [+0x18] (0..5 entries linked through +8, size at +0x10), old header block [+0xC] (a block or null), [+0x20] random.
// Allocator: global 0x006A8C58 (through the .rdata dword 0x006643CC) = a mock object (slot 3 free, slot 1 alloc: 1 arg each, log ECX/arg/entry EAX) or null (then the CRT
// free 0x005A0D12 / malloc 0x005A0D7B, cdecl 1 arg, are mocked; both ignore ECX). The allocation returns a 0x40-byte block. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b8760.cpp"

namespace {
alignas(16) uint8_t TB8760_self[0x40], TB8760_ch[4][0x40], TB8760_ent[5][0x20], TB8760_old[0x20], TB8760_hdr[0x40], TB8760_alloc[0x10];
uint32_t __cdecl TB8760_H(uint32_t id, uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(id, ecxIn, a, eaxIn);
    if (id == 0xA1u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(TB8760_hdr));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32() & 0x00FFFFFFu;
    }
}
__declspec(naked) void TB8760_A1() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             push 0xA1
                                             call TB8760_H
                                             add  esp, 16
                                             ret  4 } }
__declspec(naked) void TB8760_A3() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             push 0xA3
                                             call TB8760_H
                                             add  esp, 16
                                             ret  4 } }
__declspec(naked) void TB8760_C4() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             push 0xC4
                                             call TB8760_H
                                             add  esp, 16
                                             ret  4 } }
void* __cdecl TB8760_Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return TB8760_hdr;
}
void __cdecl TB8760_Free(void* p) { lab::rec(0x005A0D12u, nullptr, p); }
} // namespace

LAB_TEST(0x005B8760, 347, FUN_005b8760) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B8760;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&TB8760_Free);
    cm.mock(0x005A0D7B, (void*)&TB8760_Malloc);
    cm.sites({0x005B8805, 0x005B882E});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT avt, cvt;
    avt.set(1, (void*)&TB8760_A1);
    avt.set(3, (void*)&TB8760_A3);
    cvt.set(4, (void*)&TB8760_C4);
    lab::Scene sc;
    sc.add(TB8760_self, sizeof TB8760_self);
    sc.add(TB8760_ch, sizeof TB8760_ch);
    sc.add(TB8760_ent, sizeof TB8760_ent);
    sc.add(TB8760_old, sizeof TB8760_old);
    sc.add(TB8760_hdr, sizeof TB8760_hdr);
    sc.add(TB8760_alloc, sizeof TB8760_alloc);
    sc.globalPtr(0x006A8C58, TB8760_alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, TB8760_self, sizeof TB8760_self);
        lab::fill(c.rng, TB8760_ch, sizeof TB8760_ch);
        lab::fill(c.rng, TB8760_ent, sizeof TB8760_ent);
        lab::fill(c.rng, TB8760_old, sizeof TB8760_old);
        lab::fill(c.rng, TB8760_hdr, sizeof TB8760_hdr);
        lab::fill(c.rng, TB8760_alloc, sizeof TB8760_alloc);
        lab::putp(TB8760_alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, TB8760_alloc, 0);
        const uint32_t nc = c.rng.below(5);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::putp(TB8760_ch[k], 0, cvt.slot);
            lab::putp(TB8760_ch[k], 0x30, k + 1 < nc ? TB8760_ch[k + 1] : nullptr);
        }
        lab::putp(TB8760_self, 0x24, nc ? TB8760_ch[0] : nullptr);
        const uint32_t ne = c.rng.below(6);
        for (uint32_t k = 0; k < 5; ++k) {
            lab::putp(TB8760_ent[k], 8, k + 1 < ne ? TB8760_ent[k + 1] : nullptr);
            lab::put32(TB8760_ent[k], 0x10, c.rng.u32() & 0x0FFFFFFFu);
        }
        lab::putp(TB8760_self, 0x18, ne ? TB8760_ent[0] : nullptr);
        lab::putp(TB8760_self, 0xc, c.rng.below(3) == 0 ? nullptr : TB8760_old);
        uint32_t flat = c.rng.u32();
        if (c.rng.below(2) == 0) flat &= 0xFFFFFF00u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(TB8760_self, flat); }, [&] { return h2::impl::FUN_005b8760(TB8760_self, nullptr, flat); });
    }
}
