// Differential test: PRIOREFTAB_Sort (0x005AEB20, __thiscall, no stack argument, plain RET) against the original code; EAX compared in full.
// Fixtures: this (vtable: slots 3 / 19 / 23; +0x0C blocks per ref (0, small, 0x80000000 bit), +0x14 EleCount 1..12, +0x18 EleSize 1..6, +0x1C / +0x20
// LoPrio / HiPrio with n = 1..8), references: 16 records of EleSize dwords (key = record number, last dword = a priority in range), the allocator object
// (global 0x006A8C58: a block with slots 1 / 3, or null half of the time -> malloc 0x005A0D7B / free 0x005A0D12 mocked as cdecl at their sites), the system
// com object (global 0x006A8C5C, slot 9 cdecl (obj, text): logs the text address). Allocations return the link / head / REFTAB blocks by size (sizes made
// distinct). The REFTAB's vtable 0x0063B530 is the real one (the function stores it): its slots 0 (dtor, 1 arg), 1 (Add(key) -> a row of a row block
// chosen by the key) and 5 (count: EleCount or random) are pointed at mocks for the duration of the test and restored. slot 23 hands out 0..EleCount
// references (fewer than EleCount a third of the time: the warning path); the run buffer (12 bytes) is written / logged by the slot-19 / 23 mocks.
// Free mocks are naked pass-throughs that log their entry EAX and return it / an AL-patched / a random value (callee-EAX rule).
#include <intrin.h>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/PRIOREFTAB_Sort.cpp"

namespace {
alignas(16) uint8_t Ps_self[0x40], Ps_refs[16 * 0x20], Ps_links[0x80], Ps_heads[0x40], Ps_rt[0x20], Ps_rows[16 * 0x20], Ps_alloc[0x10], Ps_com[0x10];
lab::MockVT Ps_vtSelf, Ps_vtAlloc, Ps_vtCom;
uint32_t Ps_cnt = 0, Ps_n = 0, Ps_give = 0, Ps_given = 0;
uint8_t* Ps_bySize(uint32_t size) {
    if (size == 0x1C) return Ps_rt;
    if (size == Ps_n * 4) return Ps_heads;
    return Ps_links;
}
uint32_t __fastcall Ps_AllocV1(void* s, void*, uint32_t size) { lab::rec(0xA1u, s, size); return (uint32_t)(uintptr_t)Ps_bySize(size); }
uint32_t __cdecl Ps_Malloc(uint32_t size) { lab::rec(0x005A0D7Bu, nullptr, size); return (uint32_t)(uintptr_t)Ps_bySize(size); }
uint32_t __cdecl Ps_FreeH(uint32_t eaxIn, uint32_t ecxIn, uint32_t p) {
    lab::rec(0xF3u, (void*)(uintptr_t)ecxIn, p, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
// allocator slot 3: thiscall, 1 arg (RET 4); logs ECX = the allocator, the pointer and the entry EAX
__declspec(naked) void Ps_AllocV3() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call Ps_FreeH
        add  esp, 12
        ret  4
    }
}
// free 0x005A0D12: cdecl, 1 arg; logs the pointer and the entry EAX (ECX logged as 0: the real one does not read it)
__declspec(naked) void Ps_Free() {
    __asm {
        push dword ptr [esp + 4]
        push 0
        push eax
        call Ps_FreeH
        add  esp, 12
        ret
    }
}
uint32_t __cdecl Ps_ComV9(void* obj, uint32_t text) { lab::rec(0xC09u, obj, text); return lab::ret32(); }
uint32_t __fastcall Ps_V3(void* s, void*) { lab::rec(3u, s); return lab::ret32(); }
uint32_t __fastcall Ps_V19(void* s, void*, uint8_t* run) {
    lab::rec(19u, s, (uint32_t)((uintptr_t)run - (uintptr_t)_AddressOfReturnAddress()));
    for (int k = 0; k < 12; ++k) run[k] = (uint8_t)lab::ret32();
    run[0] = 0;                                          // the slot-23 mock's counter
    return lab::ret32();
}
uint32_t __fastcall Ps_V23(void* s, void*, uint8_t* run) {
    uint32_t a, b, c3;
    std::memcpy(&a, run, 4); std::memcpy(&b, run + 4, 4); std::memcpy(&c3, run + 8, 4);
    lab::rec(23u, s, a, b, c3);
    const uint32_t k = a & 0xFFu;                       // the run counter lives in the run buffer, so both sides see the same sequence
    if (k >= Ps_give) return 0;
    const uint32_t nk = k + 1;
    std::memcpy(run, &nk, 4);
    return (uint32_t)(uintptr_t)(Ps_refs + 0x20 * (lab::ret32() % 16));
}
uint32_t __fastcall Ps_RtV0(void* s, void*, uint32_t a) { lab::rec(0x63B530u, s, a); return lab::ret32(); }
uint32_t __fastcall Ps_RtV1(void* s, void*, uint32_t key) { lab::rec(0x63B534u, s, key); return (uint32_t)(uintptr_t)(Ps_rows + 0x20 * (key & 15)); }
uint32_t __fastcall Ps_RtV5(void* s, void*) { lab::rec(0x63B544u, s); return (lab::ret32() & 1) ? Ps_cnt : lab::ret32() % 16; }
}

LAB_TEST(0x005AEB20, 613, PRIOREFTAB_Sort) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AEB20;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&Ps_Malloc);
    cm.mock(0x005A0D12, (void*)&Ps_Free);
    cm.sites({0x005AEB56, 0x005AEB96, 0x005AEC32, 0x005AED53, 0x005AED75});
    if (!cm.ok()) c.fail("call mock setup failed");
    // the REFTAB vtable the function stores (.rdata 0x0063B530): slots 0, 1, 5 -> mocks for this test, restored below
    uint32_t* const rvt = (uint32_t*)0x0063B530;
    uint32_t saved[6];
    DWORD oldp;
    VirtualProtect(rvt, 24, PAGE_READWRITE, &oldp);
    std::memcpy(saved, rvt, sizeof saved);
    rvt[0] = (uint32_t)(uintptr_t)&Ps_RtV0;
    rvt[1] = (uint32_t)(uintptr_t)&Ps_RtV1;
    rvt[5] = (uint32_t)(uintptr_t)&Ps_RtV5;
    Ps_vtSelf.set(3, (void*)&Ps_V3);
    Ps_vtSelf.set(19, (void*)&Ps_V19);
    Ps_vtSelf.set(23, (void*)&Ps_V23);
    Ps_vtAlloc.set(1, (void*)&Ps_AllocV1);
    Ps_vtAlloc.set(3, (void*)&Ps_AllocV3);
    Ps_vtCom.set(9, (void*)&Ps_ComV9);
    lab::Scene sc;
    sc.add(Ps_self, sizeof Ps_self);
    sc.add(Ps_refs, sizeof Ps_refs);
    sc.add(Ps_links, sizeof Ps_links);
    sc.add(Ps_heads, sizeof Ps_heads);
    sc.add(Ps_rt, sizeof Ps_rt);
    sc.add(Ps_rows, sizeof Ps_rows);
    sc.add(Ps_alloc, sizeof Ps_alloc);
    sc.add(Ps_com, sizeof Ps_com);
    sc.globalPtr(0x006A8C58, Ps_alloc, 0);
    sc.globalPtr(0x006A8C5C, Ps_com, 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, Ps_self, sizeof Ps_self);
        lab::fill(c.rng, Ps_refs, sizeof Ps_refs);
        lab::fill(c.rng, Ps_links, sizeof Ps_links);
        lab::fill(c.rng, Ps_heads, sizeof Ps_heads);
        lab::fill(c.rng, Ps_rt, sizeof Ps_rt);
        lab::fill(c.rng, Ps_rows, sizeof Ps_rows);
        lab::fill(c.rng, Ps_alloc, sizeof Ps_alloc);
        lab::fill(c.rng, Ps_com, sizeof Ps_com);
        lab::putp(Ps_self, 0, Ps_vtSelf.slot);
        lab::putp(Ps_alloc, 0, Ps_vtAlloc.slot);
        lab::putp(Ps_com, 0, Ps_vtCom.slot);
        // n heads, EleCount links: n*4, EleCount*8 and 0x1C all distinct
        do { Ps_n = 1 + c.rng.below(8); Ps_cnt = 1 + c.rng.below(12); } while (Ps_n * 4 == Ps_cnt * 8 || Ps_n * 4 == 0x1C || Ps_cnt * 8 == 0x1C);
        const uint32_t es = 1 + c.rng.below(6);
        const uint32_t lo = c.rng.u32() % 1000;
        lab::put32(Ps_self, 0x14, Ps_cnt);
        lab::put32(Ps_self, 0x18, es);
        lab::put32(Ps_self, 0x1C, lo);
        lab::put32(Ps_self, 0x20, lo + Ps_n - 1);
        switch (c.rng.below(4)) {
            case 0: lab::put32(Ps_self, 0x0C, 0); break;
            case 1: lab::put32(Ps_self, 0x0C, 0x80000000u | c.rng.below(4)); break;
            default: lab::put32(Ps_self, 0x0C, 1 + c.rng.below(100)); break;
        }
        for (int r = 0; r < 16; ++r) {
            lab::put32(Ps_refs, 0x20 * r, (uint32_t)r);
            lab::put32(Ps_refs, 0x20 * r + 4 * (es - 1), lo + c.rng.below(Ps_n));
        }
        Ps_give = (c.rng.below(3) == 0) ? c.rng.below(Ps_cnt + 1) : Ps_cnt;
        sc.globalPtr(0x006A8C58, c.rng.coin() ? (void*)Ps_alloc : nullptr, 0);
        sc.globalPtr(0x006A8C5C, Ps_com, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Ps_self); }, [&] { return h2::impl::PRIOREFTAB_Sort(Ps_self, nullptr); });
    }
    std::memcpy(rvt, saved, sizeof saved);
    VirtualProtect(rvt, 24, oldp, &oldp);
}
