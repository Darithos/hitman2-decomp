// Differential test: CLevelControl01_Command (0x004F9660, __thiscall, 2 stack arguments = cmd, param, RET 8) against the original code. Direct
// callees mocked: 0x00424330 (GeomRefToPtr, thiscall 1 arg: the geom mock first, a random value for the +0x1144 store), 0x004206E0 (RegisterZMsg,
// thiscall, RET 16: logs ECX + 4 args; returns a random high word over either cmd's low word (one id in three) or a random low word, so every branch
// of the `cmp di,ax` chain is taken), 0x00507D10 (RET 4), 0x0048A960 (thiscall, RET), 0x005063E0 (thiscall, RET 8). Virtual: geom slot 209 (0 args),
// [this+0x6E] slot 58 (1 arg: the object mock or 0), this slot 49 (0 args). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CLevelControl01_Command.cpp"

namespace {
alignas(16) uint8_t Tc1_this[0x100], Tc1_geom[0x1200], Tc1_rcv[0x20], Tc1_obj[0x100], Tc1_sys[0x100], Tc1_edb[0x20];
uint32_t Tc1_cmd = 0, Tc1_geomCalls = 0;
uint32_t Tc1_P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t __fastcall Tc1_Geom(void* self, void*, uint32_t r) { lab::rec(0x00424330u, self, r); return Tc1_geomCalls++ == 0 ? Tc1_P(Tc1_geom) : lab::ret32(); }
uint32_t __fastcall Tc1_RegMsg(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0u, self, a, b, c, d);
    const uint32_t hi = lab::ret32() & 0xFFFF0000u;
    return hi | ((lab::ret32() % 3u == 0) ? (Tc1_cmd & 0xFFFFu) : (lab::ret32() & 0xFFFFu));
}
uint32_t __fastcall Tc1_V58(void* self, void*, uint32_t a) { lab::rec(58u, self, a); return (lab::ret32() & 1) ? Tc1_P(Tc1_obj) : 0u; }
}

LAB_TEST(0x004F9660, 375, CLevelControl01_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F9660;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Tc1_Geom);
    cm.mock(0x004206E0, (void*)&Tc1_RegMsg);
    cm.mock(0x00507D10, (void*)&lab::MockU32<0x00507D10, uint32_t>::fn);
    cm.mock(0x0048A960, (void*)&lab::MockU32<0x0048A960>::fn);
    cm.mock(0x005063E0, (void*)&lab::MockU32<0x005063E0, uint32_t, uint32_t>::fn);
    cm.sites({0x004F9679, 0x004F969D, 0x004F96BE, 0x004F96D7, 0x004F96E0, 0x004F9709, 0x004F9720, 0x004F9739, 0x004F9762, 0x004F9782, 0x004F978B,
              0x004F97B3, 0x004F97CB});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT tvt, gvt, rvt;
    tvt.set(49, (void*)&lab::MockU32<49>::fn);
    gvt.set(209, (void*)&lab::MockU32<209>::fn);
    rvt.set(58, (void*)&Tc1_V58);
    lab::Scene sc;
    sc.add(Tc1_this, sizeof Tc1_this);
    sc.add(Tc1_geom, sizeof Tc1_geom);
    sc.add(Tc1_rcv, sizeof Tc1_rcv);
    sc.add(Tc1_obj, sizeof Tc1_obj);
    sc.add(Tc1_sys, sizeof Tc1_sys);
    sc.add(Tc1_edb, sizeof Tc1_edb);
    sc.globalPtr(0x006A8C64, Tc1_sys, 0);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, Tc1_this, sizeof Tc1_this);
        lab::fill(c.rng, Tc1_geom, sizeof Tc1_geom);
        lab::fill(c.rng, Tc1_rcv, sizeof Tc1_rcv);
        lab::fill(c.rng, Tc1_obj, sizeof Tc1_obj);
        lab::fill(c.rng, Tc1_sys, sizeof Tc1_sys);
        lab::fill(c.rng, Tc1_edb, sizeof Tc1_edb);
        sc.globalPtr(0x006A8C64, Tc1_sys, 0);
        lab::putp(Tc1_sys, 0x98, Tc1_edb);
        lab::putp(Tc1_this, 0, tvt.slot);
        lab::putp(Tc1_this, 0x6E, Tc1_rcv);
        lab::putp(Tc1_geom, 0, gvt.slot);
        lab::putp(Tc1_rcv, 0, rvt.slot);
        const uint32_t cmd = c.rng.u32(), param = c.rng.u32();
        Tc1_cmd = cmd;
        lab::Both(c, sc, c.rng.u32(), [&] { Tc1_geomCalls = 0; return original(Tc1_this, cmd, param); }, [&] { Tc1_geomCalls = 0; return h2::impl::CLevelControl01_Command(Tc1_this, nullptr, cmd, param); });
    }
}
