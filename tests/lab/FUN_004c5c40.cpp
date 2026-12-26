// Differential test: FUN_004c5c40 (0x004C5C40) against the original code. __thiscall, one stack argument, RET 4; the result is a float in ST0 (compared as the bits of the float the FSTP
// of the test lambda stores). 0x00424330 (GeomRefToPtr, thiscall RET 4) is mocked and returns a geometry object or null (the constant-float path); the geometry object's slot 70
// (3 stack arguments, RET 12) is a mock that logs ECX, the word, the third argument and writes a special float into the out pointer (the pointer itself is a stack address: not logged).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004c5c40.cpp"

namespace {
uint32_t __fastcall srh_5c40_M70(void* self, void* /*edx*/, uint32_t w, uint32_t* out, uint32_t z) {
    lab::rec(70, self, w, z);
    *out = lab::specialF32(lab::g_env.ret);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C5C40, 82, FUN_004c5c40) {
    typedef float(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C5C40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004C5C54});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT gvt;
    gvt.set(70, (void*)&srh_5c40_M70);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(geom);
    lab::g_retPtrs.push_back(nullptr);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::putp(geom, 0, gvt.slot);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float f = original(self, a1); uint32_t u; memcpy(&u, &f, 4); return u; },
                  [&] { const float f = h2::impl::FUN_004c5c40(self, nullptr, a1); uint32_t u; memcpy(&u, &f, 4); return u; });
    }
    lab::g_retPtrs.clear();
}
