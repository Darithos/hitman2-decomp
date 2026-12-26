// Differential test: CCutSequenceSoundInRoot_Command (0x00494840, __thiscall, command word + one unused argument, RET 8) against the original code. g_pSysInterface (0x006A8C64) is a
// declared pointer global to a 0x2000-byte block; the dword at +0x189C points at a mock object with a vtable whose slot 49 (0xC4, no stack argument) returns a pointer from a list
// of target blocks or null (target byte +0x1209 is cleared when non-null), and is null in one case in five. The word at this+0x7B (unaligned) equals the low word of the command
// about half of the time (high bits random). EAX must be 0 in full.
#include "lab.h"
#include "../../src/game/CCutSequenceSoundInRoot_Command.cpp"

LAB_TEST(0x00494840, 51, CCutSequenceSoundInRoot_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00494840;
    lab::MockVT vt;
    vt.set(49, (void*)&lab::MockPtr<49>::fn);
    alignas(16) uint8_t self[0x100], sysif[0x2000], obj[0x40], tgtA[0x1280], tgtB[0x1280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(tgtA, sizeof tgtA);
    sc.add(tgtB, sizeof tgtB);
    sc.globalPtr(0x006A8C64, sysif, sizeof sysif);
    lab::g_retPtrs = {tgtA, tgtB, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysif, sizeof sysif);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, tgtA, sizeof tgtA);
        lab::fill(c.rng, tgtB, sizeof tgtB);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.below(5) == 0) lab::put32(sysif, 0x189C, 0u); else lab::putp(sysif, 0x189C, obj);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysif);
        uint32_t cmd = c.rng.u32();
        if (c.rng.below(2) == 0) { uint16_t w; memcpy(&w, self + 0x7B, 2); cmd = (cmd & 0xFFFF0000u) | w; }
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, arg); }, [&] { return h2::impl::CCutSequenceSoundInRoot_Command(self, nullptr, cmd, arg); });
    }
    lab::g_retPtrs.clear();
}
