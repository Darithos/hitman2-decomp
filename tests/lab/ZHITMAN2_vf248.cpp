// Differential test: ZHITMAN2_vf248 (0x00521650) against the original code. Global fixture 0x006A8C64 (lab::SysIf: only the dword at +0x189C is read, never dereferenced).
//   The tail jump `jmp 0x00471C90` (E9, mocked at its site 0x00521689: __thiscall, 1 stack arg, scripted full EAX) is reached only when all four guards pass; each guard is driven both ways
//   (sys+0x189C zero / non-zero, this+0x128 zero / non-zero, the flag word with bit 10 set/clear x bit 1 set/clear, the byte at +0xB61 with bit 5 set/clear and other bits). The log
//   shows ECX (= this) and the argument; the full EAX (0 or the callee's EAX) is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf248.cpp"

LAB_TEST(0x00521650, 67, ZHITMAN2_vf248) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00521650;
    lab::CallMocks cm;
    cm.mock(0x00471C90, (void*)&lab::MockU32<0x00471C90, uint32_t>::fn);
    cm.sites({0x00521689});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t m = c.rng.u32();
        // favour the all-guards-pass combination (bit set = guard open)
        const bool openA = (m & 7) != 0, openB = (m & 0x18) != 0x18, openD = (m & 0x180) != 0x180;
        lab::put32(sys.blk, 0x189C, openA ? (1u + c.rng.below(0xFFFFFF)) : 0u);
        lab::put32(self, 0x128, openB ? (1u + c.rng.below(0xFFFFFF)) : 0u);
        uint32_t f = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: f &= ~0x400u; break;                                           // bit 10 clear: the al test is skipped whatever bit 1 says
            case 1: f |= 0x400u; f |= 2u; break;                                   // both set
            case 2: f |= 0x400u; f &= ~2u; break;                                  // bit 10 set, bit 1 clear -> 0
            default: break;
        }
        lab::put32(self, 0x440, f);
        uint8_t b = (uint8_t)c.rng.u32();
        b = openD ? (uint8_t)(b & ~0x20u) : (uint8_t)(b | 0x20u);
        self[0xB61] = b;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZHITMAN2_vf248(self, nullptr, a1); });
    }
}
