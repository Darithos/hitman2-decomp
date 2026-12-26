// Differential test: CCutSequenceEvent_GetRootObject (0x00493FA0, __thiscall, two stack args t and ref, RET 8). t (null in some cases) and [[this+0x76]+0x18] are table blocks
// with a mock vtable: slot 18 (RunInitNxtRef) fills the 12-byte iterator (random dwords, a remaining count 0..4 in dword 1); slot 21 (RunNxtRefPtr) logs the iterator by value
// and returns one of four entry blocks until the count is used up, then 0; slot 20 (RunNxtRef) likewise clears / sets dword 0 and returns a random reference (rule (z): the mocks
// end the loops). Entries hold a random reference at +0 and at +0xC either `ref`, one of the two values the 0x00424300 mock returns, or junk. 0x00424320 (RET 4) returns null or
// one of four geometry blocks ([+0x50] random, [+0x54] an extra block with a name pointer that is 0 in some cases, [+0x3C] bit 10 random); 0x00424330 returns one of two blocks
// whose [+0x50] is null or a geometry block. 0x005BDB40 (RET 4) is a MockBool, except that it answers AL = 0 to 0x200006 right after a null 0x00424320 lookup: the original
// dereferences that null result when the answer is 1 (page 0, not drivable). 0x005BDA20 returns a block with a name pointer (0 in some cases), strcasecmp 0x00619070 (__cdecl)
// returns 0 half of the time, 0x004347F0 is MockZ, 0x005BB070 returns a geometry block. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceEvent_GetRootObject.cpp"

namespace {
uint8_t* cgr1_geom[4] = {};
uint8_t* cgr1_ent[4] = {};
uint8_t* cgr1_x[2] = {};
uint8_t* cgr1_pg = nullptr;
bool cgr1_lastNull = false;
uint32_t __fastcall cgr1_V18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32() % 5;
    it[2] = lab::ret32();
    return lab::ret32();
}
void* __fastcall cgr1_V21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    if (it[1] == 0) return nullptr;
    --it[1];
    return cgr1_ent[lab::ret32() & 3];
}
uint32_t __fastcall cgr1_V20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);
    if (it[1] == 0) {
        it[0] = 0;
    } else {
        --it[1];
        it[0] = lab::ret32() | 1u;
    }
    return lab::ret32();
}
void* __fastcall cgr1_Ref(void* self, void*, uint32_t ref) {
    lab::rec(0x00424320, self, ref);
    const uint32_t r = lab::ret32() % 5;
    cgr1_lastNull = (r == 4);
    return r == 4 ? nullptr : cgr1_geom[r];
}
uint32_t __fastcall cgr1_PtrToRef(void* self, void*, uint32_t p) {
    lab::rec(0x00424300, self, p);
    return (lab::ret32() & 1) ? 0x1111u : 0x2222u;
}
void* __fastcall cgr1_RefToPtr(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return cgr1_x[lab::ret32() & 1];
}
uint32_t __fastcall cgr1_IsDer(void* self, void*, uint32_t id) {
    lab::rec(0x005BDB40, self, id);
    const uint32_t r = lab::ret32();
    if (id == 0x200006u && cgr1_lastNull) return r & 0xFFFFFF00u;
    return (r & 0xFFFFFF00u) | (lab::ret32() & 1u);
}
void* __fastcall cgr1_ParentGroup(void* self, void*) {
    lab::rec(0x005BDA20, self);
    return cgr1_pg;
}
int __cdecl cgr1_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0 : (int)(r | 2);
}
void* __fastcall cgr1_Prev(void* self, void*) {
    lab::rec(0x005BB070, self);
    return cgr1_geom[lab::ret32() & 3];
}
} // namespace

LAB_TEST(0x00493FA0, 620, CCutSequenceEvent_GetRootObject) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00493FA0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&cgr1_Ref);
    cm.mock(0x00424300, (void*)&cgr1_PtrToRef);
    cm.mock(0x00424330, (void*)&cgr1_RefToPtr);
    cm.mock(0x00619070, (void*)&cgr1_Cmp);
    cm.mock(0x005BDB40, (void*)&cgr1_IsDer);
    cm.mock(0x005BDA20, (void*)&cgr1_ParentGroup);
    cm.mock(0x004347F0, (void*)&lab::MockZ<0x004347F0>::fn);
    cm.mock(0x005BB070, (void*)&cgr1_Prev);
    cm.sites({0x00493FEB, 0x00494013, 0x00494061, 0x0049407A, 0x0049410D, 0x0049413A, 0x0049414D, 0x00494169, 0x0049417C, 0x004941B3,
              0x004941C4, 0x004941D7, 0x004941E2, 0x004941EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT;
    vtT.set(18, (void*)&cgr1_V18);
    vtT.set(20, (void*)&cgr1_V20);
    vtT.set(21, (void*)&cgr1_V21);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t t1[0x20], t3[0x20], seq[0x40], pg[0x20];
    alignas(16) uint8_t geom[4][0x60];
    alignas(16) uint8_t ext[4][0x60];
    alignas(16) uint8_t ent[4][0x20];
    alignas(16) uint8_t xb[2][0x60];
    for (int k = 0; k < 4; ++k) { cgr1_geom[k] = geom[k]; cgr1_ent[k] = ent[k]; }
    cgr1_x[0] = xb[0]; cgr1_x[1] = xb[1];
    cgr1_pg = pg;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t1, sizeof t1);
    sc.add(t3, sizeof t3);
    sc.add(seq, sizeof seq);
    sc.add(pg, sizeof pg);
    sc.add(geom, sizeof geom);
    sc.add(ext, sizeof ext);
    sc.add(ent, sizeof ent);
    sc.add(xb, sizeof xb);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t1, sizeof t1);
        lab::fill(c.rng, t3, sizeof t3);
        lab::fill(c.rng, seq, sizeof seq);
        lab::fill(c.rng, pg, sizeof pg);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, ext, sizeof ext);
        lab::fill(c.rng, ent, sizeof ent);
        lab::fill(c.rng, xb, sizeof xb);
        sys.fill(c.rng);
        lab::putp(t1, 0, vtT.slot);
        lab::putp(t3, 0, vtT.slot);
        const uint32_t ref = c.rng.u32();
        for (int k = 0; k < 4; ++k) {
            lab::putp(geom[k], 0x54, ext[k]);
            if (c.rng.below(3) == 0) lab::put32(ext[k], 0x4, 0);
            switch (c.rng.below(4)) {
                case 0: lab::put32(ent[k], 0xC, ref); break;
                case 1: lab::put32(ent[k], 0xC, 0x1111u); break;
                case 2: lab::put32(ent[k], 0xC, 0x2222u); break;
                default: break;
            }
        }
        for (int k = 0; k < 2; ++k) {
            if (c.rng.coin()) lab::put32(xb[k], 0x50, 0);
            else lab::putp(xb[k], 0x50, geom[c.rng.below(4)]);
        }
        if (c.rng.below(3) == 0) lab::put32(pg, 0x4, 0);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x76, 0); break;
            case 1: lab::putp(self, 0x76, seq); lab::put32(seq, 0x18, 0); break;
            default: lab::putp(self, 0x76, seq); lab::putp(seq, 0x18, t3); break;
        }
        void* const a1 = c.rng.below(4) == 0 ? nullptr : (void*)t1;
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, a1, ref); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::CCutSequenceEvent_GetRootObject(self, nullptr, a1, ref); });
    }
}
