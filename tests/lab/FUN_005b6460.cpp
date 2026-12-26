// Differential test: FUN_005b6460 (0x005B6460, __thiscall(this), plain RET) against the original.
// self: vtable at 0 (own slot 13 = NAKED pass-through mock, RET 8, logging ECX, entry EAX (must be the vtable), a hash of the buffer's first 0x105 bytes and
// its second argument; returns its entry EAX or a random dword); [self+9], [self+0xD] random (the post-state shows the cleared +0xD).
// Global 0x006A8C58 (the allocator pointer behind the .rdata constant 0x006643CC) declared with globalPtr: the mock allocator object (slot 3 logs ECX and
// its argument, RET 4) or null (1 case of 3, then the CRT free 0x005A0D12 mock, site 0x005B649E, logs its argument). 0x005A1980 (strncpy-like cdecl, site
// 0x005B6477) logs src and n and writes 0x104 scripted bytes (zeros included) into the buffer, like a real strncpy fills all n bytes. EDX random. Full EAX
// compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6460.cpp"

namespace {
uint32_t __cdecl t5b6460_Ncpy(uint8_t* d, uint32_t s, uint32_t n) {
    lab::rec(0x005A1980u, nullptr, s, n);
    for (uint32_t k = 0; k < n && k < 0x104; ++k) d[k] = (lab::ret32() % 16u == 0u) ? 0 : (uint8_t)lab::ret32();
    return (uint32_t)(uintptr_t)d;
}
uint32_t __cdecl t5b6460_Free(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); return lab::ret32(); }
uint32_t __fastcall t5b6460_V3(void* self, void* /*edx*/, uint32_t p) { lab::rec(3, self, p); return lab::ret32(); }
uint32_t __cdecl t5b6460_S13(uint32_t eaxIn, uint32_t ecxIn, uint32_t edxIn, const uint8_t* b, uint32_t y) {
    uint32_t h = 0;
    for (int k = 0; k < 0x105; ++k) h = (h * 31u) ^ b[k];
    lab::rec(13, (void*)(uintptr_t)ecxIn, eaxIn, h, y, edxIn - (uint32_t)(uintptr_t)b);   // entry EDX must be the buffer address (distance 0)
    return (lab::ret32() & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void t5b6460_M13() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push edx
                                               push ecx
                                               push eax
                                               call t5b6460_S13
                                               add  esp, 20
                                               ret  8 } }
} // namespace

LAB_TEST(0x005B6460, 101, FUN_005b6460) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B6460;
    lab::CallMocks cm;
    cm.mock(0x005A1980, (void*)&t5b6460_Ncpy);
    cm.mock(0x005A0D12, (void*)&t5b6460_Free);
    cm.sites({0x005B6477, 0x005B649E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20];
    alignas(16) static uint8_t alloc[0x20];
    static lab::MockVT vt, vta;
    vt.set(13, (void*)&t5b6460_M13);
    vta.set(3, (void*)&t5b6460_V3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(self, 0, vt.slot);
        lab::putp(alloc, 0, vta.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv); }, [&] { return h2::impl::FUN_005b6460(self, edxv); });
    }
}
