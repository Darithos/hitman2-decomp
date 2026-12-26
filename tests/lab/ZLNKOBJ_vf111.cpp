// Differential test: ZLNKOBJ_vf111 (0x0047C4C0) against the original code. Lab v2: the direct call 0x0043C870 is mocked (tests/lab/callmock.h).
// Slot 115 of the other object answers AL = 0/1 with random junk in bits 8..31: the zero case returns that whole EAX, the non-zero case returns vf176's result.
//
// EAX at the virtual calls (review fix, eax audit): the original calls other.vf115 with EAX = other's vtable pointer and this.vf176(other) with EAX = the vf115 RESULT; real vf176
// methods (0x0047C500, ...) can return without writing EAX, which hands the caller's EAX back. Both slot mocks are NAKED pass-through stubs (the EAX at the call is handed to a
// handler): slot 115 returns a bool in AL with junk above (three times in four; otherwise it returns WITHOUT touching EAX, so AL = the low byte of the vtable pointer); slot 176 about
// one call in four returns WITHOUT touching EAX, one in four writes only AL, the rest return a full scripted EAX. The full 32-bit EAX is compared, so a plain C++ call (EAX = whatever
// the compiler held) is detected, and so is a wrong EAX hand-over.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf111.cpp"

namespace {
uint32_t __cdecl H115(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(115, self, a[0]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // bare ret: EAX = the vtable pointer, AL = its low byte
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t __cdecl H176(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(176, self, a[0]);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                    // bare ret: the caller's EAX comes back
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);           // only AL written
    default: return lab::ret32();                                            // EAX fully written
    }
}
__declspec(naked) void M115() {            // RET 4
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M176() {            // RET 4
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H176
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0047C4C0, 49, ZLNKOBJ_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0047C4C0;
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    vt.set(176, (void*)&M176);
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x0047C4C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vt.slot);
        lab::putp(other, 0, vt.slot);
        void* const arg = (c.rng.below(8) == 0) ? (void*)self : (void*)other;          // also the aliased case other == this
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZLNKOBJ_vf111(self, nullptr, arg); });
    }
}
