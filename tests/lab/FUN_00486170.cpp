// Differential test: FUN_00486170 (0x00486170) against the original code (__thiscall, 1 stack argument, RET 4).
// - the direct callee 0x005BCC50 (__thiscall, RET 4, reads ECX first) is mocked at its site 0x00486183 by a __fastcall mock that does what the
//   real one does (copies the dwords +0x30 / +0x34 / +0x38 of its ECX object to out[0..2], read from its bytes) and logs ECX and out;
// - slot 34 (+0x88) of the object [this+4] is a NAKED pass-through mock (pops 4) that logs ECX, its entry EAX and out, and returns its entry EAX,
//   a partial write of it, or a random value (the callee-EAX rule: fails when ours does not enter the slot with EAX = the vtable pointer);
// - cases: [this+4] = 0 (EAX 0), an object, and out = this (the copy replaces [this+4] with the source's +0x34, another object: the re-read
//   after the call is visible in the receiver logged by slot 34).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00486170.cpp"

namespace {
uint32_t __fastcall t00486170_M5BCC50(void* src, void*, void* out) {
    lab::rec(0x005BCC50u, src, (uint32_t)(uintptr_t)out);
    lab::put32(out, 0, lab::get32(src, 0x30));
    lab::put32(out, 4, lab::get32(src, 0x34));
    lab::put32(out, 8, lab::get32(src, 0x38));
    return lab::ret32();
}
uint32_t __cdecl t00486170_H34(uint32_t eaxIn, void* ecxIn, uint32_t out) {
    lab::rec(0xB0000022u, ecxIn, eaxIn, out);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t00486170_M34() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call t00486170_H34
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00486170, 41, FUN_00486170) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00486170;
    lab::CallMocks cm;
    cm.mock(0x005BCC50, (void*)&t00486170_M5BCC50);
    cm.sites({0x00486183});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt1, vt2;
    vt1.set(34, (void*)&t00486170_M34);
    vt2.set(34, (void*)&t00486170_M34);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t o1[0x20], o2[0x20];
    alignas(16) uint8_t src[0x40];
    alignas(16) uint8_t outb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(src, sizeof src);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, outb, sizeof outb);
        lab::putp(o1, 0, vt1.slot);
        lab::putp(o2, 0, vt2.slot);
        lab::putp(o1, 8, src);
        lab::putp(o2, 8, src);
        lab::putp(src, 0x34, o2);
        void* out = outb + c.rng.below(8);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 4, 0); break;                     // no object: EAX 0
            case 1: lab::putp(self, 4, o1); out = self; break;         // out = this: [this+4] becomes o2 before the re-read
            default: lab::putp(self, 4, o1); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_00486170(self, nullptr, out); });
    }
}
