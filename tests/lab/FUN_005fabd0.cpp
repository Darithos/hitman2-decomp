// Differential test: FUN_005fabd0 (0x005FABD0, __thiscall(dst, want, got, where), RET 0x10) against the original code. this (0x60 bytes, MockVT slot 2 with one stack argument) holds the
// block index +0x22 (0 or 1), the per-block data / flag dwords, the block sizes +0x3B / +0x4B, the read offset +0x53 (<= both sizes, so the byte count is never negative) and the data base
// +0x43 = a 0x100-byte test buffer. Driven: the finished flag +0x26, an empty block, last / not-last block, +0x47, want around the bytes available (below / equal / above), dst and where null
// or not, the block count +0x2B equal to idx+1 (index wraps). EAX compared in full; dst, got, where, the data buffer and this are Scene blocks.
#include "lab.h"
#include "../../src/engine/FUN_005fabd0.cpp"

LAB_TEST(0x005FABD0, 349, FUN_005fabd0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, int32_t, uint32_t*, uint32_t*);
    const Fn original = (Fn)0x005FABD0;
    alignas(16) uint8_t self[0x60], data[0x100], dst[0x60], outs[8];
    lab::MockVT vt;
    vt.set(2, (void*)&lab::MockU32<2, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(data, sizeof data); sc.add(dst, sizeof dst); sc.add(outs, sizeof outs);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, data, sizeof data); lab::fill(c.rng, dst, sizeof dst); lab::fill(c.rng, outs, sizeof outs);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = c.rng.u32();
        self[0x26] = (m % 8 == 0) ? (uint8_t)(1 + c.rng.u32() % 255) : 0;
        const uint32_t idx = (m >> 3) & 1;
        lab::put32(self, 0x22, idx);
        if ((m >> 4) % 6 == 0) lab::put32(self, 0x12 + 4 * idx, 0);
        const uint32_t off = c.rng.u32() % 0x20;
        lab::put32(self, 0x53, off);
        lab::put32(self, 0x3B, off + c.rng.u32() % 0x20);
        lab::put32(self, 0x4B, off + c.rng.u32() % 0x20);
        lab::putp(self, 0x43, data);
        if ((m >> 8) & 1) self[0x47] = 0;
        if ((m >> 9) & 1) lab::put32(self, 0x2B, idx + 1);
        const uint32_t last = lab::get32(self, 0x1A + 4 * idx) & 1;
        const int32_t avail = (int32_t)((last ? lab::get32(self, 0x4B) : lab::get32(self, 0x3B)) - off);
        int32_t want;
        switch ((m >> 10) % 4) {
            case 0: want = avail; break;
            case 1: want = avail > 0 ? avail - 1 : 0; break;
            case 2: want = avail + 1; break;
            default: want = (int32_t)(c.rng.u32() % 0x30); break;
        }
        void* const d = ((m >> 12) % 5 == 0) ? nullptr : (void*)dst;
        uint32_t* const got = (uint32_t*)outs;
        uint32_t* const where = ((m >> 15) & 1) ? nullptr : (uint32_t*)(outs + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, d, want, got, where); }, [&] { return h2::impl::FUN_005fabd0(self, nullptr, d, want, got, where); });
    }
}
