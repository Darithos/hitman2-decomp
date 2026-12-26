// Differential test: ZHM2LookAroundCam_Load (0x004EE980) against the original code. __thiscall, one stack argument (the stream), RET 4.
// Direct callees: 0x004EAC60 (__thiscall(this, stream), RET 4: the base camera load) and the stream helpers 0x0042BDE0 / 0x0042BE20 / 0x0042BEA0 (__thiscall on the stream, one
// destination pointer, RET 4): mocks log ECX and the argument, the stream mocks write a scripted dword through the pointer. Virtual slot 41 (+0xA4) of `this`, no stack argument
// (RET 0): a naked pass-through mock that half of the time returns its entry EAX (callee-EAX rule) and otherwise a scripted value. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2LookAroundCam_Load.cpp"

namespace {
template <uint32_t A>
uint32_t __fastcall ZHM2LookAroundCam_Load_M(void* self, void*, void* dst) {
    lab::rec(A, self, dst);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl ZHM2LookAroundCam_Load_H41(void* ecxv, uint32_t eaxIn) {
    lab::rec(41, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void ZHM2LookAroundCam_Load_M41() {
    __asm {
        push eax
        push ecx
        call ZHM2LookAroundCam_Load_H41
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x004EE980, 373, ZHM2LookAroundCam_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EE980;
    lab::CallMocks cm;
    cm.mock(0x004EAC60, (void*)&lab::MockU32<0x004EAC60, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&ZHM2LookAroundCam_Load_M<0x0042BDE0>);
    cm.mock(0x0042BE20, (void*)&ZHM2LookAroundCam_Load_M<0x0042BE20>);
    cm.mock(0x0042BEA0, (void*)&ZHM2LookAroundCam_Load_M<0x0042BEA0>);
    cm.sites({0x004EE98B, 0x004EE999, 0x004EE9A7, 0x004EE9B5, 0x004EE9C3, 0x004EE9CB, 0x004EE9D3, 0x004EE9E1, 0x004EE9EF, 0x004EE9FD, 0x004EEA0B, 0x004EEA19, 0x004EEA27,
              0x004EEA35, 0x004EEA43, 0x004EEA51, 0x004EEA5F, 0x004EEA6D, 0x004EEA7B, 0x004EEA89, 0x004EEA97, 0x004EEAA5, 0x004EEAB3, 0x004EEAC1, 0x004EEACF, 0x004EEADD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240], stream[0x20];
    lab::MockVT vt;
    vt.set(41, (void*)&ZHM2LookAroundCam_Load_M41);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2LookAroundCam_Load(self, nullptr, stream); });
    }
}
