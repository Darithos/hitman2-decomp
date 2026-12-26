// Differential test: CCutSequenceMove_Command (0x00496FE0, __thiscall, two stack arguments (id word, unused), RET 8) against the original code. The id matches word this+0x72 in most cases.
// Direct callees (mocked): 0x00424320 (RET 4, site 0x00497008, geom block or null), 0x005BD0E0 (RET 8, site 0x0049701D: fills mat (36 bytes) and pos (12 bytes) through its pointers),
// 0x00424330 (RET 4, site 0x0049705D, geom block or null). Virtual: the list embedded at this+0x74 (slots 18 / 20, RET 4: custom mocks that fill the stack RefRun the argument points at, no
// stack address logged; slot 20 ends the walk at random) and the geom block's slot 32 (RET 8: logs the CONTENTS of mat and pos through its pointers). EAX = 0 on every path (compared in full).
// g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceMove_Command.cpp"

namespace {
void* g_syb_6fe0_geom = nullptr;
uint32_t* syb_6fe0_p(uint32_t v) { return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(v)); }
uint32_t __fastcall syb_6fe0_D4320(void* self, void*, uint32_t a) { lab::rec(0x00424320, self, a); return (lab::ret32() % 4u == 0u) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syb_6fe0_geom)); }
uint32_t __fastcall syb_6fe0_D4330(void* self, void*, uint32_t a) { lab::rec(0x00424330, self, a); return (lab::ret32() % 3u == 0u) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syb_6fe0_geom)); }
uint32_t __fastcall syb_6fe0_RootTM(void* self, void*, uint32_t mat, uint32_t pos) {
    lab::rec(0x005BD0E0, self);
    for (unsigned i = 0; i < 9; ++i) syb_6fe0_p(mat)[i] = lab::ret32();
    for (unsigned i = 0; i < 3; ++i) syb_6fe0_p(pos)[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall syb_6fe0_V32(void* self, void*, uint32_t mat, uint32_t pos) {
    lab::rec(32, self);
    for (unsigned i = 0; i < 9; ++i) lab::rec(0xD0 + i, nullptr, syb_6fe0_p(mat)[i]);
    for (unsigned i = 0; i < 3; ++i) lab::rec(0xE0 + i, nullptr, syb_6fe0_p(pos)[i]);
    return lab::ret32();
}
uint32_t __fastcall syb_6fe0_M18(void* self, void*, uint32_t* p) { lab::rec(18, self); p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall syb_6fe0_M20(void* self, void*, uint32_t* p) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    p[0] = (r % 4u == 0u) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00496FE0, 183, CCutSequenceMove_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00496FE0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&syb_6fe0_D4320);
    cm.mock(0x005BD0E0, (void*)&syb_6fe0_RootTM);
    cm.mock(0x00424330, (void*)&syb_6fe0_D4330);
    cm.sites({0x00497008, 0x0049701D, 0x0049705D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT lvt, gvt;
    lvt.set(18, (void*)&syb_6fe0_M18);
    lvt.set(20, (void*)&syb_6fe0_M20);
    gvt.set(32, (void*)&syb_6fe0_V32);
    g_syb_6fe0_geom = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(self, 0x74, lvt.slot);
        lab::putp(geom, 0, gvt.slot);
        uint32_t id = c.rng.u32();
        if (c.rng.below(5) != 0) id = (id & 0xFFFF0000u) | (lab::get32(self, 0x72) & 0xFFFFu);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, unused); }, [&] { return h2::impl::CCutSequenceMove_Command(self, nullptr, id, unused); });
    }
}
