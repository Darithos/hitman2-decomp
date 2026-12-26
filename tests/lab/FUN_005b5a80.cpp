// Differential test: FUN_005b5a80 (0x005B5A80, release a record) against the original code. `record` is a mock block whose dword at +0x26 (unaligned) is the handle passed to 0x005D0440.
//  * 0x005D0440 (__stdcall, one argument, RET 4, no ECX read; call site 0x005B5A89) is mocked: it logs the handle and returns 0, 0xFFFFFFFE or a random value (the EAX the original has
//    when it reaches the free routine);
//  * the allocator-pointer global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is declared as a pointer fixture (a mock allocator block with a MockVT), null a third of the time
//    (the CRT-free fallback);
//  * slot 3 (+0xC) of the allocator is a NAKED RET 4 pass-through: it logs ECX (= the allocator), EDX (= its vtable), the stack argument (= record) and its ENTRY EAX (= the 0x005D0440
//    result) and returns the entry EAX unchanged half of the time, so the full EAX is only right when the reimplementation loads EAX/ECX/EDX like the original;
//  * the CRT free 0x005A0D12 (__cdecl, one stack argument; call site 0x005B5AA4) is a NAKED __cdecl pass-through logging ECX (= 0), the argument and its entry EAX, returning the entry
//    EAX, (entry EAX & 0xFFFFFF00) | 0x5A or a random value.
// The original is entered with a random ECX (it must not read it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b5a80.cpp"

namespace {
uint32_t __stdcall M5D0440(uint32_t h) {
    lab::rec(0x005D0440, nullptr, h);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return 0xFFFFFFFEu;
        default: return lab::ret32();
    }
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

LAB_TEST(0x005B5A80, 48, FUN_005b5a80) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, void*);          // ECX and EDX random, one stack argument (RET 4)
    const Fn original = (Fn)0x005B5A80;
    lab::CallMocks cm;
    cm.mock(0x005D0440, (void*)&M5D0440);
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B5A89, 0x005B5AA4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&Mock3);
    vtB.set(3, (void*)&Mock3);
    alignas(16) uint8_t rec[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(rec, sizeof rec);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        const uint32_t ecxv = c.rng.u32(), edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, edxv, rec); }, [&] { return h2::impl::FUN_005b5a80(reinterpret_cast<void*>(static_cast<uintptr_t>(ecxv)), reinterpret_cast<void*>(static_cast<uintptr_t>(edxv)), rec); });
    }
}
