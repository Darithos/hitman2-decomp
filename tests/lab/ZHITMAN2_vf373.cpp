// Differential test: ZHITMAN2_vf373 (0x0051F3A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Three x87 compares |a.i| < b.i whose status word reaches EAX on
// the exit paths: the compare operands are driven to equal / less / greater / NaN / denormal / signed zero cases, x87 flags are cleared (fnclex) before both runs, and the full EAX is compared.
// `this` has a vtable with slot 340 (no args, result ignored) and slot 135 (RET 8, a naked EAX pass-through that returns its entry EAX (= the vtable pointer) unchanged / only AL written / 0 / a random
// EAX); the direct calls 0x00424300 and 0x0047B880 are mocked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf373.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda

uint32_t __cdecl HV135(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(135, ecxv, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original continues with E = the vtable pointer
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void MV135() {                                               // __thiscall(ecx, 2 stack args), RET 8: HV135(ecx, eax, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HV135
        add  esp, 16
        ret  8
    }
}

// a floating-point pair (a, b) for one component
void pair(lab::Rng& r, int mode, uint32_t& a, uint32_t& b) {
    const uint32_t sign = (r.u32() & 1) ? 0x80000000u : 0u;
    switch (mode) {
        case 0: {                                                              // |a| < b (the compare passes)
            const uint32_t bb = 0x00000002u + (r.u32() % 0x7F000000u);          // positive finite, not zero
            b = bb;
            a = sign | (r.u32() % bb);
            break;
        }
        case 1: { const uint32_t bb = r.u32() & 0x7FFFFFFFu; b = bb; a = sign | bb; break; }                 // |a| == b
        case 2: { const uint32_t bb = (r.u32() % 0x7F000000u) | 0u; b = bb; a = sign | (bb + 1 + (r.u32() % 4)); break; }   // |a| > b by a few ulps
        case 3: a = lab::specialF32(r); b = lab::specialF32(r); break;        // NaN / inf / zero / denormal combos
        case 4: { b = r.u32() % 0x00800000u; a = sign | (r.u32() % 0x00800000u); break; }                      // denormals
        default: a = r.u32(); b = r.u32(); break;
    }
}
} // namespace

LAB_TEST(0x0051F3A0, 190, ZHITMAN2_vf373) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, const void*);
    const Fn original = (Fn)0x0051F3A0;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);                                  // __thiscall, 1 stack arg, full EAX
    cm.mock(0x0047B880, (void*)&lab::MockU32<0x0047B880, uint32_t, uint32_t, uint32_t>::fn);              // __thiscall, 3 stack args (RET 12), full EAX
    cm.sites({0x0051F443, 0x0051F455});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t fa[0x10], fb[0x10], argc[0x20];
    lab::MockVT vt;
    vt.set(340, (void*)&lab::MockU32<340>::fn);
    vt.set(135, (void*)&MV135);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(fa, sizeof fa); sc.add(fb, sizeof fb); sc.add(argc, sizeof argc);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, fa, sizeof fa); lab::fill(c.rng, fb, sizeof fb); lab::fill(c.rng, argc, sizeof argc);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const bool allPass = c.rng.below(3) == 0;                              // reach the virtual calls often
        for (int k = 0; k < 3; ++k) {
            int mode = allPass ? 0 : (int)c.rng.below(6);
            if (!allPass && c.rng.below(2)) mode = 0;
            uint32_t a, b;
            pair(c.rng, mode, a, b);
            lab::put32(fa, 4 * k, a);
            lab::put32(fb, 4 * k, b);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, fa, fb, argc); },
                                      [&] { clearX87Flags(); return h2::impl::ZHITMAN2_vf373(self, nullptr, fa, fb, argc); });
    }
}
