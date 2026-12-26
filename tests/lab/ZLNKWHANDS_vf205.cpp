// Differential test: ZLNKWHANDS_vf205 (0x00483EE0, CalcAnimRemapNames) against the original code.
//   0x00471690  direct call, __thiscall, RET (no stack args): MockU32 (logs ECX)
//   slot 206    this->vf206(name), RET 4 (0x00471680 -> slot 130 = 0x0047C630 GetAnim, RET 4, for every class of the family): naked pass-through mock that
//               returns its ENTRY EAX one time in four (callee-EAX rule: the reimplementation must enter it with the original's EAX), else an anim pointer
//               or null from g_retPtrs. The two anim blocks are in the Scene (their +0x7C flags are ANDed), and so is the mock vtable: a passed-through
//               vtable pointer stored in this+0x23D / 0x241 makes both sides AND the vtable's dword 31.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf205.cpp"

namespace {
uint32_t __fastcall ZLNKWHANDS_vf205_H206(void* self, void*, uint32_t name, uint32_t eaxIn) {
    lab::rec(206, self, name);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;
    return (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void ZLNKWHANDS_vf205_M206() {     // __thiscall(this, name), RET 4
    __asm {
        push eax                        // eaxIn
        push dword ptr [esp + 8]        // name
        xor  edx, edx
        call ZLNKWHANDS_vf205_H206      // __fastcall: pops its two stack args
        ret  4
    }
}
} // namespace

LAB_TEST(0x00483EE0, 1046, ZLNKWHANDS_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00483EE0;
    static lab::MockVT vt;
    vt.set(206, (void*)&ZLNKWHANDS_vf205_M206);
    lab::CallMocks cm;
    cm.mock(0x00471690, (void*)&lab::MockU32<0x00471690>::fn);
    cm.sites({0x00483EE4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x320];
    alignas(16) static uint8_t animA[0x80];
    alignas(16) static uint8_t animB[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(animA, sizeof animA);
    sc.add(animB, sizeof animB);
    sc.add(&vt, sizeof vt);
    lab::g_retPtrs = {animA, animB, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, animA, sizeof animA);
        lab::fill(c.rng, animB, sizeof animB);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf205(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
