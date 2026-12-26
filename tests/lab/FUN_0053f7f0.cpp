// Differential test: FUN_0053f7f0 (0x0053F7F0, thiscall, no argument, plain RET; full EAX compared) against the original code.
// Global g_pSysInterface (lab::SysIf): its engine block is the receiver of 0x00424330 (thiscall RET 4; mocked: id -> geom G1 / G2, or 0 for about a quarter of the
// odd ids; even ids always give a geom: list B's element ids are even because the original does not test that result). Geoms: slot 48 (+0xC0, one argument);
// G[8] is logged as the receiver of 0x005BCC90 (thiscall RET 4, mocked); 0x005C2BE0 (thiscall RET 0, mocked). this[0x6E] -> object O (slot 48).
// The two embedded lists (this+0x18E, this+0xBA) share one mock vtable: slot 18 (+0x48) writes 12 scripted bytes into the caller's iterator (a stack address:
// never logged), slot 21 (+0x54) logs the iterator's bytes, advances it and returns one of three element blocks or 0 (one time in four: the loops end through the
// scripted result, not through a side effect), slot 17 (+0x44) logs the iterator bytes. Elements: dword 0 = an even id (list B), dword 1 = a random id (list A).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0053f7f0.cpp"

namespace {
uint8_t* g_f53f7f0_G[2];
uint8_t* g_f53f7f0_E[3];
void* __fastcall f53f7f0_M4330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    const uint32_t r = lab::ret32();
    if ((id & 1u) && (r & 3u) == 0) return nullptr;
    return g_f53f7f0_G[(r >> 2) & 1u];
}
uint32_t __fastcall f53f7f0_S18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    return lab::ret32();
}
void* __fastcall f53f7f0_S21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    it[0] = lab::ret32();
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) return nullptr;
    return g_f53f7f0_E[(r >> 2) % 3u];
}
uint32_t __fastcall f53f7f0_S17(void* self, void*, uint32_t* it) {
    lab::rec(17, self, it[0], it[1], it[2]);
    it[1] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0053F7F0, 454, FUN_0053f7f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0053F7F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&f53f7f0_M4330);
    cm.mock(0x005BCC90, (void*)&lab::MockU32<0x005BCC90, uint32_t>::fn);
    cm.mock(0x005C2BE0, (void*)&lab::MockU32<0x005C2BE0>::fn);
    cm.sites({0x0053F80A, 0x0053F832, 0x0053F85A, 0x0053F87F, 0x0053F8A4, 0x0053F8CC, 0x0053F917, 0x0053F934, 0x0053F98F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT gvt, ovt, lvt;
    gvt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    ovt.set(48, (void*)&lab::MockU32<1048, uint32_t>::fn);
    lvt.set(18, (void*)&f53f7f0_S18);
    lvt.set(21, (void*)&f53f7f0_S21);
    lvt.set(17, (void*)&f53f7f0_S17);
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t G1[0x20], G2[0x20], O[0x10], E1[0x10], E2[0x10], E3[0x10];
    g_f53f7f0_G[0] = G1; g_f53f7f0_G[1] = G2;
    g_f53f7f0_E[0] = E1; g_f53f7f0_E[1] = E2; g_f53f7f0_E[2] = E3;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(G1, sizeof G1);
    sc.add(G2, sizeof G2);
    sc.add(O, sizeof O);
    sc.add(E1, sizeof E1);
    sc.add(E2, sizeof E2);
    sc.add(E3, sizeof E3);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, G1, sizeof G1);
        lab::fill(c.rng, G2, sizeof G2);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, E1, sizeof E1);
        lab::fill(c.rng, E2, sizeof E2);
        lab::fill(c.rng, E3, sizeof E3);
        sys.fill(c.rng);
        lab::putp(G1, 0, gvt.slot);
        lab::putp(G2, 0, gvt.slot);
        lab::putp(O, 0, ovt.slot);
        lab::putp(self, 0x6E, O);
        lab::putp(self, 0x18E, lvt.slot);
        lab::putp(self, 0xBA, lvt.slot);
        uint8_t* es[3] = {E1, E2, E3};
        for (uint8_t* e : es) lab::put32(e, 0, lab::get32(e, 0) & ~1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0053f7f0(self, nullptr); });
    }
}
