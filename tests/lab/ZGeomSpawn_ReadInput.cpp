// Differential test: ZGeomSpawn_ReadInput (0x004B4CC0, __thiscall, one stack argument, RET 4, x87 FSTP stores) against the original code. Mocks (callmock.h):
//   0x005C1430 / 0x005C1530 (sites 0x004B4CCA / 0x004B4CDE) random full EAX; 0x005C1330 (sites 0x004B4CD4 / 0x004B4D00 / 0x004B4D07) zero about 1 time in 3 (the setnz result), else random;
//   0x005C1240 (sites 0x004B4CE9 / 0x004B4CF3): returns a float in ST0 (random float, sometimes a special value); 0x005C0C30 (sites 0x004B4D20 / 0x004B4D2E, one pointer argument, RET 4): random full EAX.
// All are __thiscall on the stream with the arity of their own RET. The post-state compares the floats bit for bit. EAX compared in full. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomSpawn_ReadInput.cpp"

namespace {
uint32_t __fastcall frd_M1330(void* stream, void*) {
    lab::rec(0x005C1330, stream);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? 0u : r;
}
} // namespace

LAB_TEST(0x004B4CC0, 120, ZGeomSpawn_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B4CC0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1330, (void*)&frd_M1330);
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.mock(0x005C0C30, (void*)&lab::MockU32<0x005C0C30, uint32_t>::fn);
    cm.sites({0x004B4CCA, 0x004B4CD4, 0x004B4CDE, 0x004B4CE9, 0x004B4CF3, 0x004B4D00, 0x004B4D07, 0x004B4D20, 0x004B4D2E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZGeomSpawn_ReadInput(self, nullptr, stream); });
    }
}
