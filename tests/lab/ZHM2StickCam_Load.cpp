// Differential test: ZHM2StickCam_Load (0x004F5370). 0x004EAC60 (base Load, __thiscall, one stack argument, RET 4) and 0x0042BDE0 (operator>>, __thiscall, one stack argument = the ADDRESS of the
// field, RET 4) are mocked; slot 41 of this's vtable (the original reads [this], `mov eax,[esi]`, and calls [eax+0xA4] with no stack argument) is a NAKED mock that logs ECX and the entry EAX
// and sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX: a missing EAX preload in the reimplementation shows up in the call log and in the result.
// EAX = (r & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2StickCam_Load.cpp"

namespace {
uint32_t sl_Res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sl_H41(uint32_t eaxIn, void* ecxIn) { lab::rec(41, ecxIn, eaxIn); return sl_Res(eaxIn); }
__declspec(naked) void sl_M41() { __asm { push ecx
                                          push eax
                                          call sl_H41
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x004F5370, 73, ZHM2StickCam_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F5370;
    lab::CallMocks cm;
    cm.mock(0x004EAC60, (void*)&lab::MockU32<0x004EAC60, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004F5379, 0x004F5387, 0x004F5395, 0x004F53A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(41, (void*)&sl_M41);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t ar[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::ZHM2StickCam_Load(self, nullptr, ar); });
    }
}
