// Differential test: FUN_005f5420 (0x005F5420, __thiscall, 3 stack arguments, RET 0xC; 1810 bytes) against the original code.
//   Mocked: the sound system o = [[g]+0x189C] (vf48 returns r; r vf34 gets &L40), a / X vf203 (pops 0), list b (vf18 / vf20 / vf17, 1 pop each; vf20 sets the
//   iterator's first dword: non-zero for K steps, then 0, which ends the loop as the real iterator does), c vf1 (1 pop), the embedded object at this+0x19 (vf3 pops 0,
//   vf1 pops 1); the .rdata function pointers [0x00664450] (SRefToPtr 0x004242C0) and [0x006643E4] (GeomRefToPtr 0x00424330) are patched to logging mocks
//   (thiscall RET 4, like the targets) and restored; direct calls 0x005F5CE0 (thiscall RET 0x10: writes this+0x14 / this+0xC only when it returns AL = 1, as the real one),
//   0x005BF190 (thiscall RET 0: returns the listener a or another room; never null: on a null room the original itself faults at X[0x87] in the 0x005F5E70 path) and
//   0x005F5E70 (thiscall RET 0x18: writes the count 0 first, then on AL = 1 up to 2 entries (type 1, or type 7 with its float .c), their ids, and the count, as the real one).
//   0x005A1750 (_chkstk) runs for real.
//   Pointers into the frame (&L40, the iterator, &cnt, &tmp, &L4C) are logged RELATIVE to &L40 (the first one passed, to r->vf34), so the frame layout is compared.
// UNINITIALISED FRAME: the original copies frame bytes it never writes into `this` (R[0].flag / .id / .e[0].c always; tmp.id of a new record; the .c of entries without
//   one). Both sides read their own uninitialised frame; the test fills the stack below the caller with one random byte per case right before each run
//   (Run5420Both, a copy of lab::Both with that fill), so both read the same bytes. Values that depend on WHERE the garbage is read from are therefore not compared.
// cov_waiver +0x6FF..+0x711 (0x005F5B1F..0x005F5B31, 7 instructions): the `jle` at 0x005F5A85 tests the record count n (L20 = [esp+0x20]), set to 1 at 0x005F5524
//   and only ever incremented (0x005F5909): it is never <= 0, so the `pop edi .. ret 0xC` exit that returns n is unreachable.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f5420.cpp"

namespace {
struct DwordPatch5420 {
    uintptr_t slot; uint32_t old;
    DwordPatch5420(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch5420() { memcpy((void*)slot, &old, 4); }
};

uint8_t* g5420Base = nullptr;            // &L40 of the running side (set by r->vf34, the first call that gets a frame pointer)
void*    g5420R = nullptr;
void*    g5420A = nullptr;
void*    g5420X = nullptr;
void*    g5420Ent = nullptr;
void*    g5420Other = nullptr;
void*    g5420Obj[2] = {};
int      g5420Left = 0;                  // list steps still to deliver (set at the start of each run)

uint32_t Rel5420(const void* p) { return (uint32_t)((uintptr_t)p - (uintptr_t)g5420Base); }

void*    __fastcall O48_5420(void* self, void*) { lab::rec(48, self); return g5420R; }
uint32_t __fastcall R34_5420(void* self, void*, void* p) { g5420Base = (uint8_t*)p; lab::rec(34, self, Rel5420(p)); return lab::ret32(); }
uint32_t __fastcall V203_5420(void* self, void*) { lab::rec(203, self); const uint32_t r = lab::ret32(); return (r & 4) ? (r % 3u) : (r & 0x80000003u); }
uint32_t __fastcall B18_5420(void* self, void*, uint8_t* it) {
    lab::rec(18, self, Rel5420(it));
    for (int i = 0; i < 12; i += 4) lab::put32(it, i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall B20_5420(void* self, void*, uint8_t* it) {
    lab::rec(20, self, Rel5420(it));
    if (g5420Left > 0) { --g5420Left; lab::put32(it, 0, lab::ret32() | 1u); }
    else lab::put32(it, 0, 0);
    return lab::ret32();
}
uint32_t __fastcall B17_5420(void* self, void*, uint8_t* it) { lab::rec(17, self, Rel5420(it)); return lab::ret32(); }
uint32_t __fastcall C1_5420(void* self, void*, uint32_t v) { lab::rec(1, self, v); return lab::ret32(); }
uint32_t __fastcall S3_5420(void* self, void*) { lab::rec(0x5003, self); return lab::ret32(); }
uint32_t __fastcall S1_5420(void* self, void*, uint32_t j) { lab::rec(0x5001, self, j); return lab::ret32(); }
// [0x00664450] SRefToPtr(engine, ref): the sound object of the element
void* __fastcall F450_5420(void* ecx, void*, uint32_t ref) { lab::rec(0x00664450, ecx, ref); return g5420Obj[lab::ret32() & 1]; }
// [0x006643E4] GeomRefToPtr(engine, ref): a lookup by ref (the same ref gives the same object): refs with bit 30 -> the element's geometry; else ref & 3: 0 null, 1 the listener a, 2 / 3 another object
void* __fastcall F3E4_5420(void* ecx, void*, uint32_t ref) {
    lab::rec(0x006643E4, ecx, ref);
    if (ref & 0x40000000u) return g5420Ent;
    switch (ref & 3u) { case 0: return nullptr; case 1: return g5420A; default: return g5420Other; }
}
uint32_t __fastcall M5CE0_5420(void* self, void*, void* a, void* p40, uint8_t* p14, uint8_t* pc) {
    lab::rec(0x005F5CE0, self, a, Rel5420(p40), p14, pc);
    const uint32_t r = lab::ret32();
    if (r & 1) { lab::put32(p14, 0, lab::ret32()); lab::putF(pc, 0, lab::retF()); }
    return (r & 0xFFFFFF00u) | (r & 1u);
}
void* __fastcall M5BF190_5420(void* ecx, void*) { lab::rec(0x005BF190, ecx); return (lab::ret32() % 3u) == 0 ? g5420A : g5420X; }
uint32_t __fastcall M5E70_5420(void* self, void*, uint32_t x87, uint32_t a87, int32_t* pcnt, uint8_t* tmp, void* p4c, void* p40) {
    lab::rec(0x005F5E70, self, x87, a87, Rel5420(pcnt), Rel5420(tmp), Rel5420(p4c), Rel5420(p40));
    *pcnt = 0;
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 3u) != 0 ? 1u : 0u;
    if (al) {
        const int n = (int)(lab::ret32() % 3u);
        if (n) lab::put32(tmp, 0x25, 0);
        for (int k = 0; k < n; ++k) {
            const uint32_t q = lab::ret32();
            const bool seven = (k == n - 1) && (q & 1u);
            lab::put32(tmp, 0x29 + 12 * k, lab::ret32());              // .a
            lab::put32(tmp, 0x2D + 12 * k, seven ? 7u : 1u);           // .b
            if (seven) lab::putF(tmp, 0x31 + 12 * k, lab::retF());     // .c (type 7 only)
            lab::put32(tmp, 5 + 4 * k, (q >> 1) % 3u);                 // path id
        }
        *pcnt = n;
    }
    return (r & 0xFFFFFF00u) | al;
}

// Fill the stack below the caller with one byte: both sides then find the same bytes in the frame slots they read without writing.
__declspec(noinline) void Fill5420(uint8_t v) {
    volatile uint8_t buf[0x2C00];
    for (size_t i = 0; i < sizeof buf; ++i) buf[i] = v;
}

// lab::Both with the stack fill right before each run.
template <class FO, class FM> bool Run5420Both(lab::Ctx& c, lab::Scene& sc, uint32_t seed, uint8_t fillByte, FO&& orig, FM&& mine) {
    sc.save();
    lab::g_env.reset(seed);
    const bool traced = c.traced < 3000;
    const uint32_t tag0 = lab::X87Tags();
    Fill5420(fillByte);
    const uint32_t o = lab::Orig(c, orig);
    const uint32_t tagO = lab::X87Tags();
    const std::vector<uint32_t> logO = lab::g_env.log;
    sc.keepOrig();
    lab::g_env.reset(seed);
    Fill5420(fillByte);
    const uint32_t m = lab::Mine(c, traced, mine);
    const uint32_t tagM = lab::X87Tags();
    c.eq32(o, m, "return");
    c.eqLog(logO, lab::g_env.log);
    if (tagO == tag0 && tagM != tagO) c.fail("x87 stack: tag word %04X before, %04X after the original, %04X after ours", tag0, tagO, tagM);
    return sc.compare(c, "post-state");
}
} // namespace

LAB_TEST(0x005F5420, 1810, FUN_005f5420) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005F5420;

    lab::CallMocks cm;
    cm.mock(0x005F5CE0, (void*)&M5CE0_5420);
    cm.mock(0x005BF190, (void*)&M5BF190_5420);
    cm.mock(0x005F5E70, (void*)&M5E70_5420);
    cm.sites({0x005F54A8, 0x005F55E2, 0x005F57A1});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    DwordPatch5420 p450(0x00664450, (void*)&F450_5420);
    DwordPatch5420 p3e4(0x006643E4, (void*)&F3E4_5420);

    static lab::MockVT vtO, vtR, vtA, vtB, vtC, vtS;
    vtO.set(48, (void*)&O48_5420);
    vtR.set(34, (void*)&R34_5420);
    vtA.set(203, (void*)&V203_5420);
    vtB.set(18, (void*)&B18_5420);
    vtB.set(20, (void*)&B20_5420);
    vtB.set(17, (void*)&B17_5420);
    vtC.set(1, (void*)&C1_5420);
    vtS.set(3, (void*)&S3_5420);
    vtS.set(1, (void*)&S1_5420);

    alignas(16) static uint8_t self[0x1210], aobj[0x100], xroom[0x100], other[0x40], ent[0x40], obj0[0x100], obj1[0x100];
    alignas(16) static uint8_t obuf[0x920], sysb[0x18A0], e98[0xAE0], rblk[0x20], bblk[0x20], cblk[0x20];
    uint8_t* const o = obuf + 6;                                   // (o + 0x85A) % 8 == 0: an index pz exists with o + 8*pz + 0x85A == 0 (the `test esi,esi ; jz` exits)
    const uint32_t pz = (0u - (uint32_t)(uintptr_t)(o + 0x85A)) / 8u;
    g5420R = rblk; g5420A = aobj; g5420X = xroom; g5420Ent = ent; g5420Other = other; g5420Obj[0] = obj0; g5420Obj[1] = obj1;

    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(aobj, sizeof aobj); sc.add(xroom, sizeof xroom); sc.add(other, sizeof other); sc.add(ent, sizeof ent);
    sc.add(obj0, sizeof obj0); sc.add(obj1, sizeof obj1); sc.add(obuf, sizeof obuf); sc.add(e98, sizeof e98);
    sc.add(rblk, sizeof rblk); sc.add(bblk, sizeof bblk); sc.add(cblk, sizeof cblk);
    sc.globalPtr(0x006A8C64, sysb, sizeof sysb);                   // read through the .rdata cell 0x006643D8 (holds 0x006A8C64)

    static const int32_t kIds[4] = {0, 1, 2, 0x12345678};
    for (int iter = 0; iter < 3000; ++iter) {
        lab::Rng& g = c.rng;
        lab::fill(g, self, sizeof self); lab::fill(g, aobj, sizeof aobj); lab::fill(g, xroom, sizeof xroom); lab::fill(g, other, sizeof other);
        lab::fill(g, ent, sizeof ent); lab::fill(g, obj0, sizeof obj0); lab::fill(g, obj1, sizeof obj1); lab::fill(g, obuf, sizeof obuf);
        lab::fill(g, sysb, sizeof sysb); lab::fill(g, e98, sizeof e98); lab::fill(g, rblk, sizeof rblk); lab::fill(g, bblk, sizeof bblk); lab::fill(g, cblk, sizeof cblk);
        lab::putp(o, 0, vtO.slot); lab::putp(rblk, 0, vtR.slot); lab::putp(aobj, 0, vtA.slot); lab::putp(xroom, 0, vtA.slot);
        lab::putp(bblk, 0, vtB.slot); lab::putp(cblk, 0, vtC.slot); lab::putp(self, 0x19, vtS.slot);
        lab::putp(sysb, 0x189C, o); lab::putp(sysb, 0x98, e98);
        lab::putp(e98, 0xAD8, g.coin() ? (void*)aobj : (void*)other);
        o[0x3D] = (g.below(3) == 0) ? 0 : (uint8_t)(g.u32() | 1);
        // this: the guard words, the record count and records with small path ids (so the dedup searches match)
        lab::put32(self, 0x11F5, (g.below(5) == 0) ? 0u : g.u32() | 1u);
        self[0x1209] = (g.below(5) == 0) ? (uint8_t)(g.u32() | 1) : 0;
        lab::put32(self, 0xC5, (uint32_t)((int32_t)g.below(5) - 1));
        for (int j = 0; j < 4; ++j) {
            uint8_t* rec = self + 0xC9 + 0x89 * j;
            lab::put32(rec, 0x25, (uint32_t)((int32_t)g.below(5) - 1));
            for (int k = 0; k < 4; ++k) lab::put32(rec, 5 + 4 * k, (uint32_t)kIds[g.below(4)]);
        }
        // sound objects
        for (uint8_t* ob : {obj0, obj1}) {
            lab::put32(ob, 0x38, g.below(5) == 0 ? 0u : (0x40000000u | (g.u32() & 0x3FFFFFFFu)));
            const uint32_t sel = g.below(5);
            lab::put32(ob, 0x2C, sel == 0 ? 0u : sel == 1 ? 0x80000000u : sel == 2 ? pz : 1u + g.below(15));
        }
        // room chain table at o + 0x85A (8 bytes per index 1..15): ref, next (acyclic: next > index, or an end marker)
        for (uint32_t v = 1; v <= 15; ++v) {
            uint8_t* p = o + 0x85A + 8 * v;
            lab::put32(p, 0, 0x10u + g.below(4));
            const uint32_t sel = g.below(6);
            uint32_t nx = sel == 0 ? 0u : sel == 1 ? 0x80000000u : sel == 2 ? pz : (v < 15 ? v + 1 + g.below(15 - v) : 0u);
            lab::put32(p, 4, nx);
        }
        void* const bArg = (g.below(10) == 0) ? nullptr : (void*)bblk;
        const int K = (int)g.below(6);
        const uint8_t fillByte = (uint8_t)g.u32();
        Run5420Both(c, sc, g.u32(), fillByte,
            [&] { g5420Left = K; return original(self, aobj, bArg, cblk); },
            [&] { g5420Left = K; return h2::impl::FUN_005f5420(self, nullptr, aobj, bArg, cblk); });
    }
}
