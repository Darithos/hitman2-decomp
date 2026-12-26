// Differential test: ZAllocMany_vf202 (0x004605C0) against the original code. All three direct callees are mocked:
//   0x00460590  __thiscall(this, reader), RET 4, result ignored
//   0x005C1330  __thiscall on the reader, no stack args, plain RET: zero about half of the time, otherwise a random non-zero full EAX (the original tests the whole EAX)
//   0x00460600  __thiscall(this), no stack args, plain RET: its full random EAX is what the original returns on the third path
// The three EAX results are compared in full: 0 (reader says no), p = the dword at this+0x6E (flag bit 10 set), the 0x00460600 result (bit 10 clear). The flag dword
// is built so that only bit 10 decides (the other bits, including bits 11..17 whose NOT sits in DL, are random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf202.cpp"

LAB_TEST(0x004605C0, 56, ZAllocMany_vf202) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);                    // RET 8
    const Fn original = (Fn)0x004605C0;
    lab::CallMocks cm;
    cm.mock(0x00460590, (void*)&lab::MockU32<0x00460590, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x00460600, (void*)&lab::MockU32<0x00460600>::fn);
    cm.sites({0x004605C9, 0x004605D0, 0x004605EE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t blkP[2][0x40];                                             // *(this+0x6E): the pointer is returned on the "bit 10 set" path, so use two of them
    alignas(16) uint8_t blkQ[2][0x80];                                             // *(P+8) -> flags at +0x3C
    alignas(16) uint8_t reader[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : blkP) sc.add(b, sizeof b);
    for (auto& b : blkQ) sc.add(b, sizeof b);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : blkP) lab::fill(c.rng, b, sizeof b);
        for (auto& b : blkQ) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, reader, sizeof reader);
        const unsigned pi = c.rng.u32() & 1, qi = c.rng.u32() & 1;
        lab::putp(self, 0x6E, blkP[pi]);                                           // unaligned pointer field
        lab::putp(blkP[pi], 8, blkQ[qi]);
        uint32_t w = lab::get32(blkQ[qi], 0x3C);
        switch (i & 3) {
            case 0: w |= 0x400u; break;                                            // bit 10 set
            case 1: w &= ~0x400u; break;                                           // bit 10 clear
            case 2: w = (w | 0x400u) & ~0x3FFu; break;                             // set, low bits clear
            default: w = (w & ~0x400u) | 0x3FBFFu | 0x800u; break;                 // clear, all neighbouring bits set
        }
        lab::put32(blkQ[qi], 0x3C, w);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); },
                  [&] { return h2::impl::ZAllocMany_vf202(self, nullptr, a1, reader); });
    }
}
