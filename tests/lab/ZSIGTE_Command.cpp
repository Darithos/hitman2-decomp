// Differential test: ZSIGTE_Command (0x004A2CF0, __thiscall, two stack arguments, RET 8) against the original code. g_pSysInterface fixture (sysif.h).
// Mocks: UpdateCrossHair 0x004A2B50 (__thiscall, no arg), GeomRefToPtr 0x00424330 (__thiscall, 1 arg, returns the geom block or null), Activate 0x004A2770
// (__thiscall, 1 arg). The geom block's vtable: slot 48 (1 arg; logs only the low byte: the original pushes a setz byte with ECX junk above it, see the
// source header), slots 11 / 12 (no arg). msg matches one of the five registered ids (or none), data[0] in {2,4,5,other}, the counter at +0xFC around 0/1.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZSIGTE_Command.cpp"

namespace {
uint32_t __fastcall ZsiCmdT_Vf48(void* self, void*, uint32_t on) { lab::rec(48, self, on & 0xFFu); return lab::ret32(); }
}

LAB_TEST(0x004A2CF0, 389, ZSIGTE_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004A2CF0;
    lab::CallMocks cm;
    cm.mock(0x004A2B50, (void*)&lab::MockU32<0x004A2B50>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x004A2770, (void*)&lab::MockU32<0x004A2770, uint32_t>::fn);
    cm.sites({0x004A2D02, 0x004A2D23, 0x004A2D5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t data[0x20];
    lab::MockVT vt;
    vt.set(48, (void*)&ZsiCmdT_Vf48);
    vt.set(11, (void*)&lab::MockU32<11>::fn);
    vt.set(12, (void*)&lab::MockU32<12>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(data, sizeof data);
    sys.declare(sc);
    lab::g_retPtrs = {geom, nullptr};
    static const uint32_t offs[] = {0xF9, 0xF7, 0x72, 0x91, 0xB3};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, data, sizeof data);
        sys.fill(c.rng);
        lab::putp(geom, 0, vt.slot);
        lab::putp(self, 0x78, geom);
        uint32_t msg = c.rng.u32();
        const uint32_t pick = c.rng.below(6);
        if (pick < 5) msg = (msg & 0xFFFF0000u) | lab::get32(self, offs[pick]) & 0xFFFFu;
        if ((c.rng.u32() & 3) == 0) {   // id F9 equal to another id: crosshair update and then the other handler
            const uint32_t w = lab::get32(self, offs[1 + c.rng.below(4)]) & 0xFFFFu;
            self[0xF9] = (uint8_t)w; self[0xFA] = (uint8_t)(w >> 8);
            msg = (msg & 0xFFFF0000u) | w;
        }
        static const uint32_t codes[] = {2, 4, 5, 0, 1, 3, 6, 0x80000004u};
        lab::put32(data, 0, codes[c.rng.below(8)]);
        static const int32_t cnt[] = {-1, 0, 1, 2, 0x7FFFFFFF, (int32_t)0x80000000};
        if (c.rng.u32() & 1) lab::put32(self, 0xFC, (uint32_t)cnt[c.rng.below(6)]);
        if (c.rng.u32() & 1) lab::put32(self, 0x74, 0);
        const uint32_t m16 = msg & 0xFFFFu;
        const bool derefs = m16 == (lab::get32(self, 0x91) & 0xFFFFu) || m16 == (lab::get32(self, 0xB3) & 0xFFFFu);
        void* const d = !derefs && (c.rng.u32() & 1) ? nullptr : (void*)data;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, d); }, [&] { return h2::impl::ZSIGTE_Command(self, nullptr, msg, d); });
    }
}
