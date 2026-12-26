// Differential test: ZScrollArea_vf202 (0x004C21D0) against the original code. Global fixture: g_pSysInterface (sysif.h): only +0x98 (the engine block, ECX of the direct call 0x00424310) is used.
// EAX is compared in full. Exits driven: +0xA4 == 0 (EAX = 0); GeomPtrToRef(0x00424310, mocked) != ref (EAX = its result with AL cleared); the long path.
// Mocks:
//  * 0x00424310 (__thiscall, one arg, RET 4): returns the value the test scripted (s_geomRet) so that `== ref` happens in most cases.
//  * 0x005A145C (__ftol: ST0 -> EAX, plain RET): NAKED stub that pops ST0 and logs it as a double (proves the FLD of +0xB4), returns a scripted EAX (remembered in s_lastFtol).
//  * slot 217 (0x364) of this: NAKED, NO stack argument (plain RET), EAX pass-through; it logs whether its entry EAX equals the __ftol result (the original's EAX at the call) and sometimes returns
//    that entry EAX unchanged (d = 0) or only changes AL.
//  * slot 212 (0x350): NAKED, TWO stack arguments (float product, the `1` left over by the plain-RET slot-217 call), RET 8, EAX pass-through (sometimes unchanged = d, or AL only): the log has
//    the product's bits and the second argument; the full EAX of the result proves the preload.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf202.cpp"

namespace {
uint32_t s_geomRet = 0;
uint32_t s_lastFtol = 0;
uint32_t __cdecl H217(void* self, uint32_t eaxIn) {
    lab::rec(217, self, eaxIn == s_lastFtol ? 1u : 0u);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M217() {                                                    // __thiscall, no stack args, plain RET
    __asm {
        push eax
        push ecx
        call H217
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H212(void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    lab::rec(212, self, a0, a1);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M212() {                                                    // __thiscall, two stack args, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H212
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M424310(void* self, void*, uint32_t g) {
    lab::rec(0x00424310, self, g);
    return s_geomRet;
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    s_lastFtol = lab::ret32();
    return s_lastFtol;
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x004C21D0, 103, ZScrollArea_vf202) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);                    // (ref, scale as raw float bits); EAX in full
    const Fn original = (Fn)0x004C21D0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C21E9, 0x004C21FC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT tvt;
    tvt.set(217, (void*)&M217);
    tvt.set(212, (void*)&M212);
    alignas(16) uint8_t self[0xD0];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        if (c.rng.below(5) == 0) lab::put32(self, 0xA4, 0);
        lab::put32(self, 0xB4, lab::specialF32(c.rng));
        s_geomRet = c.rng.u32();
        const uint32_t ref = (c.rng.below(3) != 0) ? s_geomRet : c.rng.u32();
        const uint32_t scale = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, scale); }, [&] { return h2::impl::ZScrollArea_vf202(self, nullptr, ref, scale); });
    }
}
