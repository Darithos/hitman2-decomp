// Differential test: ZScrollArea_vf205 (0x004C1BB0) against the original code. EAX is compared in full; the original is called through lab::EaxThunk with a random entry EAX (the early
// exit returns the caller's EAX with only AL cleared, hence the reimplementation's `entryEax` parameter).
//
// Mocks (all five exits of the original are driven: flag byte 0 at +0xBC, flag argument byte 0, +0xA4 object null, vf217 <= __ftol, and the full path):
//  * slot 33 of this (two pointer args, result ignored): fills the WHOLE 0x30-byte frame area starting at the lower pointer (R2: the callee may write the original's whole frame region)
//    with scripted dwords and a scripted float at L[1]; the pointers are logged as their distance (stack addresses differ between the two runs).
//  * slot 32 of the +0xA8 object: NAKED EAX pass-through; logs the pointers' distance and the 12 dwords of the frame area by value (so the x87 L[1] = L[1] + [+0xB8] result and the pointers are checked).
//  * slot 217 of this: NAKED EAX pass-through; sometimes re-points +0xA4 at a different object with a different vtable, to prove that the original's vtable (read BEFORE the call) and ECX
//    (re-read AFTER it) are reproduced separately.
//  * slot 211 of the +0xA4 object: NAKED EAX pass-through taking the float quotient bits.
//  * 0x005A145C (__ftol: value in ST0, plain RET): NAKED stub that pops ST0, logs it as a double and returns a scripted EAX.
// Every EAX pass-through stub sometimes returns its entry EAX unchanged / only AL changed, so the full-EAX comparison fails unless the thunks preload the same EAX as the original.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScrollArea_vf205.cpp"

namespace {
uint32_t EaxMockBody(uint32_t slot, uint32_t nargs, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(slot);
    lab::g_env.log.push_back(lab::u32Of(self));
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
uint32_t pick3(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint8_t* g_self = nullptr;
void* g_child2 = nullptr;
}
#define EAX_NAKED(NAME, RETBYTES)                                                                                                       \
    namespace {                                                                                                                         \
    __declspec(naked) void NAME() {                                                                                                     \
        __asm lea edx, [esp + 4]                                                                                                        \
        __asm push edx                                                                                                                  \
        __asm push eax                                                                                                                  \
        __asm push ecx                                                                                                                  \
        __asm call NAME##_H                                                                                                             \
        __asm add esp, 12                                                                                                               \
        __asm ret RETBYTES                                                                                                              \
    }                                                                                                                                   \
    }
#define EAX_MOCK(NAME, SLOT, NARGS, RETBYTES)                                                                                           \
    namespace {                                                                                                                         \
    uint32_t __cdecl NAME##_H(void* self, uint32_t eaxIn, const uint32_t* a) { return EaxMockBody(SLOT, NARGS, self, eaxIn, a); }      \
    }                                                                                                                                   \
    EAX_NAKED(NAME, RETBYTES)

namespace {
// slot 33 (this): (L+0xC, L+0)
uint32_t __fastcall M33(void* self, void*, const uint32_t* p1, uint32_t* p2) {
    lab::rec(33, self, static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(p1) - reinterpret_cast<const uint8_t*>(p2)));
    uint32_t* base = (p1 < p2) ? const_cast<uint32_t*>(p1) : p2;
    for (int i = 0; i < 12; ++i) base[i] = lab::ret32();
    base[1] = (lab::ret32() & 3) ? lab::specialF32(lab::g_env.ret) : lab::ret32();      // the y float
    return lab::ret32();
}
// slot 32 (the +0xA8 object): (L+0xC, L+0); EAX pass-through; logs the whole frame area by value
uint32_t __cdecl M32_H(void* self, uint32_t eaxIn, const uint32_t* a) {
    const uint32_t* p1 = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[0]));
    const uint32_t* p2 = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[1]));
    lab::rec(32, self, a[0] - a[1]);
    const uint32_t* base = (p1 < p2) ? p1 : p2;
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(base[i]);
    return pick3(eaxIn);
}
// slot 217 (this): no args; EAX pass-through; may re-point +0xA4 at the second child
uint32_t __cdecl M217_H(void* self, uint32_t eaxIn, const uint32_t*) {
    lab::rec(217, self);
    if ((lab::ret32() & 3) == 0 && g_child2) lab::put32(self, 0xA4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_child2)));
    return pick3(eaxIn);
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
}
EAX_NAKED(M32, 8)
EAX_NAKED(M217, 0)
EAX_MOCK(M211a, 211, 1, 4)
EAX_MOCK(M211b, 2211, 1, 4)
namespace {
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x004C1BB0, 197, ZScrollArea_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004C1BB0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt, vt2;
    vt.set(33, (void*)&M33);
    vt.set(32, (void*)&M32);
    vt.set(217, (void*)&M217);
    vt.set(211, (void*)&M211a);
    vt2.set(211, (void*)&M211b);
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C1C17, 0x004C1C33});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0], objA[0x40], child1[0x40], child2[0x40];
    g_self = self;
    g_child2 = child2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(child1, sizeof child1);
    sc.add(child2, sizeof child2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, child1, sizeof child1);
        lab::fill(c.rng, child2, sizeof child2);
        lab::putp(self, 0, vt.slot);
        lab::putp(objA, 0, vt.slot);
        lab::putp(child1, 0, vt.slot);
        lab::putp(child2, 0, vt2.slot);
        lab::putp(self, 0xA8, objA);
        lab::putp(self, 0xA4, (c.rng.below(5) == 0) ? nullptr : child1);
        self[0xBC] = (c.rng.below(5) == 0) ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        lab::put32(self, 0xB8, lab::specialF32(c.rng));
        lab::put32(self, 0xB4, lab::specialF32(c.rng));
        uint32_t flag = c.rng.u32();
        if (c.rng.below(4) == 0) flag &= 0xFFFFFF00u;                          // low byte zero, upper bytes random: still "false"
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZScrollArea_vf205(self, k, flag); });
    }
    g_self = nullptr;
    g_child2 = nullptr;
}
