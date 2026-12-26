// Differential test: ZEngineDataBase_CountNrGeoms (0x0041F030) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h). Direct calls: 0x005FA140 (cdecl,
// AL result; the mock must PRESERVE EDX like the real one, the original keeps its loop counter there) and 0x00422BD0 (__thiscall 1 arg; returns null or a mock class-info block whose
// +0x18 is the size). The record table, the two output dwords and `this` are mock blocks; the output dwords and the return value (the new total) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CountNrGeoms.cpp"

namespace {
uint32_t __cdecl H5FA() {
    lab::rec(0x005FA140, nullptr);
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
__declspec(naked) void M5FA() {                                    // preserves ECX and EDX like `mov al,1; ret`
    __asm {
        push edx
        push ecx
        call H5FA
        pop  ecx
        pop  edx
        ret
    }
}
}

LAB_TEST(0x0041F030, 162, ZEngineDataBase_CountNrGeoms) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*, uint32_t);
    const Fn original = (Fn)0x0041F030;
    lab::CallMocks cm;
    cm.mock(0x005FA140, (void*)&M5FA);
    cm.mock(0x00422BD0, (void*)&lab::MockPtr<0x00422BD0, uint32_t>::fn);
    cm.sites({0x0041F054, 0x0041F07A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1000];
    alignas(16) uint8_t outs[0x20];                                 // [0] = total, [8] = bytes
    alignas(16) uint8_t table[8 * 12 + 4];
    alignas(16) uint8_t cls[3][0x40];
    lab::g_retPtrs = {nullptr, cls[0], cls[1], cls[2]};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outs, sizeof outs);
    sc.add(table, sizeof table);
    sc.add(cls, sizeof cls);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outs, sizeof outs);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, cls, sizeof cls);
        if (c.rng.coin()) lab::put32(self, 0xAD8, 0);              // 0 = the "no scene" branch
        for (int k = 0; k < 3; ++k) lab::put32(cls[k], 0x18, c.rng.below(3) == 0 ? c.rng.u32() : c.rng.below(0x100));   // sizes: small, exact multiples of 16, huge
        for (int k = 0; k < 8; ++k) {                                // keep the counts small so that the sums stay interesting but wrapping also occurs
            lab::put32(table, k * 12 + 4, c.rng.below(4) ? c.rng.below(50) : c.rng.u32());
            lab::put32(table, k * 12 + 8, c.rng.below(4) ? c.rng.below(50) : c.rng.u32());
        }
        sys.fill(c.rng);
        const uint32_t n = c.rng.below(10) == 0 ? 0 : 1 + c.rng.below(8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outs, outs + 8, table, n); }, [&] { return h2::impl::ZEngineDataBase_CountNrGeoms(self, nullptr, outs, outs + 8, table, n); });
    }
}
