// Differential test: DBLK_LookupRemap (0x005BFAF0, __thiscall, 5 stack args, RET 0x14) against the original code. EAX compared in full.
//   A random record stream (every type 0..63 with random high bits, 0xFF terminator) in an arena; type 12 records with a length dword above 0xFFFFFF (the original masks it
//   for the sub-block length but not for Next) jump 16 MB ahead into a second window of the same arena.
//   0x005BFAF0 (recursive call, site 0x005BFB85; ECX = the local DBLK, 5 args, RET 0x14): a __fastcall mock that logs the 4 dwords of the local DBLK and the 5 arguments.
//   snd: a mock REFTAB with slot 18 (RunInitNxtRef(RefRun*), RET 4: fills the run with 3 scripted dwords) and slot 21 (RunNxtRefPtr(RefRun*), RET 4: logs the run, bumps
//   run[1], returns one of 4 entries {value, new value} or null) -- the run must be the same buffer for both calls.
//   msg null a fifth of the time, snd null a fifth of the time, bTest = 0 / 1 in the low byte with junk above it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/DBLK_LookupRemap.cpp"

namespace {
alignas(16) uint8_t dblk5bfaf0_self[0x10];
alignas(16) uint8_t dblk5bfaf0_geom[0x40];
alignas(16) uint8_t dblk5bfaf0_msg[0x40];
alignas(16) uint8_t dblk5bfaf0_snd[0x10];
alignas(16) uint8_t dblk5bfaf0_ent[0x20];
uint8_t* dblk5bfaf0_arena = nullptr;
const uint32_t dblk5bfaf0_W = 0x400, dblk5bfaf0_FAR = 0x01000000;
const uint32_t dblk5bfaf0_vals[4] = {0x11111111u, 0x80000003u, 0x00000002u, 0x7FFFFFFFu};

uint32_t __fastcall dblk5bfaf0_Rec(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t* s = (const uint32_t*)self;
    lab::rec(0x005BFAF0, nullptr, s[0], s[1], s[2], s[3], a1, a2, a3, a4, a5);
    return lab::ret32();
}
void __fastcall dblk5bfaf0_V18(void* self, void*, uint32_t* run) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) run[k] = lab::ret32();
}
const uint32_t* __fastcall dblk5bfaf0_V21(void* self, void*, uint32_t* run) {
    lab::rec(21, self, run[0], run[1], run[2]);
    run[1] += 1;
    const uint32_t r = lab::ret32() % 6;
    return r < 4 ? (const uint32_t*)(dblk5bfaf0_ent + 8 * r) : nullptr;
}

// write one random record at arena+pos; returns the next position (or 0xFFFFFFFF when the stream must end)
uint32_t dblk5bfaf0_Emit(lab::Rng& r, uint8_t* a, uint32_t pos, bool& farUsed) {
    uint8_t* p = a + pos;
    static const uint8_t pick[] = {8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 1, 2, 3, 4, 5, 6, 7, 0, 13, 40, 63};
    uint32_t t = pick[r.below(sizeof pick)];
    uint8_t hi = (uint8_t)(r.below(4) << 6);
    if ((t | hi) == 0xFFu) hi = 0x40;
    p[0] = (uint8_t)(t | hi);
    auto putv = [&](uint32_t off, uint32_t v) { lab::put32(p, off, v); };
    auto refv = [&]() -> uint32_t {
        switch (r.below(6)) {
        case 0: return 0u;
        case 1: return 0x80000000u;
        case 2: return 1u + r.below(12);
        case 3: return 0x80000000u | (1u + r.below(12));
        case 4: return r.u32();
        default: return r.below(14);
        }
    };
    switch (t) {
    case 1: return pos + 9;
    case 2: case 3: return pos + 5;
    case 4: case 5: {
        const uint32_t k = r.below(7);
        for (uint32_t i = 0; i < k; ++i) p[1 + i] = (uint8_t)(1 + r.below(255));
        p[1 + k] = 0;
        return pos + k + 2;
    }
    case 7: { const uint32_t L = 4 + r.below(12); putv(1, L); return pos + L + 1; }
    case 8: putv(1, refv()); return pos + 5;
    case 9: {
        const uint32_t n = r.below(6);
        const uint32_t L = 4 * (n + 1) + r.below(4);
        putv(1, L);
        for (uint32_t i = 0; i < (L >> 2) - 1; ++i) putv(5 + 4 * i, refv());
        return pos + L + 1;
    }
    case 10: putv(1, r.below(4) == 0 ? 0u : r.below(16)); return pos + 5;
    case 11: putv(1, r.below(3) ? dblk5bfaf0_vals[r.below(4)] : r.u32()); return pos + 5;
    case 12: {
        if (!farUsed && pos < dblk5bfaf0_W - 0x40 && r.below(4) == 0) {
            farUsed = true;
            const uint32_t L = dblk5bfaf0_FAR + 0x10 + r.below(8);
            putv(1, L);
            return pos + L + 1;
        }
        const uint32_t L = 4 + r.below(24);
        putv(1, L);
        return pos + L + 1;
    }
    default: return pos + 1;      // 0, 6, 13..63: length 0
    }
}
} // namespace

LAB_TEST(0x005BFAF0, 642, DBLK_LookupRemap) {
    if (!dblk5bfaf0_arena)
        dblk5bfaf0_arena = (uint8_t*)VirtualAlloc(nullptr, dblk5bfaf0_FAR + 2 * dblk5bfaf0_W, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!dblk5bfaf0_arena) { c.fail("arena allocation failed"); return; }
    uint8_t* const A = dblk5bfaf0_arena;
    lab::CallMocks cm;
    cm.mock(0x005BFAF0, (void*)&dblk5bfaf0_Rec);
    cm.sites({0x005BFB85});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&dblk5bfaf0_V18);
    vt.set(21, (void*)&dblk5bfaf0_V21);
    lab::Scene sc;
    sc.add(dblk5bfaf0_self, sizeof dblk5bfaf0_self);
    sc.add(dblk5bfaf0_geom, sizeof dblk5bfaf0_geom);
    sc.add(dblk5bfaf0_msg, sizeof dblk5bfaf0_msg);
    sc.add(dblk5bfaf0_snd, sizeof dblk5bfaf0_snd);
    sc.add(dblk5bfaf0_ent, sizeof dblk5bfaf0_ent);
    sc.add(A, dblk5bfaf0_W);
    sc.add(A + dblk5bfaf0_FAR, 2 * dblk5bfaf0_W);
    typedef uint32_t(__thiscall* Fn)(void*, const void*, uint32_t, const void*, void*, uint32_t);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dblk5bfaf0_self, sizeof dblk5bfaf0_self);
        lab::fill(c.rng, dblk5bfaf0_geom, sizeof dblk5bfaf0_geom);
        lab::fill(c.rng, dblk5bfaf0_msg, sizeof dblk5bfaf0_msg);
        lab::fill(c.rng, dblk5bfaf0_snd, sizeof dblk5bfaf0_snd);
        lab::fill(c.rng, A, dblk5bfaf0_W);
        lab::fill(c.rng, A + dblk5bfaf0_FAR, 2 * dblk5bfaf0_W);
        for (int k = 0; k < 4; ++k) {
            lab::put32(dblk5bfaf0_ent, 8 * k, c.rng.below(3) ? dblk5bfaf0_vals[c.rng.below(4)] : c.rng.u32());
            lab::put32(dblk5bfaf0_ent, 8 * k + 4, c.rng.u32());
        }
        lab::putp(dblk5bfaf0_snd, 0, vt.slot);
        // the record stream
        const uint32_t start = c.rng.below(16);
        uint32_t pos = start;
        bool farUsed = false;
        const uint32_t nrec = c.rng.below(12);
        uint32_t limit = dblk5bfaf0_W - 0x40;
        for (uint32_t k = 0; k < nrec; ++k) {
            const uint32_t nx = dblk5bfaf0_Emit(c.rng, A, pos, farUsed);
            if (nx >= dblk5bfaf0_FAR) limit = dblk5bfaf0_FAR + 2 * dblk5bfaf0_W - 0x40;
            if (nx >= limit) { A[pos] = 0xFF; pos = 0xFFFFFFFFu; break; }
            pos = nx;
        }
        if (pos != 0xFFFFFFFFu) A[pos] = 0xFF;
        lab::put32(dblk5bfaf0_self, 0xC, (uint32_t)(uintptr_t)(A + start));
        const uint32_t nGeom = c.rng.below(11);
        const void* msg = c.rng.below(5) == 0 ? nullptr : (const void*)dblk5bfaf0_msg;
        void* snd = c.rng.below(5) == 0 ? nullptr : (void*)dblk5bfaf0_snd;
        const uint32_t bt = (c.rng.u32() & 0xFFFFFF00u) | (c.rng.u32() & 1u);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return ((Fn)0x005BFAF0)(dblk5bfaf0_self, dblk5bfaf0_geom, nGeom, msg, snd, bt); },
                  [&] { return h2::impl::DBLK_LookupRemap(dblk5bfaf0_self, nullptr, (const uint32_t*)dblk5bfaf0_geom, nGeom, (const uint32_t*)msg, snd, bt); });
    }
}
