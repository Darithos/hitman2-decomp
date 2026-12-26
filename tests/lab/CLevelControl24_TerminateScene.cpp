// Differential test: CLevelControl24_TerminateScene (0x004FC1B0, thiscall, no stack argument, plain RET). Global fixture g_pSysInterface (lab::SysIf). `this` has a mock vtable: slot 51 (no
// stack argument; a NAKED partial-EAX mock: AL = 0 about a third of the time, upper bits = entry EAX / random) so the early exit and the EAX preload (entry EAX = the vtable pointer) are
// checked. 0x0041CD00 (site 0x004FC1CB, no stack argument) and 0x0041CC70 (sites 0x004FC1EB and 0x004FC223, one stack argument, RET 4) are NAKED pass-throughs that log ECX / the argument /
// the entry EAX and return the entry EAX unchanged / AL replaced / random (so the EAX chain and the AL-only write of `mov al,[this+0x256]` are observable). 0x00422260 (site 0x004FC1FD, reads
// no ECX) returns the global-com mock object whose slot 8 (two stack arguments, RET 8) is a plain mock. Byte this+0x256 is zero in half of the iterations. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CLevelControl24_TerminateScene.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_o; }
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H51(void* ecxIn, uint32_t eaxIn) {
    lab::rec(51, ecxIn, eaxIn);
    const uint32_t x = lab::ret32();
    const uint32_t al = (x % 3 == 0) ? 0u : (1u + ((x >> 8) % 255u));
    return ((x & 0x10000u) ? eaxIn : (lab::ret32() | 0u)) & 0xFFFFFF00u | al;
}
__declspec(naked) void M51() { __asm { push edx
                                       push eax
                                       push ecx
                                       call H51
                                       add  esp, 8
                                       pop  edx
                                       ret } }
uint32_t __cdecl HCD00(void* ecxIn, uint32_t eaxIn) { lab::rec(0x0041CD00, ecxIn, eaxIn); return Leak(eaxIn); }
__declspec(naked) void MCD00() { __asm { push edx
                                         push eax
                                         push ecx
                                         call HCD00
                                         add  esp, 8
                                         pop  edx
                                         ret } }
uint32_t __cdecl HCC70(void* ecxIn, uint32_t eaxIn, uint32_t a) { lab::rec(0x0041CC70, ecxIn, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void MCC70() { __asm { push edx
                                         push dword ptr [esp + 8]
                                         push eax
                                         push ecx
                                         call HCC70
                                         add  esp, 12
                                         pop  edx
                                         ret  4 } }
} // namespace

LAB_TEST(0x004FC1B0, 122, CLevelControl24_TerminateScene) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FC1B0;
    lab::CallMocks cm;
    cm.mock(0x0041CD00, (void*)&MCD00);
    cm.mock(0x0041CC70, (void*)&MCC70);
    cm.mock(0x00422260, (void*)&M422260);
    cm.sites({0x004FC1CB, 0x004FC1EB, 0x004FC1FD, 0x004FC223});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtSelf, vtO;
    vtSelf.set(51, (void*)&M51);
    vtO.set(8, (void*)&lab::MockU32<8, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(o, 0, vtO.slot);
        if (i % 2 == 0) self[0x256] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl24_TerminateScene(self, nullptr); });
    }
}
