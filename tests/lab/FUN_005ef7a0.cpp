// Differential test: FUN_005ef7a0 (0x005EF7A0, __thiscall(this, a), RET 4): `r = [0x00664450](g_pSysInterface->[0x98], a); return r ? this->vf19(r) : 0`.
//  * g_pSysInterface (reached through the .rdata cell 0x006643D8) is the ready-made fixture lab::SysIf.
//  * The .rdata function pointer 0x00664450 (real value 0x004242C0 = SRefToPtr, __thiscall, ONE stack argument, RET 4) is patched with a NAKED pass-through mock (restored afterwards): it logs
//    ECX, the EAX it is entered with (the original has `a` in EAX there) and its argument, and returns its entry EAX / only AL replaced / random / ZERO (the failing lookup).
//  * slot 19 of the receiver's vtable (the real target 0x005EF7E0 pops one argument) is a NAKED pass-through mock: logs ECX, entry EAX (= r) and its argument, returns entry EAX unchanged /
//    only AL replaced / random. The full EAX is compared, so a missing preload shows.
//  * the first mock also rewrites the vtable pointer of `this` now and then: the original reads it AFTER the first call (`mov edx,[esi]`).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005ef7a0.cpp"

namespace {
struct RdataPatch {
    uintptr_t slot; uint32_t old;
    RdataPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~RdataPatch() { memcpy((void*)slot, &old, 4); }
};
uint8_t* g_self = nullptr;
void* g_vtB = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl HP(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x00664450, self, eaxIn, a);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 0, g_vtB);          // the vtable pointer is re-read after this call
    if ((r & 0x18) == 0x18) return 0;                       // the failing lookup
    return Leak(eaxIn);
}
__declspec(naked) void MPtr() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        call HP
                                        add  esp, 12
                                        ret  4 } }
uint32_t __cdecl H19(uint32_t slot, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(slot, self, eaxIn, a);
    return Leak(eaxIn);
}
__declspec(naked) void M19a() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 19
                                        call H19
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M19b() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 0x119
                                        call H19
                                        add  esp, 16
                                        ret  4 } }
} // namespace

LAB_TEST(0x005EF7A0, 50, FUN_005ef7a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EF7A0;
    RdataPatch patch(0x00664450, (void*)&MPtr);
    lab::MockVT vtA, vtB;
    vtA.set(19, (void*)&M19a);
    vtB.set(19, (void*)&M19b);
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtA.slot);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef7a0(self, nullptr, a); });
    }
}
