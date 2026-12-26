// Differential test: FUN_005f1aa0 (0x005F1AA0, __thiscall(a1, a2), RET 8) against the original code. this+0x63BD = the old buffer (null or an object with a mock vtable, slot 27 = MockU32, no argument),
// this+0x49 -> format descriptor (+0xC, +0x10 (4 or random), +0x1C), this+8 -> block whose +0xA274 points at the device object; this+0x31 is 1 or something else (selects slot 19 or slot 14 of the
// device, four stack arguments: NAKED pass-through mocks that log them and return the entry EAX / AL-patched / zero / random, so the original's entry-EAX (the first argument [this+0x10] on the
// slot-19 path, the descriptor word [d+0x1C] on the slot-14 path) is compared through the result: both outcomes (zero = failure path) are driven). 0x005FA3C0 (__thiscall, two arguments, RET 8; site
// 0x005F1AD4) and the parameterless getters 0x00629620 / 0x00629630 (plain RET, they write EAX: `mov eax,[global]` / `mov eax,imm`; sites 0x005F1B22 / 0x005F1B27) are logging mocks (the getters
// are __cdecl no-argument functions). EAX = (result & 0xFFFFFF00) | 1 on success, (0x00629630 result & 0xFFFFFF00) on failure, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f1aa0.cpp"

namespace {
uint32_t k1aa0_res(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl k1aa0_H(uint32_t eaxIn, void* ecx, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(slot, ecx, a, b, c, d); return k1aa0_res(eaxIn); }
__declspec(naked) void k1aa0_M19() { __asm { push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push 19
                                            push ecx
                                            push eax
                                            call k1aa0_H
                                            add  esp, 28
                                            ret  16 } }
__declspec(naked) void k1aa0_M14() { __asm { push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push dword ptr [esp + 16]
                                            push 14
                                            push ecx
                                            push eax
                                            call k1aa0_H
                                            add  esp, 28
                                            ret  16 } }
uint32_t __cdecl k1aa0_G1() { lab::rec(0x00629620, nullptr); return lab::ret32(); }
uint32_t __cdecl k1aa0_G2() { lab::rec(0x00629630, nullptr); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F1AA0, 150, FUN_005f1aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F1AA0;
    lab::CallMocks cm;
    cm.mock(0x005FA3C0, (void*)&lab::MockU32<0x005FA3C0, uint32_t, uint32_t>::fn);
    cm.mock(0x00629620, (void*)&k1aa0_G1);
    cm.mock(0x00629630, (void*)&k1aa0_G2);
    cm.sites({0x005F1AD4, 0x005F1B22, 0x005F1B27});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x6500];
    alignas(16) uint8_t oldb[0x20];
    alignas(16) uint8_t desc[0x40];
    alignas(16) uint8_t eng[0xA300];
    alignas(16) uint8_t dev[0x20];
    lab::MockVT ovt, dvt;
    ovt.set(27, (void*)&lab::MockU32<27>::fn);
    dvt.set(19, (void*)&k1aa0_M19);
    dvt.set(14, (void*)&k1aa0_M14);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oldb, sizeof oldb);
    sc.add(desc, sizeof desc);
    sc.add(eng, sizeof eng);
    sc.add(dev, sizeof dev);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldb, sizeof oldb);
        lab::fill(c.rng, desc, sizeof desc);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, dev, sizeof dev);
        lab::putp(oldb, 0, ovt.slot);
        lab::putp(dev, 0, dvt.slot);
        lab::putp(eng, 0xA274, dev);
        lab::put32(self, 0x63BD, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)oldb);
        lab::putp(self, 0x49, desc);
        lab::putp(self, 8, eng);
        lab::put32(self, 0x31, c.rng.below(2) ? 1u : c.rng.u32());
        lab::put32(desc, 0x10, c.rng.below(2) ? 4u : c.rng.u32());
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); },
                  [&] { return h2::impl::FUN_005f1aa0(self, nullptr, a1, a2); });
    }
}
