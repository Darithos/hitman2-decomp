// Differential test: ZSlider_vf211 (0x004C3650) against the original code. EAX is compared in all 32 bits (including the stack-address half and the live x87 status word of the
// compare path: fnclex before both runs; the test is meant to be run at FNLAB_PC=24, 53 and 64).
//
// Mocks (callmock.h + vtable):
//  * 0x00424330 GeomRefToPtr (__thiscall, 1 arg): logs helper (= [g_pSysInterface+0x98]) and the value (this+0xC0); returns the object R, or 0 (1 in 6)
//  * 0x005A145C __ftol (value in ST0, plain RET): NAKED stub, pops ST0, logs it as a double (so the FLD/FMUL/FISUB result is checked bit for bit), returns a small scripted integer
//  * 0x005BCC70 (__thiscall, 1 arg = POINTER INTO THE CALLER'S FRAME): writes 3 scripted dwords through it (the first is a small integer float / NaN / inf / special so that all of the
//    compare outcomes happen), logs only R->8 (the pointer itself is a stack address and differs between the two runs)
//    (its random full EAX return value supplies bits 16..31 of the result on the compare path: the real callee returns the pointer it was given)
//  * R's vtable slot 29 (`call [eax+0x74]`, one stack arg = pointer into the frame): NAKED, logs R and the float behind the pointer; returns its entry EAX / only AL changed / a full value:
//    the original calls it with EAX = R's vtable pointer, so the full-EAX comparison fails unless the version preloads that EAX
//  * 0x004C36E0 (plain RET, no args): MockU32
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSlider_vf211.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }

uint8_t* g_R = nullptr;
uint32_t __fastcall M424330(void* self, void*, uint32_t v) {
    lab::rec(0x00424330, self, v);
    const uint32_t r = lab::ret32();
    return (r % 6 == 0) ? 0u : (uint32_t)(uintptr_t)g_R;
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return (uint32_t)((int)(lab::ret32() % 61u) - 30);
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
uint32_t __fastcall M5BCC70(void* q, void*, uint32_t* p) {
    lab::rec(0x005BCC70, q);
    const uint32_t k = lab::ret32();
    uint32_t first;
    switch ((k >> 4) % 8) {
        case 0: first = 0x7FC00000u; break;                                        // NaN: unordered
        case 1: first = 0x7F800000u; break;                                        // +inf
        case 2: first = 0xFF800000u; break;                                        // -inf
        case 3: first = lab::specialF32(lab::g_env.ret); break;
        default: { const float f = (float)((int)((k >> 8) % 61u) - 30); memcpy(&first, &f, 4); break; }
    }
    p[0] = first;
    p[1] = lab::ret32();
    p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl M29_H(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(29);
    lab::g_env.log.push_back(lab::u32Of(self));
    lab::g_env.log.push_back(*reinterpret_cast<const uint32_t*>((uintptr_t)a[0]));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M29() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call M29_H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004C3650, 143, ZSlider_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C3650;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.mock(0x005BCC70, (void*)&M5BCC70);
    cm.mock(0x004C36E0, (void*)&lab::MockU32<0x004C36E0>::fn);
    cm.sites({0x004C366A, 0x004C3687, 0x004C3698, 0x004C36C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    alignas(16) uint8_t R[0x40];
    alignas(16) uint8_t Q[0x40];
    g_R = R;
    lab::MockVT vtR;
    vtR.set(29, (void*)&M29);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(R, sizeof R);
    sc.add(Q, sizeof Q);
    lab::SysIf sys;
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, Q, sizeof Q);
        sys.fill(c.rng);
        lab::putp(R, 0, vtR.slot);
        lab::putp(R, 8, Q);
        const uint32_t m = c.rng.below(4);
        lab::put32(self, 0xB4, m == 0 ? lab::specialF32q(c.rng) : lab::get32(self, 0xB4) & 0x3FFFFFFFu);
        lab::putF(self, 0xB8, m == 1 ? (float)(int)c.rng.below(40) - 20.0f : c.rng.f(-10.0f, 10.0f));
        lab::put32(self, 0xBC, c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(100));
        const uint32_t notify = c.rng.below(3) == 0 ? (c.rng.u32() & ~0xFFu) : (c.rng.u32() | 1u);   // low byte zero / non-zero (bits 8..31 random)
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, notify); }, [&] { clearX87Flags(); return h2::impl::ZSlider_vf211(self, nullptr, notify); });
    }
    g_R = nullptr;
}
