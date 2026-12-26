// Differential test: ZROOM_vf218 (0x0044F290) against the original code.
//
// Mock world: this+0x48 -> chain of 5 nodes (+0x08 byte b, +0x0C link / pairs) whose pairs are (lo, hi|tag): tag 2 = copy into the output buffer, tag 0 = walk
// the 0x70-byte records lo..hi, other tags = ignored. Record +0x54 -> mock object (vtable at dword 0, +8 -> a flags block whose +0x3C is tested against 0x10002C00).
// Slot 163 (0x28C, no args) and slot 115 (0x1CC, one arg) are naked pass-through mocks that, like the real callees, sometimes return WITHOUT writing EAX (entry EAX
// = the vtable pointer for 163, the result of 163 for 115). The two vtables sit 0x10000 apart, so bit 16 of the pass-through result varies: a missing EAX preload in
// the reimplementation is caught. The mocks also scribble on the chain / flags / head pointer (re-reads after calls are tested). A call budget makes the
// random world terminate (the original re-walks the chain once per counted object). A second phase uses 260 records to reach the 0x100 cap of the count.
#include "lab.h"
#include <new>
#include "../../src/engine/ZROOM_vf218.cpp"

namespace {

constexpr int kNodes = 5;
constexpr int kObjs = 8;
constexpr int kFlags = 8;

struct World {
    uint8_t* self = nullptr;
    uint8_t (*node)[0x40] = nullptr;
    uint8_t* recs = nullptr;
    int nRec = 0;
    uint8_t (*objs)[0x20] = nullptr;
    uint8_t (*flags)[0x40] = nullptr;
    int mode = 0;             // 0 random world, 1 cap world
    int budget = 40;
    int capAfter = 0;
    int n163 = 0, n115 = 0;
    int variant = 0;
};
World E;

uint32_t recAddr(int i) { return (uint32_t)(uintptr_t)(E.recs + 0x70 * i); }

uint32_t flagVal(lab::Rng& r) {
    static const uint32_t k[] = {0u, 0x10000000u, 0x2000u, 0x800u, 0x400u, 0x10002C00u, 0xEFFFD3FFu, 0x10000400u, 0x00002800u};
    const uint32_t x = r.u32();
    switch (x & 3) {
        case 0: return k[(x >> 2) % (sizeof k / sizeof k[0])];
        case 1: return r.u32() & ~0x10002C00u;
        case 2: return r.u32() | 0x00000400u;
        default: return (x & 4) ? 0u : r.u32();
    }
}

struct Pair { uint32_t w0, w1; };
// kind 0 = walk (tag 0), 1 = copy (tag 2), 2 = other tag. valid: every pointer-like value is shaped like a record range (safe when the data is re-interpreted).
Pair mkPair(lab::Rng& r, int kind, bool valid) {
    Pair p;
    const int nr = E.nRec;
    if (kind == 0 || valid) {
        const int i = (int)r.below((uint32_t)nr);
        uint32_t lo = recAddr(i);
        uint32_t hi;
        switch (r.below(7)) {
            case 0: hi = recAddr(i); break;                                           // lo == hi: one record
            case 1: hi = recAddr(i) - 8; break;                                       // hi < lo: skipped
            case 2: hi = recAddr(i) + 0x68; break;                                    // still one record
            case 3: { const int j = i + (int)r.below((uint32_t)(nr - i)); hi = recAddr(j) + (r.below(0x70) & ~7u); break; }
            case 4: hi = recAddr(nr - 1); break;
            case 5: hi = (i + 1 < nr) ? recAddr(i) + 0x70 : recAddr(i); break;       // two records
            default: hi = recAddr(i) + 0x70 - 8; break;
        }
        uint32_t tag = 0;
        if (kind == 1) tag = 2;
        else if (kind == 2) { static const uint32_t t[] = {1, 3, 4, 5, 6, 7}; tag = t[r.below(6)]; }
        p.w0 = lo | r.below(8);
        p.w1 = (hi & ~7u) | tag;
        return p;
    }
    if (kind == 1) { p.w0 = r.u32(); p.w1 = (r.u32() & ~7u) | 2u; return p; }
    static const uint32_t t[] = {1, 3, 4, 5, 6, 7};
    p.w0 = r.u32();
    p.w1 = (r.u32() & ~7u) | t[r.below(6)];
    return p;
}

uint8_t* pairAt(int k, int idx) {
    const uint8_t b = E.node[k][8];
    return E.node[k] + 0x0C + ((b & 1) ? 4 : 0) + 8 * idx;
}

void scribble(void* obj, lab::Rng& cr) {
    (void)cr;
    const uint32_t r = lab::ret32();
    if ((r & 7) != 0) return;
    const uint32_t s = lab::ret32();
    switch ((r >> 3) % 6) {
        case 0: lab::putp(obj, 8, E.flags[s % kFlags]); break;
        case 1: { lab::Rng q(s); lab::put32(E.flags[s % kFlags], 0x3C, flagVal(q)); break; }
        case 2: lab::putp(E.self, 0x48, (s % 6 == 0) ? nullptr : (void*)E.node[s % kNodes]); break;
        case 3: {
            const int k = (int)(s % kNodes);
            const uint8_t b = E.node[k][8];
            if (b == 1) E.node[k][8] = 0;
            else if (b == 0) { E.node[k][8] = 1; lab::putp(E.node[k], 0xC, (k + 1 < kNodes && (s & 0x100)) ? (void*)E.node[k + 1] : nullptr); }
            break;
        }
        case 4: {
            const int k = (int)(s % kNodes);
            if (E.node[k][8] & 1) { const int j = (int)((s >> 8) % kNodes); lab::putp(E.node[k], 0xC, (j > k) ? (void*)E.node[j] : nullptr); }
            break;
        }
        default: {
            const int k = (int)(s % kNodes);
            const uint8_t b = E.node[k][8];
            if (b >= 2) {
                lab::Rng q(s | 1);
                const Pair p = mkPair(q, (int)(q.below(3)), true);
                uint8_t* at = pairAt(k, (int)(q.below((uint32_t)(b / 2))));
                lab::put32(at, 0, p.w0);
                lab::put32(at, 4, p.w1);
            }
            break;
        }
    }
}

uint32_t __cdecl H163(void* obj, uint32_t eaxIn) {
    lab::rec(163, obj);
    ++E.n163;
    if (E.mode == 2) {                                   // phase 3: the first vf163 call rewrites the head node's header / link: the original re-reads them after the calls
        if (E.n163 == 1) {
            uint8_t* n0 = E.node[0];
            if (E.variant == 0) n0[8] = (uint8_t)(n0[8] | 1);
            else if (E.variant == 1) n0[8] = (uint8_t)(n0[8] & ~1);
            else lab::putp(n0, 0xC, E.recs + 0x70 * 3);
        }
        return 0;
    }
    if (E.mode == 1) {
        if (E.n163 == E.capAfter + 1) lab::put32(pairAt(0, 1), 4, (recAddr(0) - 8) & ~7u);   // from the next walk on the walk pair is empty (lo > hi): only the copy pair repeats
        return E.n163 > E.capAfter ? 0u : 0x10000u;
    }
    if (E.n163 > E.budget) return lab::ret32() & ~0x10000u;
    lab::Rng cr(1);
    scribble(obj, cr);
    const uint32_t r = lab::ret32();
    switch ((r >> 8) & 3) {
        case 0:
        case 1: return eaxIn;                                   // the callee wrote nothing to EAX
        case 2: return lab::ret32() | 0x10000u;
        default: return lab::ret32() & ~0x10000u;
    }
}
uint32_t __cdecl H115(void* obj, uint32_t eaxIn, uint32_t arg) {
    lab::rec(115, obj, arg);
    ++E.n115;
    if (E.mode == 1) return 0;
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1:
        case 2: return r & 0xFFFFFF00u;
        default: return r | 1u;
    }
}
__declspec(naked) void M163() {      // __thiscall, no stack args
    __asm {
        push eax
        push ecx
        call H163
        add  esp, 8
        ret
    }
}
__declspec(naked) void M115() {      // __thiscall, one stack arg (RET 4)
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}

} // namespace

LAB_TEST(0x0044F290, 402, ZROOM_vf218) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0044F290;

    uint8_t* vtMem = (uint8_t*)VirtualAlloc(nullptr, 0x20000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!vtMem) { c.fail("VirtualAlloc failed"); return; }
    lab::MockVT* vtA = new (vtMem + 0x24) lab::MockVT();
    lab::MockVT* vtB = new (vtMem + 0x10024) lab::MockVT();
    for (lab::MockVT* v : {vtA, vtB}) { v->set(163, (void*)&M163); v->set(115, (void*)&M115); }

    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t node[kNodes][0x40];
    alignas(16) uint8_t objs[kObjs][0x20];
    alignas(16) uint8_t flags[kFlags][0x40];
    alignas(16) uint8_t outb[0x1000];
    constexpr int kRecMain = 10;
    constexpr int kRecCap = 260;
    uint8_t* recsMain = (uint8_t*)VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    uint8_t* recsCap = (uint8_t*)VirtualAlloc(nullptr, 0x10000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    const size_t recMainBytes = kRecMain * 0x70 + 0x80;
    const size_t recCapBytes = kRecCap * 0x70 + 0x80;
    E.self = self;
    E.node = node;
    E.objs = objs;
    E.flags = flags;

    auto setupObjects = [&](bool allZeroFlags) {
        for (int i = 0; i < kObjs; ++i) {
            lab::putp(objs[i], 0, (c.rng.u32() & 1) ? (void*)vtA->slot : (void*)vtB->slot);
            lab::putp(objs[i], 8, flags[c.rng.below(kFlags)]);
        }
        for (int i = 0; i < kFlags; ++i) lab::put32(flags[i], 0x3C, allZeroFlags ? 0u : flagVal(c.rng));
        for (int i = 0; i < E.nRec; ++i) lab::putp(E.recs + 0x70 * i, 0x54, objs[c.rng.below(kObjs)]);
    };

    // ---- phase 1: random worlds
    {
        E.recs = recsMain;
        E.nRec = kRecMain;
        E.mode = 0;
        lab::Scene sc;
        sc.add(self, sizeof self);
        sc.add(node, sizeof node);
        sc.add(objs, sizeof objs);
        sc.add(flags, sizeof flags);
        sc.add(recsMain, recMainBytes);
        sc.add(outb, sizeof outb);
        for (int i = 0; i < 9000; ++i) {
            lab::fill(c.rng, self, sizeof self);
            lab::fill(c.rng, node, sizeof node);
            lab::fill(c.rng, objs, sizeof objs);
            lab::fill(c.rng, flags, sizeof flags);
            lab::fill(c.rng, recsMain, recMainBytes);
            lab::fill(c.rng, outb, sizeof outb);
            E.budget = 20 + (int)c.rng.below(50);
            setupObjects(false);
            const bool overlap = c.rng.below(8) == 0;
            // chain
            const int used = 1 + (int)c.rng.below(kNodes);
            int pairsOf[kNodes] = {};
            for (int k = 0; k < kNodes; ++k) {
                const bool inChain = k < used;
                const int p = (c.rng.below(5) == 0) ? 0 : (int)c.rng.below(7);
                const bool last = (k == used - 1);
                const bool link = inChain && (last ? (c.rng.below(8) == 0) : (c.rng.below(10) != 0));
                pairsOf[k] = p;
                node[k][8] = (uint8_t)(2 * p + (link ? 1 : 0));
                if (link) lab::putp(node[k], 0xC, last ? nullptr : (void*)node[k + 1]);
                for (int q = 0; q < p; ++q) {
                    int kind = (int)c.rng.below(8);
                    kind = kind < 4 ? 0 : (kind < 7 ? 1 : 2);
                    if (c.rng.below(5) == 0) kind = 1;
                    const Pair pr = mkPair(c.rng, kind, overlap);
                    uint8_t* at = pairAt(k, q);
                    lab::put32(at, 0, pr.w0);
                    lab::put32(at, 4, pr.w1);
                }
            }
            lab::putp(self, 0x48, (c.rng.below(12) == 0) ? nullptr : (void*)node[0]);
            uint8_t* out = outb + 4 * c.rng.below(8);
            uint8_t* limit;
            const uint32_t lm = c.rng.below(10);
            if (lm == 0) limit = out;
            else if (lm == 1) limit = out - 4 * c.rng.below(3);
            else limit = out + 8 * c.rng.below(14) + 4 * c.rng.below(2);
            if (overlap && node[0][8] >= 2) {                        // the output writes over the head node's own pairs (never past them)
                out = pairAt(0, 0);
                limit = out + 8 * (node[0][8] / 2) + (c.rng.below(4) == 0 ? 4 : 0);
                if (c.rng.below(4) == 0) limit = out + 8 * c.rng.below((uint32_t)(node[0][8] / 2) + 1);
            }
            lab::Both(c, sc, c.rng.u32(),
                      [&] { E.n163 = E.n115 = 0; return original(self, out, limit); },
                      [&] { E.n163 = E.n115 = 0; return (uint32_t)(uintptr_t)h2::impl::ZROOM_vf218(self, nullptr, out, limit); });
        }
    }

    // ---- phase 2: 260 records, every object counted: the count saturates at 0x100 (the 0x100 compare), then the walk pair is emptied so the 257 walks are cheap (their copy pairs show the exact count)
    {
        E.recs = recsCap;
        E.nRec = kRecCap;
        E.mode = 1;
        E.capAfter = kRecCap;
        lab::Scene sc;
        sc.add(self, sizeof self);
        sc.add(node, sizeof node);
        sc.add(objs, sizeof objs);
        sc.add(flags, sizeof flags);
        sc.add(recsCap, recCapBytes);
        sc.add(outb, sizeof outb);
        for (int i = 0; i < 12; ++i) {
            lab::fill(c.rng, self, sizeof self);
            lab::fill(c.rng, node, sizeof node);
            lab::fill(c.rng, objs, sizeof objs);
            lab::fill(c.rng, flags, sizeof flags);
            lab::fill(c.rng, recsCap, 0x10000 < recCapBytes ? 0x10000 : recCapBytes);
            lab::fill(c.rng, outb, sizeof outb);
            setupObjects(true);
            for (int k = 0; k < kNodes; ++k) node[k][8] = 0;
            node[0][8] = 4;                                           // 2 pairs: a copy pair then the walk of all 260 records
            node[0][8] = (i & 1) ? 5 : 4;                             // alternately with a link word first
            if (i & 1) { lab::putp(node[0], 0xC, node[1]); node[1][8] = 0; }
            lab::put32(pairAt(0, 0), 0, 0xAAAA0000u + i);
            lab::put32(pairAt(0, 0), 4, 0xBBBB0000u | 2u);
            lab::put32(pairAt(0, 1), 0, recAddr(0));
            lab::put32(pairAt(0, 1), 4, recAddr(kRecCap - 1) + (i % 3 == 0 ? 0x68 : 0));
            lab::putp(self, 0x48, node[0]);
            uint8_t* out = outb;
            uint8_t* limit = out + ((i % 4 == 3) ? 0 : (i % 4 == 2) ? 8 * 100 : 8 * 400);   // 257 walks copy 257 pairs: 400 never limits, 100 does
            lab::Both(c, sc, c.rng.u32(),
                      [&] { E.n163 = E.n115 = 0; return original(self, out, limit); },
                      [&] { E.n163 = E.n115 = 0; return (uint32_t)(uintptr_t)h2::impl::ZROOM_vf218(self, nullptr, out, limit); });
        }
    }

    // ---- phase 3: re-reads of the head node's byte / link after the calls. Records 0, 2, 3 double as node-like blocks (byte +8 = 2 and one pair at +0x0C).
    {
        E.recs = recsMain;
        E.nRec = kRecMain;
        E.mode = 2;
        lab::Scene sc;
        sc.add(self, sizeof self);
        sc.add(node, sizeof node);
        sc.add(objs, sizeof objs);
        sc.add(flags, sizeof flags);
        sc.add(recsMain, recMainBytes);
        sc.add(outb, sizeof outb);
        for (int i = 0; i < 60; ++i) {
            lab::fill(c.rng, self, sizeof self);
            lab::fill(c.rng, node, sizeof node);
            lab::fill(c.rng, objs, sizeof objs);
            lab::fill(c.rng, flags, sizeof flags);
            lab::fill(c.rng, recsMain, recMainBytes);
            lab::fill(c.rng, outb, sizeof outb);
            setupObjects(false);
            E.variant = i % 3;
            for (int k = 0; k < kNodes; ++k) node[k][8] = 0;
            auto setNodeLike = [&](int r, uint32_t lo, uint32_t hi) {
                uint8_t* rp = recsMain + 0x70 * r;
                rp[8] = 2;
                lab::put32(rp, 0xC, lo);
                lab::put32(rp, 0x10, hi | 2u);
            };
            setNodeLike(0, 0x55550000u, 0x66660000u);
            setNodeLike(2, 0x11110000u, 0x22220000u);
            setNodeLike(3, 0x33330000u, 0x44440000u);
            if (E.variant == 0) {
                node[0][8] = 2;
                lab::put32(node[0], 0xC, recAddr(0));                     // pair (rec0, rec1): lo is read RAW as the link once the mock sets the odd bit
                lab::put32(node[0], 0x10, recAddr(1));
            } else {
                node[0][8] = 3;
                lab::putp(node[0], 0xC, recsMain + 0x70 * 2);              // link -> node-like record 2
                lab::put32(node[0], 0x10, recAddr(0));
                lab::put32(node[0], 0x14, recAddr(1));
            }
            lab::putp(self, 0x48, node[0]);
            uint8_t* out = outb + 8 * c.rng.below(4);
            uint8_t* limit = out + 8 * (3 + c.rng.below(8));
            lab::Both(c, sc, c.rng.u32(),
                      [&] { E.n163 = E.n115 = 0; return original(self, out, limit); },
                      [&] { E.n163 = E.n115 = 0; return (uint32_t)(uintptr_t)h2::impl::ZROOM_vf218(self, nullptr, out, limit); });
        }
    }
    VirtualFree(recsMain, 0, MEM_RELEASE);
    VirtualFree(recsCap, 0, MEM_RELEASE);
    VirtualFree(vtMem, 0, MEM_RELEASE);
}
