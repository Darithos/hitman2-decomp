// Differential test: FUN_004118f0 (0x004118F0, plain RET, __thiscall) against the original. 0x005CD590 (a 6-byte import thunk for DirectInput8Create: __stdcall, 5 stack arguments; site 0x00411910) is
// mocked: it logs the arguments, writes a random dword through the out-pointer (this+0x2A) and returns a random HRESULT (negative about a third of the time). 0x00411940 (__thiscall, no stack argument;
// site 0x0041191B) is a NAKED EAX pass-through (entry EAX = the HRESULT comes back unchanged / with only AL replaced / random). g_pSysInterface (read, +0x7CC) is the lab::SysIf fixture and 0x006A5BD8
// (written) is declared. EAX is compared in full: only AL is written by the original (xor al,al / mov al,1), bits 8..31 come from the callee / the HRESULT.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004118f0.cpp"

namespace {
uint32_t __stdcall F118F0_MockApi(uint32_t hinst, uint32_t ver, uint32_t iid, uint32_t* ppv, uint32_t outer) {
    lab::rec(0x005CD590, nullptr, hinst, ver, iid, ppv, outer);
    *ppv = lab::ret32();
    uint32_t r = lab::ret32();
    if (r % 3 == 0) r |= 0x80000000u; else r &= 0x7FFFFFFFu;
    return r;
}
uint32_t __cdecl F118F0_H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x00411940, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F118F0_M1940() { __asm { push ecx
                                                push eax
                                                call F118F0_H
                                                add  esp, 8
                                                ret } }
}

LAB_TEST(0x004118F0, 66, FUN_004118f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004118F0;
    lab::CallMocks cm;
    cm.mock(0x005CD590, (void*)&F118F0_MockApi);
    cm.mock(0x00411940, (void*)&F118F0_M1940);
    cm.sites({0x00411910, 0x0041191B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.global(0x006A5BD8, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004118f0(self, nullptr); });
    }
}
