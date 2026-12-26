// Differential test: ZGeomBuffer_AllocBaseGeom (0x00427F30, __thiscall, no stack args, plain RET, ENTRY-EAX function) against the original. The original runs through lab::EaxThunk with a random entry
// EAX that must reach the pushed argument of 0x004285F0 (mock logs both arguments). Mocks: 0x004285F0 (RET 8, -1 one time in four), 0x00429000, 0x004285D0 (RET 4, returns a record block),
// 0x00429600, 0x005BBFA0 (RET 8), and slot 18 (3 args) of the object held by global 0x006A8C58. [this+0x24] zero / non-zero, [this+0x20] below / above off + 0x70.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGeomBuffer_AllocBaseGeom.cpp"

namespace {
uint32_t __fastcall M4285F0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004285F0, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0xFFFFFFFFu : (r >> 4) & 0xFFFFu;
}
}

LAB_TEST(0x00427F30, 124, ZGeomBuffer_AllocBaseGeom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00427F30);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x80];
    alignas(16) uint8_t alloc[0x20];
    lab::g_retPtrs = {rec};
    lab::CallMocks cm;
    cm.mock(0x004285F0, (void*)&M4285F0);
    cm.mock(0x00429000, (void*)&lab::MockU32<0x00429000>::fn);
    cm.mock(0x004285D0, (void*)&lab::MockPtr<0x004285D0, uint32_t>::fn);
    cm.mock(0x00429600, (void*)&lab::MockU32<0x00429600>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x00427F43, 0x00427F51, 0x00427F5A, 0x00427F70, 0x00427F8E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(2)) lab::put32(self, 0x24, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 0x20, c.rng.below(0x10000));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGeomBuffer_AllocBaseGeom(self, k); });
    }
}
