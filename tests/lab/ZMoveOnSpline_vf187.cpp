// Differential test: ZMoveOnSpline_vf187 (0x005930D0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, whose dword +0xAD8 is passed to vf106).
// Direct call 0x00424330 (1 arg) is mocked (returns the object o). `this` has a mock vtable (slot 33: writes the WHOLE 0x30-byte frame region starting at its second pointer argument, logs the distance
// between its two pointer arguments; slot 11), o has slot 106 (7 args: logs the distance of the two pointers and the 0x30 frame bytes, returns the object r), r has slots 12 and 109 (full EAX result).
// The int argument takes boundary values (0, +-1, INT_MIN/MAX, random): FILD/FMUL/FSTP run as real x87 instructions on both sides; the stored float (this+0x173, unaligned), the x87 TOP field and the
// exception flags afterwards are compared (run also at FNLAB_PC=24/53/64).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf187.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint8_t* g_r = nullptr;
uint32_t __fastcall M33(void* self, void*, uint8_t* p, uint8_t* q) {
    lab::rec(33, self, (uint32_t)(p - q));
    for (int i = 0; i < 12; ++i) lab::put32(q, 4 * i, lab::ret32());     // the whole 0x30 bytes of the frame
    return lab::ret32();
}
void* __fastcall M106(void* self, void*, uint32_t k, uint8_t* p, uint8_t* q, uint32_t z0, uint32_t z1, uint32_t z2, uint32_t one) {
    lab::rec(106, self, k, (uint32_t)(p - q), z0, z1, z2, one);
    for (int i = 0; i < 12; ++i) lab::rec(0xB0, nullptr, lab::get32(q, 4 * i));
    return g_r;
}
}

LAB_TEST(0x005930D0, 162, ZMoveOnSpline_vf187) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    const Fn original = (Fn)0x005930D0;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t objO[0x40];
    alignas(16) uint8_t objR[0x40];
    g_r = objR;
    lab::g_retPtrs.assign({(void*)objO});
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0059310C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, oVt, rVt;
    selfVt.set(33, (void*)&M33);
    selfVt.set(11, (void*)&lab::MockU32<11>::fn);
    oVt.set(106, (void*)&M106);
    rVt.set(12, (void*)&lab::MockU32<12>::fn);
    rVt.set(109, (void*)&lab::MockU32<109>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objO, sizeof objO);
    sc.add(objR, sizeof objR);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objO, sizeof objO);
        lab::fill(c.rng, objR, sizeof objR);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(objO, 0, oVt.slot);
        lab::putp(objR, 0, rVt.slot);
        const uint32_t ref = c.rng.u32();
        int32_t n = (int32_t)c.rng.u32();
        switch (c.rng.below(8)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = -1; break;
            case 3: n = (int32_t)0x80000000u; break;
            case 4: n = 0x7FFFFFFF; break;
            case 5: n = (int32_t)(c.rng.u32() % 2001u) - 1000; break;
            default: break;
        }
        Fnclex();
        uint32_t swO = 0, swM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, ref, n); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZMoveOnSpline_vf187(self, nullptr, ref, n); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
    g_r = nullptr;
}
