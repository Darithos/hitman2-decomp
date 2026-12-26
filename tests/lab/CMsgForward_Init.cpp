// Differential test: CMsgForward_Init (0x00488000). __thiscall, two stack arguments (the first unused, the second the stream), RET 8. Two paths on [this+8]&2. Global g_pSysInterface (pointer fixture).
// Direct callees: 0x005C1430 (no stack arg, full EAX), 0x00424330 (1 arg, full EAX), 0x005C1530 (no stack arg, NAKED mock: returns its entry EAX with only AX replaced / unchanged / random),
// 0x00424310 (1 arg, NAKED pass-through). Slot 9 of the object at this+0x6E is a NAKED pass-through too (no stack arg), so a missing EAX preload shows up. The original is entered through lab::EaxThunk
// with a random EAX K, passed as entryEax. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/CMsgForward_Init.cpp"

namespace {
uint32_t soe_00488000_part(uint32_t eaxIn, bool wordOnly) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & (wordOnly ? 0xFFFF0000u : 0xFFFFFF00u)) | (lab::ret32() & (wordOnly ? 0xFFFFu : 0xFFu));
        default: return lab::ret32();
    }
}
uint32_t __cdecl soe_00488000_H1530(uint32_t eaxIn, void* ecxIn) { lab::rec(0x005C1530, ecxIn, eaxIn); return soe_00488000_part(eaxIn, true); }
uint32_t __cdecl soe_00488000_H4310(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0x00424310, ecxIn, a, eaxIn); return soe_00488000_part(eaxIn, false); }
uint32_t __cdecl soe_00488000_H9(uint32_t eaxIn, void* ecxIn) { lab::rec(9, ecxIn, eaxIn); return soe_00488000_part(eaxIn, false); }
__declspec(naked) void soe_00488000_M1530() { __asm { push ecx
                                                     push eax
                                                     call soe_00488000_H1530
                                                     add  esp, 8
                                                     ret } }
__declspec(naked) void soe_00488000_M4310() { __asm { push dword ptr [esp + 4]
                                                     push ecx
                                                     push eax
                                                     call soe_00488000_H4310
                                                     add  esp, 12
                                                     ret  4 } }
__declspec(naked) void soe_00488000_M9() { __asm { push ecx
                                                  push eax
                                                  call soe_00488000_H9
                                                  add  esp, 8
                                                  ret } }
} // namespace

LAB_TEST(0x00488000, 95, CMsgForward_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    lab::EaxThunk th(0x00488000);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x005C1530, (void*)&soe_00488000_M1530);
    cm.mock(0x00424310, (void*)&soe_00488000_M4310);
    cm.sites({0x00488010, 0x00488024, 0x0048802B, 0x0048804D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(9, (void*)&soe_00488000_M9);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        if (c.rng.u32() & 1) self[8] |= 2; else self[8] &= ~2;
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::CMsgForward_Init(self, k, a1, stream); });
    }
}
