// Differential test: ZCubeGrid_vf111 (0x00438B80) against the original code. Lab v2: the direct call 0x0043C870 (a `mov eax,[ecx]; jmp [eax+0x4c]` thunk to virtual slot 19; as a
// callee it is __thiscall with one stack dword) is mocked, and the virtual call at slot 46 (0xB8) goes through mock vtables. The first mock sometimes swaps the object's vtable
// pointer for a second table, so the test proves the vtable pointer is RE-READ after the first call (the two tables log different slot numbers). The slot-46 mock returns a scripted
// full 32-bit value (junk in the upper bytes included), compared in full: EAX of the function is the result of that LAST call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCubeGrid_vf111.cpp"

namespace {
lab::MockVT* g_vtB;
uint32_t __fastcall ZCubeGrid_vf111_M43C870(void* self, void*, uint32_t arg) {
    lab::rec(0x0043C870, self, arg);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB->slot);               // the object switches to the other vtable during the first call
    return lab::ret32();
}
}

LAB_TEST(0x00438B80, 29, ZCubeGrid_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                  // RET 4; EAX = result of the virtual call at slot 46
    const Fn original = (Fn)0x00438B80;
    lab::MockVT vtA, vtB;
    g_vtB = &vtB;
    vtA.set(46, (void*)&lab::MockU32<46, uint32_t>::fn);                 // 1 stack dword (the constant 1), RET 4
    vtB.set(46, (void*)&lab::MockU32<0x146, uint32_t>::fn);              // same, but logs 0x146 so a call through the wrong table shows
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&ZCubeGrid_vf111_M43C870);
    cm.sites({0x00438B88});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                    // two different `this` objects: ECX of both calls must be the object
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vtA.slot);
        lab::putp(obj[1], 0, vtA.slot);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); },
                  [&] { return h2::impl::ZCubeGrid_vf111(self, nullptr, arg); });
    }
}
