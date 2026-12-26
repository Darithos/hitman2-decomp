// Differential test: ZBloodSplatters_vf085 (0x0044DB70) against the original code (x87: FLD [sys+0x40]; FMUL [0x644528]; FSTP to a stack argument; stdcall pow-like callee
// 0x004475A0 returning in ST0; FSTP [this+0x6388]; tail jump 0x0044D130). Lab v2 + global fixture g_pSysInterface (0x006A8C64, sysif.h).
// Two phases, both compared by full EAX / call log / post-state:
//   1. the callee 0x004475A0 (site 0x0044DB8A) is MOCKED by a naked __stdcall mock (RET 8) that logs both argument bit patterns, returns a scripted float in ST0 (finite, infinities,
//      zeros, quiet NaNs, denormals) and leaves EAX like the real callee does (`sar` sign mask | 1 = 1 for the positive first argument);
//   2. the REAL 0x004475A0 runs (pure x87, no globals): the stored float is compared bit for bit.
//   In both, the tail jump (site 0x0044DB98) to 0x0044D130 is a naked pass-through mock (RET 0, logs ECX) that returns its ENTRY EAX (the value the callee left) half of the time.
//   The float at sys+0x40 takes special bit patterns including signalling NaNs (FLD quiets them; both sides execute the same FLD/FMUL/FSTP). Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf085.cpp"

namespace {
float __cdecl HPow(uint32_t a, uint32_t b) {
    lab::rec(0x004475A0u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    uint32_t bits;
    switch (r & 7) {
        case 0: bits = 0x00000000u; break;
        case 1: bits = 0x7F800000u; break;
        case 2: bits = 0xFF800000u; break;
        case 3: bits = 0x7FC00000u; break;
        case 4: bits = 0x00000001u; break;
        case 5: bits = 0x80000000u; break;
        default: { float f = lab::retF(); memcpy(&bits, &f, 4); break; }
    }
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
__declspec(naked) void M4475A0() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call HPow
        add  esp, 8
        mov  eax, dword ptr [esp + 4]
        and  eax, 0x80000000
        sar  eax, 31
        or   eax, 1
        ret  8
    }
}
uint32_t __cdecl H0(void* self, uint32_t eaxIn) {
    lab::rec(0x0044D130u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M44D130() {
    __asm {
        push eax
        push ecx
        call H0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0044DB70, 45, ZBloodSplatters_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044DB70;
    alignas(16) static uint8_t self[0x6400];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int phase = 0; phase < 2; ++phase) {
        lab::CallMocks cm;
        cm.mock(0x0044D130, (void*)&M44D130);
        if (phase == 0) {
            cm.mock(0x004475A0, (void*)&M4475A0);
            cm.sites({0x0044DB8A, 0x0044DB98});
        } else {
            cm.sites({0x0044DB98});
        }
        if (!cm.ok()) c.fail("call mock setup failed");
        for (int i = 0; i < 3000; ++i) {
            lab::fill(c.rng, self, 0x80);
            lab::fill(c.rng, self + 0x6380, 0x20);
            sys.fill(c.rng);
            lab::put32(sys.blk, 0x40, phase == 0 ? lab::specialF32(c.rng) : lab::specialF32q(c.rng));
            lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBloodSplatters_vf085(self, nullptr); });
        }
    }
}
