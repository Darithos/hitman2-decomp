// Differential test: ZExplosive_vf087 (0x005046D0) against the original code. x87: FILD dword + FSTP float for three of the paths (run at FNLAB_PC=24/53/64 too).
//   0x00504C50  direct call, __thiscall (ECX = this), no stack argument; the result is ignored (`xor eax,eax` follows): mocked, logs ECX, returns a random EAX.
//   0x0043E7D0  TAIL CALL (E9 site 0x0050473C), ECX = this untouched, two stack arguments (RET 8, the id dword and the value dword): mocked, logs ECX and both arguments, pops 8 bytes,
//               returns a random EAX which must be the function's EAX.
// The six word fields compared with the id's low word are set so that each path is hit, including several fields equal at once (the first compare in the original's order wins) and ids whose
// low word matches but whose high word is random (only AX is compared). The value argument covers INT_MIN / INT_MAX / values above 2^24 (rounding to float) and random dwords.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZExplosive_vf087.cpp"

LAB_TEST(0x005046D0, 113, ZExplosive_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005046D0;
    lab::CallMocks cm;
    cm.mock(0x00504C50, (void*)&lab::MockU32<0x00504C50>::fn);
    cm.mock(0x0043E7D0, (void*)&lab::MockU32<0x0043E7D0, uint32_t, uint32_t>::fn);
    cm.sites({0x0050472E, 0x0050473C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t offs[6] = {0x4E, 0x3E, 0x4A, 0x4C, 0x50, 0x52};
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 16777217u, 16777216u, 0xFE000001u, 33554435u, 123456789u};
    for (int i = 0; i < 7000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint16_t f[6];
        for (int k = 0; k < 6; ++k) { f[k] = static_cast<uint16_t>(c.rng.u32()); memcpy(self + offs[k], &f[k], 2); }
        const uint32_t mode = c.rng.below(9);                                       // 0..5: id matches field mode; 6: no match; 7: several equal; 8: match with junk high word
        uint32_t id;
        if (mode < 6) {
            id = f[mode];
        } else if (mode == 6) {
            do { id = c.rng.u32() & 0xFFFFu; } while (id == f[0] || id == f[1] || id == f[2] || id == f[3] || id == f[4] || id == f[5]);
        } else if (mode == 7) {
            const uint32_t a = c.rng.below(6), b = c.rng.below(6);
            memcpy(self + offs[b], &f[a], 2);                                       // field b := field a (a later field equal to an earlier match)
            id = f[a];
        } else {
            id = f[c.rng.below(6)];
        }
        if (mode >= 6 || (c.rng.u32() & 1)) id |= (c.rng.u32() & 0xFFFF0000u);      // junk in the high word: only AX takes part in the compare
        const uint32_t val = (c.rng.u32() & 3) == 0 ? c.rng.u32() : special[c.rng.below(sizeof special / sizeof special[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, val); }, [&] { return h2::impl::ZExplosive_vf087(self, nullptr, id, val); });
    }
}
