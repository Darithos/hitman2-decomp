// Differential test: STRREFTAB_AddStr (0x005AFDF0): `if (this->vf31(str) & 0xFF) return 0; return this->vf29(str)`. Slots 31 (0x7C) and 29 (0x74) take one stack argument (RET 4 at the real
// targets 0x005AFF70 / 0x005AFD90). Slot 31 is MockBool: AL = 0/1 with RANDOM upper bytes (only AL may be tested: a result with AL = 0 and non-zero upper bytes must still call slot 29);
// slot 29 returns a random full EAX, compared. Both slots are NAKED EAX pass-throughs that log their ENTRY EAX (slot 31: the vtable pointer; slot 29: slot 31's whole result, the original's EAX at the
// call: callee-EAX rule) and sometimes return it unchanged / with only AL replaced (a subclass slot that writes no EAX), which proves the source's preload thunks. The vtable pointer is swapped between two mock tables by slot 31 (the original re-reads it before the second call).
#include "lab.h"
#include "../../src/engine/STRREFTAB_AddStr.cpp"

namespace {
void* g_vtA = nullptr;
void* g_vtB = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H31(void* self, uint32_t eaxIn, const void* str) {
    lab::rec(31, self, str);
    lab::g_env.log.push_back(eaxIn);                              // the original's EAX at the first call = the vtable pointer
    lab::putp(self, 0, (lab::ret32() & 1) ? g_vtA : g_vtB);
    const uint32_t r = lab::ret32();
    if (r & 4) return Leak(eaxIn);                                // a subclass slot that writes no EAX (or only AL)
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
__declspec(naked) void M31() {                                   // __thiscall, one stack argument, RET 4: NAKED EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H31
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H29(uint32_t id, void* self, uint32_t eaxIn, const void* str) {
    lab::rec(id, self, str);
    lab::g_env.log.push_back(eaxIn);                              // the original's EAX at the second call = the first call's result
    return Leak(eaxIn);
}
__declspec(naked) void M29a() {                                  // __thiscall, one stack argument, RET 4: NAKED EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 29
        call H29
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M29b() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 129
        call H29
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005AFDF0, 38, STRREFTAB_AddStr) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005AFDF0;
    lab::MockVT vtA, vtB;
    vtA.set(31, (void*)&M31);
    vtA.set(29, (void*)&M29a);
    vtB.set(31, (void*)&M31);
    vtB.set(29, (void*)&M29b);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (c.rng.u32() & 1) ? g_vtA : g_vtB);
        const void* const str = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, str); }, [&] { return h2::impl::STRREFTAB_AddStr(self, nullptr, (const char*)str); });
    }
}
