// Differential test: ZSIGTE_InitPointer (0x004A2660, __stdcall(obj), RET 4, ECX not read) against the original code. Slot 115 (+0x1CC, one stack argument 0x200011, RET 4) and slot 130
// (+0x208, one stack argument = the address of the 12-byte buffer, RET 4) of the object's vtable are NAKED mocks that log ECX, the ENTRY EAX and the argument (slot 130: the three buffer
// dwords, by value) and return the entry EAX / only AL replaced / random (slot 115: AL zero and non-zero both occur). Slot 130's entry EAX must be the buffer address (the mock returns a
// run-independent value iff EAX == argument, so a missing preload fails). The mock overwrites the buffer with random dwords (the callee may write the whole 12 bytes). Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZSIGTE_InitPointer.cpp"

namespace {
uint32_t __cdecl sog_ip_H115(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(115, self, eaxIn, a);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | 1u;
        case 2: return (eaxIn & 0xFFFFFF00u);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sog_ip_H130(uint32_t eaxIn, void* self, uint32_t* a) {
    lab::rec(130, self, a[0], a[1], a[2], eaxIn == (uint32_t)(uintptr_t)a ? 1u : 0u);
    for (int i = 0; i < 3; ++i) a[i] = lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn == (uint32_t)(uintptr_t)a ? 0x12345678u : 0xBADBAD01u;
        case 1: return (eaxIn == (uint32_t)(uintptr_t)a ? 0x12345600u : 0xBADBAD00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sog_ip_M115() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sog_ip_H115
                                               add  esp, 12
                                               ret  4 } }
__declspec(naked) void sog_ip_M130() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sog_ip_H130
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x004A2660, 73, ZSIGTE_InitPointer) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x004A2660;
    lab::MockVT vt;
    vt.set(115, (void*)&sog_ip_M115);
    vt.set(130, (void*)&sog_ip_M130);
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::ZSIGTE_InitPointer(nullptr, nullptr, obj); });
    }
}
