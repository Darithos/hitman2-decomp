// Differential test: CWaypointFollow_Load (0x0050DAA0, __thiscall, 1 stack argument = stream, RET 4) against the original code. The stream readers
// (thiscall on the stream, RET 4 each) are mocked: 0x0042BEA0 writes 12 bytes, 0x0042BEE0 36, 0x0042BDE0 4 (often a small value 0..3, so every mode
// case happens; the mode target is the original's arg slot / our local: only its content is used), 0x0042BE20 1, 0x0042C010 writes 4 bytes at +4 of
// the embedded object (its vtable stays). The embedded object at this+0xA2 has a MockVT with slot 12 (1 arg); 0x00424330 (GeomRefToPtr, thiscall
// 1 arg on [[0x006A8C64]+0x98]) returns a random value. Each mock logs ECX and its slot; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CWaypointFollow_Load.cpp"

namespace {
alignas(16) uint8_t Twl_this[0x200], Twl_stream[0x20], Twl_sys[0x100], Twl_edb[0x20];
void Twl_bytes(void* d, int n) { for (int i = 0; i < n; ++i) static_cast<uint8_t*>(d)[i] = static_cast<uint8_t>(lab::ret32()); }
uint32_t __fastcall Twl_R12(void* self, void*, void* d) { lab::rec(0x0042BEA0u, self); Twl_bytes(d, 12); return lab::ret32(); }
uint32_t __fastcall Twl_R36(void* self, void*, void* d) { lab::rec(0x0042BEE0u, self); Twl_bytes(d, 36); return lab::ret32(); }
uint32_t __fastcall Twl_R4(void* self, void*, void* d) { lab::rec(0x0042BDE0u, self); lab::put32(d, 0, (lab::ret32() & 1) ? lab::ret32() % 4u : lab::ret32()); return lab::ret32(); }
uint32_t __fastcall Twl_R1(void* self, void*, void* d) { lab::rec(0x0042BE20u, self); Twl_bytes(d, 1); return lab::ret32(); }
uint32_t __fastcall Twl_RObj(void* self, void*, void* d) { lab::rec(0x0042C010u, self); Twl_bytes(static_cast<uint8_t*>(d) + 4, 4); return lab::ret32(); }
uint32_t __fastcall Twl_Geom(void* self, void*, uint32_t r) { lab::rec(0x00424330u, self, r); return lab::ret32(); }
}

LAB_TEST(0x0050DAA0, 369, CWaypointFollow_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0050DAA0;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&Twl_R12);
    cm.mock(0x0042BEE0, (void*)&Twl_R36);
    cm.mock(0x0042BDE0, (void*)&Twl_R4);
    cm.mock(0x0042BE20, (void*)&Twl_R1);
    cm.mock(0x0042C010, (void*)&Twl_RObj);
    cm.mock(0x00424330, (void*)&Twl_Geom);
    cm.sites({0x0050DAB9, 0x0050DAC4, 0x0050DAD2, 0x0050DAE0, 0x0050DAEE, 0x0050DAFC, 0x0050DB0A, 0x0050DB18, 0x0050DB26, 0x0050DB34, 0x0050DB42,
              0x0050DB50, 0x0050DB5E, 0x0050DB6A, 0x0050DB78, 0x0050DB86, 0x0050DB94, 0x0050DBA2, 0x0050DBBF});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT ovt;
    ovt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    lab::Scene sc;
    sc.add(Twl_this, sizeof Twl_this);
    sc.add(Twl_stream, sizeof Twl_stream);
    sc.add(Twl_sys, sizeof Twl_sys);
    sc.add(Twl_edb, sizeof Twl_edb);
    sc.globalPtr(0x006A8C64, Twl_sys, 0);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, Twl_this, sizeof Twl_this);
        lab::fill(c.rng, Twl_stream, sizeof Twl_stream);
        lab::fill(c.rng, Twl_sys, sizeof Twl_sys);
        lab::fill(c.rng, Twl_edb, sizeof Twl_edb);
        sc.globalPtr(0x006A8C64, Twl_sys, 0);
        lab::putp(Twl_sys, 0x98, Twl_edb);
        lab::putp(Twl_this, 0xA2, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Twl_this, Twl_stream); }, [&] { return h2::impl::CWaypointFollow_Load(Twl_this, nullptr, Twl_stream); });
    }
}
