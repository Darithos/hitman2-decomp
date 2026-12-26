// Differential test: CCutSequenceEvent_GetRootObject_00494210 (0x00494210, __thiscall, three stack args t1, t2, name, RET 12). t1 / t2 / [[this+0x76]+0x18] are table blocks
// (null in some cases) with a mock vtable: slot 18 (RunInitNxtRef, 1 arg) fills the 12-byte iterator with random dwords and a remaining count 0..4 in dword 1; slot 20
// (RunNxtRef, 1 arg) logs the iterator's three dwords (the iterator is on the caller's stack, so it is compared by value), clears dword 0 when the count is used up (that ends
// the loop: rule (z)), else decrements it and sets dword 0 non-zero, and returns a random reference. 0x00424320 (__thiscall, RET 4) returns null or one of four geometry blocks
// whose [+0x54] extra block holds a name pointer (0 in some cases: "<NONAME>") and the next-root pointer, and whose [+0x3C] bit 10 varies. strcasecmp 0x00619070 (__cdecl) logs
// both pointers and returns 0 half of the time. 0x005BDB40 (RET 4) is MockBool (AL 0/1, junk above), 0x004347F0 MockZ, 0x005BB070 returns one of the geometry blocks.
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceEvent_GetRootObject_00494210.cpp"

namespace {
uint8_t* cgr2_geom[4] = {};
uint32_t __fastcall cgr2_V18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32() % 5;
    it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall cgr2_V20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);
    if (it[1] == 0) {
        it[0] = 0;
    } else {
        --it[1];
        it[0] = lab::ret32() | 1u;
    }
    return lab::ret32();
}
void* __fastcall cgr2_Ref(void* self, void*, uint32_t ref) {
    lab::rec(0x00424320, self, ref);
    const uint32_t r = lab::ret32() % 5;
    return r == 4 ? nullptr : cgr2_geom[r];
}
int __cdecl cgr2_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0 : (int)(r | 2);
}
void* __fastcall cgr2_Prev(void* self, void*) {
    lab::rec(0x005BB070, self);
    return cgr2_geom[lab::ret32() & 3];
}
} // namespace

LAB_TEST(0x00494210, 540, CCutSequenceEvent_GetRootObject_00494210) {
    typedef void*(__thiscall * Fn)(void*, void*, void*, const char*);
    const Fn original = (Fn)0x00494210;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&cgr2_Ref);
    cm.mock(0x00619070, (void*)&cgr2_Cmp);
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.mock(0x004347F0, (void*)&lab::MockZ<0x004347F0>::fn);
    cm.mock(0x005BB070, (void*)&cgr2_Prev);
    cm.sites({0x00494250, 0x00494270, 0x004942D3, 0x004942F3, 0x00494372, 0x00494392, 0x004943CF, 0x004943E0, 0x004943F7, 0x00494402, 0x0049440B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtT;
    vtT.set(18, (void*)&cgr2_V18);
    vtT.set(20, (void*)&cgr2_V20);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t t1[0x20], t2[0x20], t3[0x20], seq[0x40];
    alignas(16) uint8_t geom[4][0x60];
    alignas(16) uint8_t ext[4][0x60];
    for (int k = 0; k < 4; ++k) cgr2_geom[k] = geom[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t1, sizeof t1);
    sc.add(t2, sizeof t2);
    sc.add(t3, sizeof t3);
    sc.add(seq, sizeof seq);
    sc.add(geom, sizeof geom);
    sc.add(ext, sizeof ext);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t1, sizeof t1);
        lab::fill(c.rng, t2, sizeof t2);
        lab::fill(c.rng, t3, sizeof t3);
        lab::fill(c.rng, seq, sizeof seq);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, ext, sizeof ext);
        sys.fill(c.rng);
        lab::putp(t1, 0, vtT.slot);
        lab::putp(t2, 0, vtT.slot);
        lab::putp(t3, 0, vtT.slot);
        for (int k = 0; k < 4; ++k) {
            lab::putp(geom[k], 0x54, ext[k]);
            if (c.rng.below(3) == 0) lab::put32(ext[k], 0x4, 0);
        }
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x76, 0); break;
            case 1: lab::putp(self, 0x76, seq); lab::put32(seq, 0x18, 0); break;
            default: lab::putp(self, 0x76, seq); lab::putp(seq, 0x18, t3); break;
        }
        void* const a1 = c.rng.below(4) == 0 ? nullptr : (void*)t1;
        void* const a2 = c.rng.below(4) == 0 ? nullptr : (void*)t2;
        const char* const name = (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, a1, a2, name); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::CCutSequenceEvent_GetRootObject_00494210(self, nullptr, a1, a2, name); });
    }
}
