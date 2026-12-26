// Differential test: FUN_00565680 (0x00565680, __thiscall, one stack argument, RET 4): ZBoid wrapper (this+0x14 = the boid). Slots 167 (+0x29C) and 168 (+0x2A0) of the boid are MockPtr mocks that
// return null or one of two test objects (so every branch runs: first getter null, second getter null, slot 6 non-zero, slot 6 zero and the fall-through to the first getter). Slot 6 (+0x18, one
// stack argument, RET 4) of the two objects is a NAKED EAX pass-through mock: the original enters it with EAX = ECX (the object), it returns that EAX unchanged / with only AL replaced / a full random
// value / zero, so a missing preload thunk fails. The full EAX is compared, with the call log (slot, this, argument).
#include "lab.h"
#include "../../src/engine/FUN_00565680.cpp"

namespace {
uint32_t __cdecl sre565680_H6(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(6, ecxIn, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                  // returns without writing EAX (EAX = the object, non-zero)
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        case 2: return lab::ret32();                                           // full EAX
        default: return 0u;                                                    // zero: drives the fall-through
    }
}
__declspec(naked) void sre565680_M6() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call sre565680_H6
                                                add  esp, 12
                                                ret  4 } }
uint32_t __fastcall sre565680_G167(void* self, void*) { lab::rec(167, self); return lab::get32(self, 0x5C); }   // the real getter: mov eax,[ecx+0x5C]
uint32_t __fastcall sre565680_G168(void* self, void*) { lab::rec(168, self); return lab::get32(self, 0x60); }   // mov eax,[ecx+0x60]
} // namespace

LAB_TEST(0x00565680, 94, FUN_00565680) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00565680;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t boid[0x80];
    alignas(16) uint8_t oA[0x20], oB[0x20];
    lab::MockVT bvt, ovt;
    bvt.set(167, (void*)&sre565680_G167);                      // vtable 0x00654CA8 (ZBoid) slots; no stack arguments
    bvt.set(168, (void*)&sre565680_G168);
    ovt.set(6, (void*)&sre565680_M6);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(boid, sizeof boid);
    sc.add(oA, sizeof oA);
    sc.add(oB, sizeof oB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, boid, sizeof boid);
        lab::fill(c.rng, oA, sizeof oA);
        lab::fill(c.rng, oB, sizeof oB);
        lab::putp(self, 0x14, boid);
        lab::putp(boid, 0, bvt.slot);
        lab::putp(oA, 0, ovt.slot);
        lab::putp(oB, 0, ovt.slot);
        const void* const choice[3] = {nullptr, oA, oB};
        lab::putp(boid, 0x5C, choice[c.rng.u32() % 3]);
        lab::putp(boid, 0x60, choice[c.rng.u32() % 3]);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00565680(self, nullptr, a); });
    }
}
