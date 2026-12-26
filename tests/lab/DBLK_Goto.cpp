// Differential test: DBLK_Goto (0x005BFDD0, __thiscall, one stack argument, RET 4) against the original code; entryEax (the original through lab::EaxThunk);
// EAX compared in full. Fixtures: this (+8 cursor) and a generated record stream: 1..40 records of every type (0..14, 63, with random bit 6 / bit 7), payloads
// of the right size (8 / 4 / zero-terminated string / dword size 0..8 + bytes / none), ended by a type-6 or 0xFF record, followed by random bytes; the
// cursor starts at the first record (sometimes directly at the end record). lCount: 0, small positive / negative values around the record count.
// Mock: 0x005C0060 GetType (thiscall RET, at 0x005BFE1C / 0x005BFE61 / 0x005BFEF3): logs the record and returns its real type in AL (0xFF or byte & 0x3F,
// as the real one) with random upper bits (the original uses only AL).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/DBLK_Goto.cpp"

namespace {
alignas(16) uint8_t Dg_self[0x10], Dg_buf[0x800];
uint32_t __fastcall Dg_GetType(void* s, void*) {
    lab::rec(0x005C0060u, s);
    const uint8_t b = *(const uint8_t*)s;
    const uint32_t al = (b == 0xFF) ? 0xFFu : (uint32_t)(b & 0x3F);
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
}

LAB_TEST(0x005BFDD0, 524, DBLK_Goto) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    lab::EaxThunk th(0x005BFDD0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C0060, (void*)&Dg_GetType);
    cm.sites({0x005BFE1C, 0x005BFE61, 0x005BFEF3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Dg_self, sizeof Dg_self);
    sc.add(Dg_buf, sizeof Dg_buf);
    static const uint8_t kTypes[] = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 63};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, Dg_self, sizeof Dg_self);
        lab::fill(c.rng, Dg_buf, sizeof Dg_buf);
        size_t o = 0;
        const uint32_t nrec = c.rng.below(5) == 0 ? 0 : 1 + c.rng.below(40);
        for (uint32_t r = 0; r < nrec; ++r) {
            const uint8_t ty = kTypes[c.rng.below(sizeof kTypes)];
            uint8_t b = ty;
            if (r != 0 && c.rng.below(3) == 0) b |= 0x40;
            if (c.rng.below(4) == 0) b |= 0x80;
            Dg_buf[o++] = b;
            switch (ty) {
                case 1: o += 8; break;
                case 2: case 3: case 8: case 10: case 11: o += 4; break;
                case 4: case 5: { const uint32_t n = c.rng.below(6); for (uint32_t k = 0; k < n; ++k) Dg_buf[o++] = (uint8_t)(1 + c.rng.below(255)); Dg_buf[o++] = 0; break; }
                case 7: case 9: case 12: { const uint32_t n = c.rng.below(9); lab::put32(Dg_buf, o, 4 + n); o += 4 + n; break; }   // the size dword counts itself
                default: break;
            }
        }
        Dg_buf[o++] = c.rng.coin() ? 0xFF : (uint8_t)(6 | (c.rng.u32() & 0x80));
        // the bytes after the end record must stop a random-type step too: a few end records
        for (int k = 0; k < 24; ++k) Dg_buf[o + k] = 0xFF;
        lab::putp(Dg_self, 8, Dg_buf);
        int32_t lc;
        switch (c.rng.below(6)) {
            case 0: lc = 0; break;
            case 1: case 2: lc = 1 + (int32_t)c.rng.below(nrec + 3); break;
            case 3: case 4: lc = -1 - (int32_t)c.rng.below(nrec + 3); break;
            default: lc = c.rng.coin() ? -(int32_t)nrec : (int32_t)nrec; break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Dg_self, lc); }, [&] { return h2::impl::DBLK_Goto(Dg_self, k, lc); });
    }
}
