// Differential test: FUN_005b5e30 (0x005B5E30, operator_delete taking the pointer in ECX) against the original code. The original is entered with ECX = p (a random value, a __fastcall
// first argument) and, through lab::EaxThunk, a random EAX (the original overwrites it before use, so it must not leak into the result).
//  * the allocator-pointer global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is declared as a pointer fixture (a mock allocator block with a MockVT), null a third of the time
//    (the CRT-free fallback);
//  * slot 3 (+0xC) of the allocator is a NAKED RET 4 pass-through: it logs ECX (= the allocator), EDX (= its vtable), the stack argument (= p) and its ENTRY EAX (= the allocator) and
//    returns the entry EAX unchanged half of the time, so the full EAX is only right when the reimplementation loads EAX/ECX/EDX like the original;
//  * the CRT free 0x005A0D12 (__cdecl, one stack argument; call site 0x005B5E44) is a NAKED __cdecl pass-through logging ECX (= p), the argument and its entry EAX (= 0), returning the
//    entry EAX, (entry EAX & 0xFFFFFF00) | 0x5A or a random value.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b5e30.cpp"

namespace {
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(3u, ecxv, edxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock3() {            // __thiscall, one stack argument (RET 4), EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H3
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl HFree(void* ecxv, uint32_t eaxIn, uint32_t p) {
    lab::rec(0x005A0D12, ecxv, p, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | 0x5Au;
        default: return lab::ret32();
    }
}
__declspec(naked) void MFree() {            // __cdecl, one stack argument at [esp+4], EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HFree
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005B5E30, 27, FUN_005b5e30) {
    typedef uint32_t(__fastcall * Fn)(void*);
    lab::EaxThunk th(0x005B5E30);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B5E44});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&Mock3);
    vtB.set(3, (void*)&Mock3);
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        void* p = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.below(5) == 0 ? 0u : c.rng.u32()));
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_005b5e30(p, nullptr); });
    }
}
