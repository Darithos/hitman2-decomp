// Differential test: ZTTFONT_SetDataHandle (0x004C3BB0), __thiscall, one stack argument (RET 4). Global fixture g_pSysInterface (sysif.h): [sys+0x18A0] -> holder, [holder+0x18] -> manager object
// whose slot 3 (0xC/4, one stack argument, RET 4) is a mock returning a pointer INTO a test block (its dword at +4 is a small offset, so r + [r+4] stays inside the block that holds the record count
// at +8). The result is used as a pointer by the original, so the mock never returns a random value.
//   LIMIT: the manager's real slot-3 target is mocked (RET 4 from the single push).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZTTFONT_SetDataHandle.cpp"

namespace {
uint8_t* g_blk = nullptr;
uint32_t __fastcall M3(void* self, void*, uint32_t a) { lab::rec(3, self, a); return (uint32_t)(uintptr_t)(g_blk + 0x10 * (lab::ret32() % 3)); }
}

LAB_TEST(0x004C3BB0, 89, ZTTFONT_SetDataHandle) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C3BB0;
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100], holder[0x40], mgr[0x40], blk[0x200];
    g_blk = blk;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(holder, sizeof holder);
    sc.add(mgr, sizeof mgr);
    sc.add(blk, sizeof blk);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, blk, sizeof blk);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, holder);
        lab::putp(holder, 0x18, mgr);
        lab::putp(mgr, 0, vt.slot);
        for (int k = 0; k < 3; ++k) lab::put32(blk, 0x10 * k + 4, 0x20 + 4 * c.rng.below(8));    // r + [r+4] stays within blk (r+0x20..0x3C; +8 read inside)
        const uint32_t h = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, h); }, [&] { return h2::impl::ZTTFONT_SetDataHandle(self, nullptr, h); });
    }
}
