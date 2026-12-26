// Differential test: ZGEOM_vf090 (0x0043C780) against the original code. Lab v2: the virtual callee (slot 24 = 0x60 of the object Y = g_pSysInterface->0x18A0->0x1C) is a
// mock with 6 stack arguments; it logs everything EXCEPT the pointer to the caller's frame (a stack address differs between the two runs), and writes scripted bytes
// over the whole 0x48-byte frame it is given. Global fixture: 0x006A8C64 (SysIf) with the 0x18A0 field pointing at X and X+0x1C at Y.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf090.cpp"

namespace {
// __fastcall(self, edx, out, a2, a1, a1+0xC, byte, -1): the callee pops six stack arguments (RET 0x18). The `out` pointer is NOT logged (it is a stack address).
uint32_t __fastcall M24(void* self, void*, void* out, uint32_t a2, uint32_t a1, uint32_t p, uint32_t b, uint32_t m1) {
    lab::rec(24, self, a2, a1, p, b, m1);
    for (uint32_t i = 0; i < 0x48; i += 4) lab::put32(out, i, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043C780, 67, ZGEOM_vf090) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043C780;
    lab::MockVT vtY;
    vtY.set(24, (void*)&M24);
    alignas(16) uint8_t self[0x40], xb[0x40], yb[0x40], ab[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(xb, sizeof xb);
    sc.add(yb, sizeof yb);
    sc.add(ab, sizeof ab);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, xb, sizeof xb);
        lab::fill(c.rng, yb, sizeof yb);
        lab::fill(c.rng, ab, sizeof ab);
        sys.fill(c.rng);
        lab::putp(yb, 0, vtY.slot);
        lab::putp(xb, 0x1C, yb);
        lab::putp(sys.blk, 0x18A0, xb);
        const uint32_t a1 = (uint32_t)(uintptr_t)ab;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGEOM_vf090(self, nullptr, a1, a2); });
    }
}
