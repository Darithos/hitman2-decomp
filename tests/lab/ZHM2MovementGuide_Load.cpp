// Differential test: ZHM2MovementGuide_Load (0x0052C430, __thiscall, one stack argument, RET 4) against the original code. Base Load 0x00459620 (site 0x0052C439, RET 4, ECX = this) and the
// five byte reads 0x0042BE20 (sites 0x0052C447, 455, 463, 471, 47F; ECX = stream, argument = destination pointer, the mock writes one byte through it) and the dword read 0x0042BDE0
// (site 0x0052C48D, the mock writes a dword through it). Random results; EAX = (result of the last read & 0xFFFFFF00) | 1 is compared in full; the post-state shows every destination.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2MovementGuide_Load.cpp"

namespace {
uint32_t __fastcall Load_MByte(void* stream, void*, uint8_t* dst) {
    lab::rec(0x0042BE20, stream, dst);
    *dst = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall Load_MDword(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, dst);
    *dst = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0052C430, 105, ZHM2MovementGuide_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0052C430;
    lab::CallMocks cm;
    cm.mock(0x00459620, (void*)&lab::MockU32<0x00459620, void*>::fn);
    cm.mock(0x0042BE20, (void*)&Load_MByte);
    cm.mock(0x0042BDE0, (void*)&Load_MDword);
    cm.sites({0x0052C439, 0x0052C447, 0x0052C455, 0x0052C463, 0x0052C471, 0x0052C47F, 0x0052C48D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2MovementGuide_Load(self, nullptr, stream); });
    }
}
