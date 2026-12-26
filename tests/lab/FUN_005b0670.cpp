// Differential test: FUN_005b0670 (0x005B0670, __thiscall(stream), RET 4) against the original code. `this` = count at +8, record array (8-byte records) at +4. The stream has a mock vtable:
// slot 6 (0x18, no argument) is a NAKED pass-through returning 1 / its entry EAX (the vtable pointer, != 1) / (entry EAX with AL = 1: a full-EAX compare must not take it) / small values;
// slot 1 (4, one argument) is a NAKED pass-through: in the write mode its result is ignored, in the read mode it must be a writable pointer, so it returns the entry EAX (every record's
// second value is a pointer into the scratch block) or another scratch pointer. The mocks log their entry EAX (the callee-EAX preload). Counts 0..4; the scratch block is compared.
#include "lab.h"
#include "../../src/engine/FUN_005b0670.cpp"

namespace {
alignas(16) uint8_t g_scratch[0x80];
uint32_t __cdecl MH6(uint32_t eaxIn, void* ecxIn) {
    lab::rec(6, ecxIn, eaxIn);
    switch (lab::ret32() % 5) {
        case 0: case 1: return 1u;
        case 2: return eaxIn;
        case 3: return (eaxIn & 0xFFFFFF00u) | 1u;
        default: return lab::ret32() % 3;
    }
}
__declspec(naked) void MockS6() { __asm { push ecx
                                          push eax
                                          call MH6
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl MH1(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(1, ecxIn, a, eaxIn);
    if (lab::ret32() % 2) return eaxIn;
    return (uint32_t)(uintptr_t)(g_scratch + 4 * (lab::ret32() % 16));
}
__declspec(naked) void MockS1() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call MH1
                                          add  esp, 12
                                          ret  4 } }
}

LAB_TEST(0x005B0670, 86, FUN_005b0670) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B0670;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t recs[0x40];
    alignas(16) uint8_t strm[0x20];
    lab::MockVT vt;
    vt.set(6, (void*)&MockS6);
    vt.set(1, (void*)&MockS1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(strm, sizeof strm);
    sc.add(g_scratch, sizeof g_scratch);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, g_scratch, sizeof g_scratch);
        lab::putp(strm, 0, vt.slot);
        const uint32_t cnt = (i < 5) ? (uint32_t)i : c.rng.below(5);            // 0..4 records
        lab::putp(self, 4, recs);
        lab::put32(self, 8, cnt);
        for (uint32_t r = 0; r < 8; ++r) lab::putp(recs, r * 8 + 4, g_scratch + 4 * c.rng.below(16));   // value1 = a writable scratch pointer
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::FUN_005b0670(self, nullptr, strm); });
    }
}
