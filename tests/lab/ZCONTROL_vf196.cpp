// Differential test: ZCONTROL_vf196 (0x004BFBE0) against the original code. `this` has a vtable with slot 190 (RET 4: a NAKED pass-through returning 0 / its ENTRY EAX / a random value),
// slot 170 (RET 0, returns the parent object block) ; the parent has slot 180 (RET 4: NAKED pass-through, returns its ENTRY EAX = the parent pointer half of the time). The original's EAX at
// the vf190 call differs per table path (vtable pointer for 0x100/0x103, the index for 0x101/0x102), so the reimplementation must preload it exactly. The selector a1 is driven over 0xFF..0x104
// and random values (all four table targets, the JA path); the full 32-bit EAX is compared (AL is cleared by the original).
#include "lab.h"
#include "../../src/ui/ZCONTROL_vf196.cpp"

namespace {
uint8_t* g_parent = nullptr;
uint32_t __cdecl H190(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(190u, self, a);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0;
        case 1: return eaxIn;
        default: return lab::ret32() | 1;
    }
}
__declspec(naked) void M190() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H190
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M170(void* self, void*) { lab::rec(170u, self); return (uint32_t)(uintptr_t)g_parent; }
uint32_t __cdecl H180(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(180u, self, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M180() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H180
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BFBE0, 103, ZCONTROL_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BFBE0;
    lab::MockVT vtA, vtB, pvt;
    vtA.set(190, (void*)&M190);
    vtA.set(170, (void*)&M170);
    vtB.set(190, (void*)&M190);
    vtB.set(170, (void*)&M170);
    pvt.set(180, (void*)&M180);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t parent[0x40];
    g_parent = parent;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    static const uint32_t sels[] = {0xFF, 0x100, 0x101, 0x102, 0x103, 0x104, 0, 0xFFFFFFFFu, 0x80000100u, 0x200, 0x1FF};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(parent, 0, pvt.slot);
        const uint32_t a1 = (i % 4 == 3) ? c.rng.u32() : sels[c.rng.below(sizeof sels / sizeof sels[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCONTROL_vf196(self, nullptr, a1); });
    }
}
