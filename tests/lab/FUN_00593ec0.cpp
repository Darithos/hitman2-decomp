// Differential test: FUN_00593ec0 (0x00593EC0, __thiscall without stack argument, plain RET) against the original code. this (a 0x1000-byte block) holds the counts at +0x88 / +0x8C (-1..3: 0 and negative skip a
// loop), the transform object at +0x84 (MockVT: slot 34, one stack argument = the address of the 12-byte stack vector: the mock logs the three dwords it is given and overwrites them with scripted values), and
// the record arrays (random bytes at +0xA68-8.. and +0xBDC-8..). 0x00597F90 (__thiscall RET 4, ECX = the slot's address inside this, argument = &v: the mock logs the three dwords; mocked at sites 0x00593F0F
// and 0x00593F6E). The stack vector's address is never logged. EAX = the last count loaded ([this+0x8C]), compared in full.
// LIMIT: the real transform / update routines are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00593ec0.cpp"

namespace {
uint32_t __fastcall k3ec0_s34(void* self, void*, uint32_t* v) {
    lab::rec(34, self, v[0], v[1], v[2]);
    v[0] = lab::ret32(); v[1] = lab::ret32(); v[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall k3ec0_Upd(void* self, void*, const uint32_t* v) { lab::rec(0x00597F90, self, v[0], v[1], v[2]); return lab::ret32(); }
}

LAB_TEST(0x00593EC0, 207, FUN_00593ec0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00593EC0;
    lab::CallMocks cm;
    cm.mock(0x00597F90, (void*)&k3ec0_Upd);
    cm.sites({0x00593F0F, 0x00593F6E});
    if (!cm.ok()) c.fail("call mocks not set up");
    static alignas(16) uint8_t self[0x1000];
    alignas(16) uint8_t Tr[0x20];
    lab::MockVT vtT;
    vtT.set(34, (void*)&k3ec0_s34);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(Tr, sizeof Tr);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, Tr, sizeof Tr);
        lab::putp(Tr, 0, vtT.slot);
        lab::putp(self, 0x84, Tr);
        lab::put32(self, 0x88, (uint32_t)((int)c.rng.below(5) - 1));
        lab::put32(self, 0x8C, (uint32_t)((int)c.rng.below(5) - 1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr); }, [&] { return h2::impl::FUN_00593ec0(self, nullptr); });
    }
}
