// Differential test: FUN_005b3f90 (0x005B3F90, destructor body with an inlined operator_delete) against the original code. Callees:
//  * 0x005B3FD0 (__thiscall, no stack argument, plain RET; call site 0x005B3F93) is mocked: it logs ECX, REWRITES the dword [this+0] (the original re-reads it after the call: a quarter
//    of the time it becomes 0, else a random pointer value) and returns a random EAX (the result when [this+0] is null);
//  * 0x005CCF70 (__thiscall, no stack argument, plain RET; call site 0x005B3FA0) is mocked: it logs ECX (= the object) and returns a random EAX (dead);
//  * the allocator-pointer global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is declared as a pointer fixture (a mock allocator block with a MockVT), null a third of the time
//    (the CRT-free fallback);
//  * slot 3 (+0xC) of the allocator is a NAKED RET 4 pass-through: it logs ECX (= the allocator), EDX (= its vtable), the stack argument (= the object) and its ENTRY EAX (= 0x006A8C58,
//    the .rdata cell's value) and returns the entry EAX unchanged half of the time, so the full EAX is only right when the reimplementation loads EAX/ECX/EDX like the original;
//  * the CRT free 0x005A0D12 (__cdecl, one stack argument; call site 0x005B3FB8) is a NAKED __cdecl pass-through logging ECX (= 0), the argument and its entry EAX, returning the entry
//    EAX, (entry EAX & 0xFFFFFF00) | 0x5A or a random value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3f90.cpp"

namespace {
uint32_t __fastcall M5B3FD0(void* self, void*) {
    lab::rec(0x005B3FD0, self);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(self, 0, (r & 2) ? 0u : (r & 0xFFFFFFF0u));
    return lab::ret32();
}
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

LAB_TEST(0x005B3F90, 50, FUN_005b3f90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B3F90;
    lab::CallMocks cm;
    cm.mock(0x005B3FD0, (void*)&M5B3FD0);
    cm.mock(0x005CCF70, (void*)&lab::MockU32<0x005CCF70>::fn);
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B3F93, 0x005B3FA0, 0x005B3FB8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&Mock3);
    vtB.set(3, (void*)&Mock3);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 0, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b3f90(self, nullptr); });
    }
}
