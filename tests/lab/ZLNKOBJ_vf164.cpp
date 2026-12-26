// Differential test: ZLNKOBJ_vf164 (0x0047D0C0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf, with the chain
// sysif+0x18A0 -> A, A+0x18 -> B (a mock object with a MockVT), and the virtual call B.vtable[0xA0/4] (slot 40, mocked: it logs this and the argument and returns a pointer
// to a 512-byte table of the test). Cases: the argument's low byte 0 (no call), the table byte 0xFF (EAX = 0xFFFFFFFF) and any other byte (zero-extended).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf164.cpp"

namespace {
uint8_t* g_tab = nullptr;                                                   // the table the slot-40 mock returns a pointer to (set per test)
uint32_t __fastcall M40(void* self, void*, uint32_t a) {
    lab::rec(40, self, a);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_tab));
}
} // namespace

LAB_TEST(0x0047D0C0, 73, ZLNKOBJ_vf164) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047D0C0;
    lab::MockVT vt;
    vt.set(40, (void*)&M40);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t cobj[0x80];
    alignas(16) uint8_t aobj[0x40];
    alignas(16) uint8_t bobj[0x40];
    alignas(16) uint8_t tab[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cobj, sizeof cobj);
    sc.add(aobj, sizeof aobj);
    sc.add(bobj, sizeof bobj);
    sc.add(tab, sizeof tab);
    sys.declare(sc);
    g_tab = tab;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cobj, sizeof cobj);
        lab::fill(c.rng, aobj, sizeof aobj);
        lab::fill(c.rng, bobj, sizeof bobj);
        lab::fill(c.rng, tab, sizeof tab);
        sys.fill(c.rng);
        lab::putp(self, 0x08, cobj);
        lab::putp(sys.blk, 0x18A0, aobj);
        lab::putp(aobj, 0x18, bobj);
        lab::putp(bobj, 0, vt.slot);
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(8) == 0) a1 &= ~0xFFu;                              // BL == 0: EAX = 0xFFFFFFFF, no call
        if (c.rng.coin()) tab[a1 & 0xFFu] = 0xFF;                           // the table byte the original reads is 0xFF: EAX = 0xFFFFFFFF
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZLNKOBJ_vf164(self, nullptr, a1); });
    }
}
