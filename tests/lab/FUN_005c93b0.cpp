// Differential test: FUN_005c93b0 (0x005C93B0, free `p` through the global allocator or the CRT free; two stack arguments, RET 8, ECX not an input: the original is called through a __stdcall type). The global
// allocator pointer 0x006A8C58 (through the .rdata cell 0x006643CC) is either an object whose vtable slot 3 (RET 4, ECX = the allocator, EAX = p at the call) frees, or null, which calls 0x005A0D12 (CRT free,
// __cdecl, one argument, EAX = the .rdata cell value 0x006A8C58 at the call; mocked at its call site). Both callees can leave bits of their entry EAX (vf3 ends `mov al,bl`, the CRT free returns at once for a null
// argument), so both mocks are NAKED pass-throughs that log their entry EAX and return it unchanged / with AL replaced / entirely new: the test fails when the reimplementation loads the wrong EAX before a call.
// p is null in some cases (the CRT free path then returns the entry EAX). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c93b0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl HVf3(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(3, self, arg, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MVf3() {                    // __thiscall, one stack argument (RET 4), EAX at entry is passed on
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HVf3
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HFree(uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x005A0D12, nullptr, arg, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MFree() {                   // __cdecl, one stack argument (the caller pops it), EAX at entry is passed on
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HFree
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005C93B0, 38, FUN_005c93b0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x005C93B0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005C93CD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MVf3);
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(2) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t p = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p, unused); }, [&] { return h2::impl::FUN_005c93b0(nullptr, nullptr, p, unused); });
    }
}
