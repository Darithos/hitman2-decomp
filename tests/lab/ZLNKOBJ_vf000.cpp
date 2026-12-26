// Differential test: ZLNKOBJ_vf000 (0x0047BCB0) against the original code. Lab v2: the four direct calls are mocked (tests/lab/callmock.h).
// 0x005BCC30 writes the 3 extents (whole 12-byte stack local) with scripted floats (zeros, +-1, NaN, inf, denormals, ...); 0x005BA9B0 logs the vector it is handed BY VALUE
// (the local lives on the stack, its address differs between the two runs) and returns a scripted EAX which the function passes on.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf000.cpp"

namespace {
uint32_t __fastcall M5BCC30(void* self, void*, float* p) {          // shape->GetExtents(out): writes all 12 bytes
    lab::rec(0x005BCC30, self);
    for (int k = 0; k < 3; ++k) lab::put32(p, 4 * k, lab::specialF32(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall M5BA9B0(void* self, void*, const uint32_t* p) { // shape->SetExtents(in): logs the three dwords
    lab::rec(0x005BA9B0, self, p[0], p[1], p[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047BCB0, 126, ZLNKOBJ_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047BCB0;
    lab::CallMocks cm;
    cm.mock(0x004552B0, (void*)&lab::MockU32<0x004552B0>::fn);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.mock(0x005BBCC0, (void*)&lab::MockU32<0x005BBCC0, uint32_t>::fn);   // the radius float, logged as its bits
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.sites({0x0047BCB6, 0x0047BCC3, 0x0047BD17, 0x0047BD24});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t shape[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(shape, sizeof shape);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, shape, sizeof shape);
        lab::putp(self, 8, shape);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf000(self, nullptr); });
    }
}
