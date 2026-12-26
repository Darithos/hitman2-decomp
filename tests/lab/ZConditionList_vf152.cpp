// Differential test: ZConditionList_vf152 (0x0046BF00) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h): its slot 72 (rand(file,line), RET 8) is mocked
// and returns a scripted value. The sub-list at this+0x18 has a vtable with slot 5 (count, RET 0: a custom mock returning a scripted divisor, never 0) and slot 12 (the tail target, RET 4:
// a NAKED pass-through that returns its ENTRY EAX unchanged half of the time, so the original's EAX = the sub-list's vtable pointer must be preloaded by the reimplementation).
// The random value, the divisor and the argument are chosen per case so that x == a1 happens (the second division), with negative values and extremes (INT_MIN / -1 is avoided: it faults).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf152.cpp"

namespace {
int32_t g_cnt = 1, g_rnd = 0;
uint32_t __fastcall M5(void* self, void*) { lab::rec(5u, self); return (uint32_t)g_cnt; }
uint32_t __fastcall M72(void* self, void*, const void* file, uint32_t line) { lab::rec(72u, self, file, line); return (uint32_t)g_rnd; }
uint32_t __cdecl H12(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a1) {
    lab::rec(12u, self, a1, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock12() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H12
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0046BF00, 67, ZConditionList_vf152) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x0046BF00;
    lab::MockVT cvtA, cvtB;
    cvtA.set(5, (void*)&M5);
    cvtA.set(12, (void*)&Mock12);
    cvtB.set(5, (void*)&M5);
    cvtB.set(12, (void*)&Mock12);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t kidA[0x40];
    alignas(16) uint8_t kidB[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(kidA, sizeof kidA);
    sc.add(kidB, sizeof kidB);
    sys.declare(sc);
    sys.vt.set(72, (void*)&M72);
    static const int32_t cnts[] = {1, 2, 3, 4, 5, 7, 16, 100, 32768, -1, -2, -5, 0x7FFFFFFF, (int32_t)0x80000000};
    static const int32_t rnds[] = {0, 1, 2, 3, 0x7FFF, 0x7FFFFFFF, -1, -7, (int32_t)0x80000000, 100, 12345};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, kidA, sizeof kidA);
        lab::fill(c.rng, kidB, sizeof kidB);
        sys.fill(c.rng);
        lab::putp(kidA, 0, cvtA.slot);
        lab::putp(kidB, 0, cvtB.slot);
        lab::putp(self, 0x18, (i & 1) ? (void*)kidA : (void*)kidB);
        g_cnt = cnts[c.rng.below(sizeof cnts / sizeof cnts[0])];
        g_rnd = (c.rng.below(3) == 0) ? (int32_t)(c.rng.u32() & 0x7FFF) : rnds[c.rng.below(sizeof rnds / sizeof rnds[0])];
        if (g_cnt == -1 && g_rnd == (int32_t)0x80000000) g_rnd = 5;                 // INT_MIN / -1 faults (in both)
        const int32_t x = g_rnd % g_cnt;
        int32_t a1;
        switch (c.rng.below(4)) {
            case 0: case 1: a1 = x; break;                                           // equal: the second division
            case 2: a1 = x + 1; break;
            default: a1 = (int32_t)c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZConditionList_vf152(self, nullptr, a1); });
    }
}
