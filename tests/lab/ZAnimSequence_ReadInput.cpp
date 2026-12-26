// Differential test: ZAnimSequence_ReadInput (0x004B20E0, __thiscall, one stack argument = the reader, RET 4, x87 scale of a float through memory) against the original code. Direct callees,
// all mocked on the reader (ECX): 0x005C10C0 (RET 4, three sites; logs the value it is given, loaded from this+0x74 / 0x78 / 0x7C), 0x005C1430 (two int reads, random full EAX), 0x005C1530
// (word read: random EAX, only AX is stored), 0x005C1240 (float in ST0: normal and special quiet floats), 0x005C1330 (int read, zero about half of the time, junk above bit 7: it reaches
// EAX). The constant at 0x00647C28 is real .rdata. EAX is compared in full; post-state includes this+0x88 bit for bit. Run at FNLAB_PC=24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAnimSequence_ReadInput.cpp"

namespace {
float __fastcall syb_20e0_F(void* self, void*) {
    lab::rec(0x005C1240, self);
    const uint32_t r = lab::ret32();
    float f;
    if ((r & 3u) == 0u) { const uint32_t u = lab::specialF32q(lab::g_env.ret); std::memcpy(&f, &u, 4); }
    else f = lab::retF();
    return f;
}
} // namespace

LAB_TEST(0x004B20E0, 132, ZAnimSequence_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B20E0;
    lab::CallMocks cm;
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1240, (void*)&syb_20e0_F);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.sites({0x004B20EE, 0x004B20F9, 0x004B2104, 0x004B210B, 0x004B2118, 0x004B2125, 0x004B2130, 0x004B213D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t rdr[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rdr, sizeof rdr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rdr, sizeof rdr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rdr); }, [&] { return h2::impl::ZAnimSequence_ReadInput(self, nullptr, rdr); });
    }
}
