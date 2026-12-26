// Differential test: ZBUTTON_vf183 (0x004BED00) against the original code. EAX is compared in full on all three exits:
//   * this->0xA4 == 1: the caller's EAX on entry (lab::EaxThunk supplies a random K; ours gets it as `entryEax`);
//   * this->0x70 == 0x20 / 2: the value loaded from this->0x70;
//   * otherwise: the result of the base call 0x004BFAE0 (ZCONTROL_vf183, __thiscall, 1 stack arg, RET 4). That callee sometimes returns WITHOUT writing EAX (its own
//     this->0x70 == 0x20 -> bare `ret 4`), handing back the EAX it was entered with = the vf210 result: the mock is a naked function that does the same half of the time
//     (and otherwise returns a scripted value), so a C++ call that does not preload EAX is caught.
// vtable slot 210 is a mock method (logs this + its argument, scripted result). The first/second field reads (+0xB0 / +0xAC) pick the right argument.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/ZBUTTON_vf183.cpp"

namespace {
uint32_t __cdecl H4BFAE0(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x004BFAE0, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                  // returns without writing EAX: the caller's EAX stays
    return lab::ret32();
}
__declspec(naked) void M4BFAE0() {          // __thiscall, one stack argument, RET 4; calls H4BFAE0(ecx, eax, arg) and returns its result
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4BFAE0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BED00, 94, ZBUTTON_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BED00);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(210, (void*)&lab::MockU32<210, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004BFAE0, (void*)&M4BFAE0);
    cm.sites({0x004BED36, 0x004BED54});                                       // both `call 0x004bfae0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(5)) { case 0: lab::put32(self, 0xA4, 1); break; case 1: lab::put32(self, 0xA4, 0); break; case 2: lab::put32(self, 0xA4, 0x100); break; default: break; }
        switch (c.rng.below(6)) { case 0: lab::put32(self, 0x70, 0x20); break; case 1: lab::put32(self, 0x70, 2); break; case 2: lab::put32(self, 0x70, 0); break;
                                  case 3: lab::put32(self, 0x70, 0x22); break; default: break; }              // 0x22 = 0x20|2 (neither exact value)
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(4)) { case 0: a1 &= 0xFFFFFF00u; break; case 1: a1 = (a1 & 0xFFFFFF00u) | 1u; break; case 2: a1 = 0; break; default: break; }
        const uint32_t k = c.rng.u32();                                       // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZBUTTON_vf183(self, k, a1); });
    }
}
