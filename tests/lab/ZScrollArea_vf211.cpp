// Differential test: ZScrollArea_vf211 (0x004C23E0) against the original code. EAX is compared in full.
//
// Exits driven: +0xA4 object null (EAX = 0); vf217 < __ftol (path 2); vf217 >= __ftol with +0xA8 null (path 2); vf217 >= __ftol with +0xA8 set (path 1).
// Mocks:
//  * 0x005A145C (__ftol: value in ST0, plain RET): NAKED stub that pops ST0, logs it as a double and returns a scripted EAX.
//  * slot 217 of this (no args): NAKED EAX pass-through; sometimes re-points +0xA4 at a second child with a different vtable (proves the +0xA4 object is RE-READ after the call, as the original does).
//  * slot 48 of the +0xA4 object (one stack arg 0 / 1): NAKED EAX pass-through. The original calls it with EAX = this[0xA8] (path 1) or the object's vtable pointer (path 2): the stub sometimes
//    returns its entry EAX unchanged / only AL changed, so the full-EAX comparison fails unless the reimplementation preloads the same EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf211.cpp"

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
uint32_t __cdecl M217_H(void* self, uint32_t eaxIn, const uint32_t* a) {
    const uint32_t r = EaxMockBody(217, 0, self, eaxIn, a);
    if ((lab::ret32() & 3) == 0 && g_child2) lab::put32(self, 0xA4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_child2)));
    return r;
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
}
EAX_NAKED(M217, 0)
EAX_MOCK(M48a, 48, 1, 4)
EAX_MOCK(M48b, 1048, 1, 4)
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

LAB_TEST(0x004C23E0, 88, ZScrollArea_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C23E0;
    lab::MockVT vt, vtA, vtB;
    vt.set(217, (void*)&M217);
    vtA.set(48, (void*)&M48a);
    vtB.set(48, (void*)&M48b);
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C23F4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0], child1[0x40], child2[0x40];
    g_child2 = child2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child1, sizeof child1);
    sc.add(child2, sizeof child2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child1, sizeof child1);
        lab::fill(c.rng, child2, sizeof child2);
        lab::putp(self, 0, vt.slot);
        lab::putp(child1, 0, vtA.slot);
        lab::putp(child2, 0, vtB.slot);
        lab::putp(self, 0xA4, (c.rng.below(6) == 0) ? nullptr : child1);
        lab::put32(self, 0xA8, (c.rng.below(3) == 0) ? 0u : (c.rng.u32() | 1u));      // an arbitrary non-zero "object" value (never dereferenced) or null
        lab::put32(self, 0xB4, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScrollArea_vf211(self, nullptr); });
    }
    g_child2 = nullptr;
}
