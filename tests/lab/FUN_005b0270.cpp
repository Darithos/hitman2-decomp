// Differential test: FUN_005b0270 (0x005B0270, __thiscall(src), RET 4) against the original code. `this` (block `self`, +8 = the sink object). The sink has a mock vtable: slot 3 (0xC, reset,
// no argument) is a NAKED pass-through (entry EAX = the sink's vtable pointer logged and returned unchanged / AL-patched / random: callee-EAX preload), slot 1 (4, add) takes one argument
// (the previous step's full EAX). `src` has slots 18 (0x48, begin) and 20 (0x50, step), both with one out-pointer argument (a 12-byte stack local: the mocks write all of it); slot 20 is a
// NAKED pass-through: its entry EAX is &local on the first call (a stack address differs between the two runs, so the mock logs / returns a TOKEN instead when EAX == the out pointer: a
// missing preload then shows as a log or return mismatch) and the vtable pointer of src on the later calls. it[0] = 0 about one time in three ends the loop. src == 0 is driven (EAX = the
// reset call's result in full).
#include "lab.h"
#include "../../src/engine/FUN_005b0270.cpp"

namespace {
uint32_t __cdecl MH3(uint32_t eaxIn, void* ecxIn) {
    lab::rec(3, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MockSink3() { __asm { push ecx
                                             push eax
                                             call MH3
                                             add  esp, 8
                                             ret } }
uint32_t __cdecl MH20(uint32_t eaxIn, void* ecxIn, uint32_t* out) {
    const uint32_t seen = (eaxIn == (uint32_t)(uintptr_t)out) ? 0x5EEDBEEFu : eaxIn;      // a stack address is not comparable between the two runs
    lab::rec(20, ecxIn, seen);
    const uint32_t r = lab::ret32();
    out[0] = (r % 3 == 0) ? 0u : (r | 1u);
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return seen;
        case 1: return (seen & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MockSrc20() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call MH20
                                             add  esp, 12
                                             ret  4 } }
uint32_t __fastcall M48(void* self, void*, uint32_t* out) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x005B0270, 92, FUN_005b0270) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B0270;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sink[0x20];
    alignas(16) uint8_t src[0x20];
    lab::MockVT vtSink, vtSrc;
    vtSink.set(3, (void*)&MockSink3);
    vtSink.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    vtSrc.set(18, (void*)&M48);
    vtSrc.set(20, (void*)&MockSrc20);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sink, sizeof sink);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sink, sizeof sink);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(sink, 0, vtSink.slot);
        lab::putp(src, 0, vtSrc.slot);
        lab::putp(self, 8, sink);
        void* s = (c.rng.below(6) == 0) ? nullptr : (void*)src;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::FUN_005b0270(self, nullptr, s); });
    }
}
