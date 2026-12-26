// Differential test: FUN_004049e0 (0x004049E0) against the original code. __thiscall, one stack argument key, RET 4; EAX compared in full: [r] or 0x00680EBC (r == 0).
// this's vtable slot 3 (0xC) is a NAKED EAX pass-through mock (pops one argument; logs ECX, the key and its entry EAX = the vtable pointer): it returns 0, a pointer to a
// random test block, or its entry EAX unchanged (the mock vtable, whose first dword is then the result). A missing EAX preload shows up in the log and the result.
#include "lab.h"
#include "../../src/engine/FUN_004049e0.cpp"

namespace {
uint8_t* g_49e0_rec;
uint32_t __cdecl H49E0_3(void* ecxv, uint32_t eaxIn, uint32_t key) {
    lab::rec(3, ecxv, key, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return 0u;
        case 1: return eaxIn;
        default: return (uint32_t)(uintptr_t)(g_49e0_rec + 4 * lab::ret32() % 0x20);
    }
}
__declspec(naked) void M49E0_3() {              // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H49E0_3
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004049E0, 27, FUN_004049e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004049E0;
    lab::MockVT vt;
    vt.set(3, (void*)&M49E0_3);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t recs[0x40];
    g_49e0_rec = recs;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(self, 0, vt.slot);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_004049e0(self, nullptr, key); });
    }
}
