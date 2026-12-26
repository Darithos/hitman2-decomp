// Differential test: FUN_004b2190 (0x004B2190, three stack arguments, RET 0xC, ECX / EDX not inputs) against the original code. Three mock objects:
//   a (ebx): slot 3 (0x0C, no argument, RET 0): NAKED pass-through (entry EAX = the vtable pointer); slot 1 (0x04, one argument): plain mock
//   b (esi, may be 0): slot 18 (0x48, &buffer): fills the 12-byte buffer; slot 20 (0x50, &buffer): NAKED pass-through (entry EAX = the buffer's address, a stack address: logged as a marker and
//       never returned), writes the cursor (zero about 1 time in 3) and returns a random node value
//   c (ebp): slot 10 (0x28, one argument): NAKED pass-through (entry EAX = the cursor value), returns 0 about 1 time in 4
// EAX is compared in full (vf3 result when b == 0, else 0).
#include "lab.h"
#include "../../src/engine/FUN_004b2190.cpp"

namespace {
uint32_t fb2190_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl fb2190_H3(void* self, uint32_t eaxIn) {
    lab::rec(3, self, eaxIn);
    return fb2190_pol(eaxIn);
}
__declspec(naked) void fb2190_M3() {
    __asm {
        push eax
        push ecx
        call fb2190_H3
        add  esp, 8
        ret
    }
}
uint32_t __fastcall fb2190_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    b[0] = lab::ret32();
    b[1] = lab::ret32();
    b[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl fb2190_H20(void* self, uint32_t eaxIn, uint32_t p) {
    const bool bufAddr = (eaxIn == p);
    lab::rec(20, self, bufAddr ? 0xB0FFE400u : eaxIn);
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    const uint32_t k = lab::ret32();
    b[0] = (k % 3u == 0u) ? 0u : (lab::ret32() | 1u);
    b[1] = lab::ret32();
    b[2] = lab::ret32();
    return lab::ret32();
}
__declspec(naked) void fb2190_M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fb2190_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl fb2190_H10(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(10, self, eaxIn, a);
    if (lab::ret32() % 4u == 3u) return 0u;
    return fb2190_pol(eaxIn);
}
__declspec(naked) void fb2190_M10() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fb2190_H10
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B2190, 117, FUN_004b2190) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004B2190;
    lab::MockVT avt, bvt, cvt;
    avt.set(3, (void*)&fb2190_M3);
    avt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    bvt.set(18, (void*)&fb2190_M18);
    bvt.set(20, (void*)&fb2190_M20);
    cvt.set(10, (void*)&fb2190_M10);
    alignas(16) uint8_t a[0x20];
    alignas(16) uint8_t b[0x20];
    alignas(16) uint8_t cc[0x20];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    sc.add(cc, sizeof cc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, cc, sizeof cc);
        lab::putp(a, 0, avt.slot);
        lab::putp(b, 0, bvt.slot);
        lab::putp(cc, 0, cvt.slot);
        void* const bp = (c.rng.below(6) == 0) ? nullptr : (void*)b;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, bp, cc); }, [&] { return h2::impl::FUN_004b2190(nullptr, nullptr, a, bp, cc); });
    }
}
