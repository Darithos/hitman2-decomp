// Differential test (slot 9 of this = 0x00422720 `lea eax,[ecx+0x34]`, pops 0: mocked with the same result): ZGeomSpawn_Load (0x004B5090, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one argument and RET 4,
// random full EAX: 0x004B4CC0, 0x0042BDE0, 0x0042BE20 (sites 0x004B50A0, 0x004B50B2, 0x004B50C0, 0x004B50CE, 0x004B50DC, 0x004B50EA, 0x004B50F8, 0x004B5106, 0x004B5114). The logged arguments show the pointers this+off or the zero-extended values; the upper 24 bits of the LAST result reach EAX
// (compared in full); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZGeomSpawn_Load.cpp"

namespace {
uint32_t __fastcall syf_5090_V9(void* self, void*) { lab::rec(9, self); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x34u; }   // 0x00422720: lea eax,[ecx+0x34]
} // namespace

LAB_TEST(0x004B5090, 144, ZGeomSpawn_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B5090;
    lab::CallMocks cm;
    cm.mock(0x004B4CC0, (void*)&lab::MockU32<0x004B4CC0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x004B50A0, 0x004B50B2, 0x004B50C0, 0x004B50CE, 0x004B50DC, 0x004B50EA, 0x004B50F8, 0x004B5106, 0x004B5114});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT svt;
    svt.set(9, (void*)&syf_5090_V9);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZGeomSpawn_Load(self, nullptr, stream); });
    }
}
