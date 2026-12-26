// Differential test: ZPackedDataChunk_dtor_ZPackedDataChunk (0x005B6B20, __thiscall, no stack argument). this+1 = the data pointer (unaligned dword, null about a quarter of the time), byte this+0 =
// the "borrowed" flag (0 = the chunk frees its block). The allocator global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is either an object whose slot 3 (ONE stack argument, mocked) is
// a NAKED pass-through that returns its entry EAX / AL-patched / random (callee-EAX rule: the original enters it with EAX = p), or null: then 0x005A0D12 (CRT free, __cdecl, mocked at its call
// site 0x005B6B52 with a scripted EAX) runs. The four fields at +1, +5, +9, +0x11 are cleared on every path but p == 0. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPackedDataChunk_dtor_ZPackedDataChunk.cpp"

namespace {
uint32_t __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
uint32_t __cdecl H3(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(3, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M3() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      call H3
                                      add  esp, 12
                                      ret  4 } }
}

LAB_TEST(0x005B6B20, 73, ZPackedDataChunk_dtor_ZPackedDataChunk) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B6B20;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B6B52});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 1, 0u);
        else if (c.rng.below(2) == 0) self[0] = 0;
        else if (self[0] == 0) self[0] = 1 + (uint8_t)c.rng.below(255);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPackedDataChunk_dtor_ZPackedDataChunk(self, nullptr); });
    }
}
