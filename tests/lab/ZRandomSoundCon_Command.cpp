// Differential test: ZRandomSoundCon_Command (0x004A3A00, __thiscall, two stack arguments, RET 8; the first is a word) against the original code. The records (0x68 bytes each) at [this+0x7E], the count at
// this+0x76 (negative, 0, 1..4), the two command words at this+0x72 / 0x74 and the compared first dword of each record are driven so that: neither word matches, either word matches, the record key
// matches / differs, the start branch (cmd == word at 0x72) and the stop branch (the other word) both run, with [rec+0x18] null / non-null and the SRefToPtr result null / non-null.
// Mocked direct callees (arity from each target's own RET n): 0x004242C0 (SRefToPtr: __thiscall, ECX ignored, one stack argument, RET 4, mocked at 0x004A3A67; MockU32), 0x00454440 (~ZSoundObject body:
// __thiscall, no stack argument, plain RET, mocked at 0x004A3A74; MockU32) and 0x00454420 (operator delete: __cdecl, one argument, caller `add esp,4`, mocked at 0x004A3A7A). Global g_pSysInterface
// (0x006A8C64) is a pointer fixture (lab::SysIf); the engine object [sys+0x98] is the ECX of the SRefToPtr call. EAX = 0 (`xor eax,eax`), compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZRandomSoundCon_Command.cpp"

namespace {
uint32_t __cdecl rsDelete(uint32_t p) { lab::rec(0x00454420, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x004A3A00, 171, ZRandomSoundCon_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A3A00;
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&lab::MockU32<0x004242C0, uint32_t>::fn);
    cm.mock(0x00454440, (void*)&lab::MockU32<0x00454440>::fn);
    cm.mock(0x00454420, (void*)&rsDelete);
    cm.sites({0x004A3A67, 0x004A3A74, 0x004A3A7A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t recs[5 * 0x68];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        sys.fill(c.rng);
        lab::putp(self, 0x7E, recs);
        static const int32_t counts[] = {0, 1, 2, 3, 4, 5, -1, 1, 2, 3};
        lab::put32(self, 0x76, (uint32_t)counts[c.rng.below(10)]);
        const uint16_t w0 = (uint16_t)c.rng.u32(), w1 = (uint16_t)c.rng.u32();
        std::memcpy(self + 0x72, &w0, 2);
        std::memcpy(self + 0x74, &w1, 2);
        const uint32_t param = c.rng.u32();
        for (int k = 0; k < 5; ++k) {
            if (c.rng.below(3) != 0) lab::put32(recs, k * 0x68, param);                 // the record key matches
            if (c.rng.below(3) == 0) lab::put32(recs, k * 0x68 + 0x18, 0);              // no sound object reference
        }
        uint32_t cmd;
        switch (c.rng.below(4)) {
            case 0: cmd = w0; break;
            case 1: cmd = w1; break;
            case 2: cmd = (uint32_t)((uint16_t)c.rng.u32()); break;
            default: cmd = (c.rng.u32() & 0xFFFF0000u) | w1; break;                        // upper half junk: only the word is compared
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, param); }, [&] { return h2::impl::ZRandomSoundCon_Command(self, nullptr, cmd, param); });
    }
}
