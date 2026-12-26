// Differential test: ZItemWeapon_vf220 (0x00476B90) against the original code. Lab v2: the six direct calls are mocked (0x005BBFA0 x2, 0x005BCCA0, 0x005BDB80 x2, 0x005BAA20)
// and every virtual slot the function uses has a scripted mock (107, 12, 58, 16, 30, 82, 83 and slot 21 on two different objects).
//
// What the test is built to catch:
//  * the ECX of the call is ignored by the original (random ECX is passed to both);
//  * both stack buffers: the 0x005BCCA0 mock writes the whole 36-byte matrix P and the 12-byte vector Q, the slot-30 mock reads and logs both BY VALUE;
//  * iterator slots: the slot-21 mocks log the value they find in the slot (so a wrong slot is seen) and write the next item / 0 into it;
//  * re-reads from memory: the mocks randomly rewrite src->8, itm->8, a2->8 and, per item, +0x54 / +0x68 between the reads, so a reimplementation that hoists or caches
//    one of those reads gets different mock arguments;
//  * the low byte of a4 only (`mov al,[a4]; test al,al`), the 0-return path (EAX = 0) and the loop-skip path (itm->8 == 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf220.cpp"

namespace {
constexpr int NITEM = 5;
constexpr int NOTH = 3;

struct World {
    alignas(16) uint8_t a1[0x40];           // source weapon (EBX): vtable vtA, +8 = initial "other" pointer
    alignas(16) uint8_t e[0x40];            // the created item (ESI): vtable vtE, +8 = first list element
    alignas(16) uint8_t a2[0x40];           // a2: +8 = ECX of 0x005BCCA0
    alignas(16) uint8_t m[2][0x40];         // targets of a2+8
    alignas(16) uint8_t child[0x40];        // result of itm.vf58
    alignas(16) uint8_t oth[NOTH][0x80];    // "other" list elements
    alignas(16) uint8_t item[NITEM][0x80];  // list elements: +0x3C flags, +0x54 x-object, +0x68 value
    alignas(16) uint8_t xo[NITEM][0x40];    // x-objects: vtable vtX, +4 = back pointer to the item
    int steps;
};
World w;

bool isItem(const void* p) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    return b >= &w.item[0][0] && b < &w.item[0][0] + sizeof w.item;
}
void* ptrAt(const void* base, size_t off) { return reinterpret_cast<void*>(static_cast<uintptr_t>(lab::get32(base, off))); }

// Called from the mocks: rewrite +0x68 and +0x54 of an item (only if `p` is one of ours).
void Scribble(void* p) {
    if (!isItem(p)) return;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(p, 0x68, lab::ret32());
    if (r & 4) {
        const size_t idx = static_cast<size_t>(static_cast<uint8_t*>(p) - &w.item[0][0]) / 0x80;
        lab::putp(p, 0x54, (r & 8) ? nullptr : static_cast<const void*>(w.xo[idx]));
    }
}
// Called from the mocks: now and then rewrite the three "+8" fields the function re-reads after calls.
void Churn() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(w.a1, 8, ((r >> 4) & 3) == 0 ? nullptr : static_cast<const void*>(w.oth[(r >> 8) % NOTH]));
    if (((r >> 3) & 7) == 0) lab::putp(w.e, 8, ((r >> 6) & 3) == 0 ? nullptr : static_cast<const void*>(w.item[(r >> 8) % NITEM]));
    if (((r >> 12) & 7) == 0) lab::putp(w.a2, 8, w.m[(r >> 16) & 1]);
}

uint32_t __fastcall S107(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t f) {
    lab::rec(107, self, a, b, c, d, f);
    const uint32_t r = lab::ret32();
    Churn();
    return (r & 7) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w.e));
}
uint32_t __fastcall S12(void* self, void*) { lab::rec(12, self); Churn(); return lab::ret32(); }
uint32_t __fastcall S58(void* self, void*, uint32_t s) {
    lab::rec(58, self, s);
    const uint32_t r = lab::ret32();
    Churn();
    return (r & 1) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w.child)) : 0u;
}
uint32_t __fastcall S16(void* self, void*, uint32_t a) { lab::rec(16, self, a); Churn(); return lab::ret32(); }
uint32_t __fastcall M5BCCA0(void* self, void*, uint32_t* p, uint32_t* q) {
    lab::rec(0x005BCCA0, self);
    for (int k = 0; k < 9; ++k) p[k] = lab::ret32();          // P: 36 bytes (the original's frame has room for exactly that at +0xC)
    for (int k = 0; k < 3; ++k) q[k] = lab::ret32();          // Q: 12 bytes at the frame's start
    Churn();
    return lab::ret32();
}
uint32_t __fastcall S30(void* self, void*, const uint32_t* p, const uint32_t* q) {
    lab::rec(30, self, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], q[0], q[1], q[2]);
    Churn();
    return lab::ret32();
}
uint32_t __fastcall AdvOther(void* self, void*, uint32_t* slot) {                   // src.vf21(&other)
    lab::rec(21, self, *slot);
    const uint32_t r = lab::ret32();
    *slot = (r & 7) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w.oth[(r >> 4) % NOTH]));
    return lab::ret32();
}
uint32_t __fastcall AdvCur(void* self, void*, uint32_t* slot) {                     // itm.vf21(&cur)
    lab::rec(21, self, *slot);
    const uint32_t r = lab::ret32();
    ++w.steps;
    *slot = (w.steps >= 8 || (r & 3) == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w.item[(r >> 4) % NITEM]));
    return lab::ret32();
}
uint32_t __fastcall X82(void* self, void*) { lab::rec(82, self); Scribble(ptrAt(self, 4)); return lab::ret32(); }
uint32_t __fastcall X83(void* self, void*) { lab::rec(83, self); Scribble(ptrAt(self, 4)); return lab::ret32(); }
uint32_t __fastcall M5BBFA0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x005BBFA0, self, a, b); Scribble(self); return lab::ret32(); }
uint32_t __fastcall M5BDB80(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x005BDB80, self, a, b, c, d); Scribble(self); return lab::ret32(); }
} // namespace

LAB_TEST(0x00476B90, 340, ZItemWeapon_vf220) {
    typedef uint32_t(__thiscall * Fn)(void* ecx, void* src, void* a2, uint32_t a3, uint32_t a4);
    const Fn original = (Fn)0x00476B90;
    lab::MockVT vtA, vtE, vtC, vtX;
    vtA.set(107, (void*)&S107);
    vtA.set(21, (void*)&AdvOther);
    vtE.set(12, (void*)&S12);
    vtE.set(58, (void*)&S58);
    vtE.set(30, (void*)&S30);
    vtE.set(21, (void*)&AdvCur);
    vtC.set(16, (void*)&S16);
    vtX.set(82, (void*)&X82);
    vtX.set(83, (void*)&X83);
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&M5BBFA0);
    cm.mock(0x005BCCA0, (void*)&M5BCCA0);
    cm.mock(0x005BDB80, (void*)&M5BDB80);
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);
    cm.sites({0x00476BC7, 0x00476C07, 0x00476C5C, 0x00476C6D, 0x00476C7E, 0x00476CA6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(w.a1, sizeof w.a1);
    sc.add(w.e, sizeof w.e);
    sc.add(w.a2, sizeof w.a2);
    sc.add(w.m, sizeof w.m);
    sc.add(w.child, sizeof w.child);
    sc.add(w.oth, sizeof w.oth);
    sc.add(w.item, sizeof w.item);
    sc.add(w.xo, sizeof w.xo);
    static const uint32_t a4s[] = {0u, 1u, 0x100u, 0xFFFFFF00u, 0x80u, 0xFFu, 0x01010100u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, w.a1, sizeof w.a1);
        lab::fill(c.rng, w.e, sizeof w.e);
        lab::fill(c.rng, w.a2, sizeof w.a2);
        lab::fill(c.rng, w.m, sizeof w.m);
        lab::fill(c.rng, w.child, sizeof w.child);
        lab::fill(c.rng, w.oth, sizeof w.oth);
        lab::fill(c.rng, w.item, sizeof w.item);
        lab::fill(c.rng, w.xo, sizeof w.xo);
        lab::putp(w.a1, 0, vtA.slot);
        lab::putp(w.e, 0, vtE.slot);
        lab::putp(w.child, 0, vtC.slot);
        lab::putp(w.a1, 8, c.rng.below(8) == 0 ? nullptr : static_cast<const void*>(w.oth[c.rng.below(NOTH)]));
        lab::putp(w.e, 8, c.rng.below(6) == 0 ? nullptr : static_cast<const void*>(w.item[c.rng.below(NITEM)]));
        lab::putp(w.a2, 8, w.m[c.rng.below(2)]);
        for (int k = 0; k < NITEM; ++k) {
            uint32_t flags = lab::get32(w.item[k], 0x3C);
            flags = c.rng.below(100) < 35 ? (flags | 0x800000u) : (flags & ~0x800000u);
            lab::put32(w.item[k], 0x3C, flags);
            lab::putp(w.item[k], 0x54, c.rng.below(4) == 0 ? nullptr : static_cast<const void*>(w.xo[k]));
            lab::putp(w.xo[k], 0, vtX.slot);
            lab::putp(w.xo[k], 4, w.item[k]);
        }
        const uint32_t a3 = c.rng.u32();
        const uint32_t a4 = c.rng.below(3) == 0 ? c.rng.u32() : a4s[c.rng.below(sizeof a4s / sizeof a4s[0])];
        void* const ecx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // ignored by the original
        lab::Both(c, sc, c.rng.u32(),
                  [&] { w.steps = 0; return original(ecx, w.a1, w.a2, a3, a4); },
                  [&] { w.steps = 0; return h2::impl::ZItemWeapon_vf220(ecx, nullptr, w.a1, w.a2, a3, a4); });
    }
}
