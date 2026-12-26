// Differential test: CSelectList_Load (0x0055AC20, __thiscall, one stack argument, RET 4) against the original code.
// this = a 0x140-byte block: this[0x106] (the element count) in -1..5; this's slot 9 (no argument) MockU32; this+0x9E holds the embedded list object's vtable (slot 3 no argument; slot 32 three
// arguments: logs them and returns d+4 for one of two 0x50-byte destination blocks, so the 0x48-byte record copy to p - 4 shows in the post-state). The stream's slot 6 (two arguments: buffer,
// size) logs the size and fills the buffer with scripted bytes. Direct calls: 0x00559100 (thiscall, one argument), 0x00424330 (thiscall, one argument), 0x0042BDE0 (thiscall, one argument: a
// pointer; logged when it points into this, a marker otherwise (the frame cells tmp / cnt: their values show in the 0x00424330 / record-loop calls); writes a scripted dword: small (-1..3) half of the time, else a big NEGATIVE value, so cnt drives the record loop and never runs it for billions of rounds) and 0x0042BE20
// (thiscall, one argument: a pointer into this, logged; writes a scripted byte). g_pSysInterface (lab::SysIf) is read once per element. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CSelectList_Load.cpp"

namespace {
uint8_t* g_slSelf = nullptr;
uint8_t* g_slDst[2] = {nullptr, nullptr};
bool sl_InSelf(const uint8_t* p) { return p >= g_slSelf && p < g_slSelf + 0x140; }
uint32_t __fastcall sl_MDE0(void* stream, void*, uint8_t* p) {
    if (sl_InSelf(p)) lab::rec(0x0042BDE0, stream, p);
    else lab::rec(0x0042BDE0, stream, 0x5EC0FFEEu);   // a frame cell (uninitialised before the read): its use shows in the later calls
    const uint32_t r = lab::ret32();
    lab::put32(p, 0, (r & 1) ? (uint32_t)((int)((r >> 1) % 5) - 1) : (lab::ret32() | 0x80000000u));   // big values only negative: cnt bounds a loop
    return lab::ret32();
}
uint32_t __fastcall sl_ME20(void* stream, void*, uint8_t* p) {
    lab::rec(0x0042BE20, stream, p);
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall sl_slot6(void* self, void*, uint8_t* p, uint32_t n) {
    lab::rec(6, self, n);
    for (uint32_t i = 0; i < n; i += 4) lab::put32(p, i, lab::ret32());
    return lab::ret32();
}
void* __fastcall sl_slot32(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(32, self, a, b, d);
    return g_slDst[lab::ret32() & 1] + 4;
}
} // namespace

LAB_TEST(0x0055AC20, 438, CSelectList_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055AC20;
    lab::CallMocks cm;
    cm.mock(0x00559100, (void*)&lab::MockU32<0x00559100, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&sl_MDE0);
    cm.mock(0x0042BE20, (void*)&sl_ME20);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0055AC35, 0x0055AC44, 0x0055AC4F, 0x0055AC5D, 0x0055AC68, 0x0055AC76, 0x0055AC84, 0x0055AC92, 0x0055ACA0, 0x0055ACAE, 0x0055ACBC, 0x0055ACCA, 0x0055ACD8,
              0x0055ACE6, 0x0055ACF4, 0x0055AD02, 0x0055AD10, 0x0055AD2E, 0x0055AD44, 0x0055AD72});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtList, vtStream;
    vtSelf.set(9, (void*)&lab::MockU32<9>::fn);
    vtList.set(3, (void*)&lab::MockU32<3>::fn);
    vtList.set(32, (void*)&sl_slot32);
    vtStream.set(6, (void*)&sl_slot6);
    alignas(16) uint8_t self[0x140], stream[0x20], dst0[0x50], dst1[0x50];
    g_slSelf = self;
    g_slDst[0] = dst0;
    g_slDst[1] = dst1;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(dst0, sizeof dst0);
    sc.add(dst1, sizeof dst1);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, dst0, sizeof dst0);
        lab::fill(c.rng, dst1, sizeof dst1);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x9E, vtList.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::put32(self, 0x106, (uint32_t)((int)c.rng.below(7) - 1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CSelectList_Load(self, nullptr, stream); });
    }
}
