// Differential test: ZMusicControl_GetValues (0x004A9EC0, __thiscall, parser argument, RET 4) against the original code. No globals.
// Mocked (all __thiscall, ECX = the parser): 0x005C1430 (no stack arg, plain RET, sites 004A9ECA / 004A9EDF) and 0x005C1330 (site 004A9F16) return a random full EAX (the latter zero half of
// the time: the setnz result); 0x005C1530 (sites 004A9EFA / 004A9F08) returns a random full EAX of which only AX is stored; 0x005C10C0 (ONE stack arg = the destination pointer into this
// block, RET 4, sites 004A9ED8 / 004A9EF3) logs the pointer and the dword at this+0x122 (already stored before the second call) and writes a scripted dword through it. EAX =
// (last 0x005C1330 result & 0xFFFFFF00) | 1 compared in full; the stored fields in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMusicControl_GetValues.cpp"

namespace {
alignas(16) uint8_t t_self[0x200];
uint32_t __fastcall T_MS(void* self, void*, uint32_t p) {
    lab::rec(0x005C10C0, self, p, lab::get32(t_self, 0x122));
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A9EC0, 109, ZMusicControl_GetValues) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A9EC0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x005C10C0, (void*)&T_MS);
    cm.sites({0x004A9ECA, 0x004A9ED8, 0x004A9EDF, 0x004A9EF3, 0x004A9EFA, 0x004A9F08, 0x004A9F16});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t parser[0x20];
    lab::Scene sc;
    sc.add(t_self, sizeof t_self);
    sc.add(parser, sizeof parser);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, t_self, sizeof t_self);
        lab::fill(c.rng, parser, sizeof parser);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(t_self, parser); }, [&] { return h2::impl::ZMusicControl_GetValues(t_self, nullptr, parser); });
    }
}
