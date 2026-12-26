// Differential test: ZHM2ItemTemplateWeapon_vf110 (0x00503E70) against the original code. Lab v2: the direct calls 0x00474FF0 and 0x005BF900 are mocked.
// EAX is compared in full:
//  * 0x00474FF0 returns a random full EAX (the value that is in EAX when the original calls 0x005BF900);
//  * 0x005BF900 is a naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), and otherwise a full random
//    EAX. In the partial case the result is only right if the entry EAX was the 0x00474FF0 result (the preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemTemplateWeapon_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00503E70, 22, ZHM2ItemTemplateWeapon_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00503E70;
    lab::CallMocks cm;
    cm.mock(0x00474FF0, (void*)&lab::MockU32<0x00474FF0, void*>::fn);   // __thiscall callee, 1 stack arg (the argument object); its result is the entry EAX of 0x005BF900
    cm.mock(0x005BF900, (void*)&M5BF900);                               // __thiscall callee on the argument object, no stack args; may return the entry EAX with only AL replaced
    cm.sites({0x00503E76, 0x00503E7D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZHM2ItemTemplateWeapon_vf110(self, nullptr, arg); });
    }
}
