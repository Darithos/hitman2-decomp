// Differential test: FUN_005ee4e0 (0x005EE4E0) against the original code (__thiscall, one stack argument, RET 4; the flag-clear path returns the caller's EAX with AL = 0, so the original is
// called through lab::EaxThunk and `entryEax` is passed to the reimplementation): when [this+0x486D] != 0, spin on vf94 (AL), call 0x005EFA80 (mocked at its site 0x005EE500: returns a write
// block), write two command records through [this+0x48AB] and return vf80's result.
//  * slot 94 and slot 80 mocks are NAKED pass-throughs (callee-EAX rule): they log ECX, EAX (and EDX for slot 80 = the vtable pointer) and return the entry EAX unchanged / with only AL replaced /
//    random. slot 94 is only tested on AL, so its spin ends when AL != 0.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ee4e0.cpp"

namespace {
uint32_t sne4_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sne4_H94(void* ecxv, uint32_t eaxIn) { lab::rec(94, ecxv, eaxIn); const uint32_t r = sne4_res(eaxIn); return (lab::ret32() & 1) ? ((r & 0xFFFFFF00u) | 1u) : r; }
uint32_t __cdecl sne4_H80(void* ecxv, uint32_t eaxIn, uint32_t edxIn) { lab::rec(80, ecxv, eaxIn, edxIn); return sne4_res(eaxIn); }
__declspec(naked) void sne4_M94() { __asm { push eax
                                            push ecx
                                            call sne4_H94
                                            add  esp, 8
                                            ret } }
__declspec(naked) void sne4_M80() { __asm { push edx
                                            push eax
                                            push ecx
                                            call sne4_H80
                                            add  esp, 12
                                            ret } }
} // namespace

LAB_TEST(0x005EE4E0, 94, FUN_005ee4e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005EE4E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005EFA80, (void*)&lab::MockPtr<0x005EFA80>::fn);
    cm.sites({0x005EE500});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(94, (void*)&sne4_M94);
    vt.set(80, (void*)&sne4_M80);
    alignas(16) uint8_t self[0x4A00];
    alignas(16) uint8_t blk[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(5) == 0) self[0x486D] = 0;
        else if (self[0x486D] == 0) self[0x486D] = 1 + (uint8_t)c.rng.below(255);
        lab::g_retPtrs.clear();
        for (auto& b : blk) lab::g_retPtrs.push_back(b);
        const uint32_t k = c.rng.u32(), a = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ee4e0(self, k, a); });
    }
}
