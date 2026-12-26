// Differential test: ZGEOM_vf079 (0x0043DCE0) against the original code.
// Mocked: the two direct callees (0x005BDBA0 "ready" check with junk in the upper EAX bits, 0x0040D7D0 handle -> object), the vtable slots 5 / 18 / 20 of the Z object
// this->0x10->0x8, slot 77 of this, and slots 16 (1 argument) / 20 (3 arguments) of the found object (which is also the `target` argument). The iterator mocks fill the
// WHOLE 12-byte frame the original reserves and log a checksum of it at entry (a wrong pointer is a MISMATCH). The mocks sometimes repoint this->0x10 at a second record
// (second Z object, second pointer cell): fields the original re-reads after a call but ours caches would differ in the log or the post-state.
// The full EAX is compared (the first callee's junk, the slot-5 result, or the slot-77 result).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf079.cpp"

namespace {

uint8_t* g_self = nullptr;
uint8_t* g_recA = nullptr;
uint8_t* g_recB = nullptr;
uint8_t* g_objs[3] = {};

void mutate() {                                          // maybe repoint this->0x10 at the other record
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self, 0x10, (r & 4) ? g_recA : g_recB);
}
uint32_t checksum(const uint32_t* p, size_t n) {
    uint32_t s = 0x9E3779B9u;
    for (size_t i = 0; i < n; ++i) s = (s ^ p[i]) * 0x01000193u + (uint32_t)i;
    return s;
}
void fillDw(uint32_t* p, size_t n) { for (size_t i = 0; i < n; ++i) p[i] = lab::ret32(); }

uint32_t __fastcall Slot18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    fillDw(p, 3);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall Slot20(void* self, void*, uint32_t* p) {
    lab::rec(20, self, checksum(p, 3));
    const uint32_t h = lab::ret32();
    fillDw(p, 3);
    if ((lab::ret32() % 3) == 0) p[0] = 0;               // the iterator is exhausted
    mutate();
    return h;
}
uint32_t __fastcall Slot5(void* self, void*) {           // no arguments; zero about half of the time, else non-zero with junk in the upper bits
    lab::rec(5, self);
    mutate();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall ObjSlot16(void* self, void*, void* thisArg) {   // obj->vf16(this)
    lab::rec(16, self, thisArg);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall ObjSlot20(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {   // target->vf20(4, 0, 0)
    lab::rec(20 + 1000, self, a, b, d);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall M5BDBA0(void* self, void*) {         // AL = 0 / non-zero, the other EAX bits are junk
    lab::rec(0x005BDBA0, self);
    const uint32_t r = lab::ret32(), j = lab::ret32();
    if ((r & 7) == 0) return 0u;
    if ((r & 7) == 1) return j & 0xFFFFFF00u;
    return (j & 0xFFFFFF00u) | (1u + (j & 0x7Fu));
}
uint32_t __fastcall M40D7D0(void* handle, void*) {
    lab::rec(0x0040D7D0, handle);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)g_objs[(r >> 2) % 3];
}

} // namespace

LAB_TEST(0x0043DCE0, 222, ZGEOM_vf079) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043DCE0;
    lab::MockVT vtSelf, vtZ, vtObj;
    vtSelf.set(77, (void*)&lab::MockU32<77>::fn);
    vtZ.set(5, (void*)&Slot5);
    vtZ.set(18, (void*)&Slot18);
    vtZ.set(20, (void*)&Slot20);
    vtObj.set(16, (void*)&ObjSlot16);
    vtObj.set(20, (void*)&ObjSlot20);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.sites({0x0043DCE9, 0x0043DD32});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recA[0x20], recB[0x20];
    alignas(16) uint8_t zA[0x20], zB[0x20];
    alignas(16) uint8_t cellA[0x10], cellB[0x10];
    alignas(16) uint8_t o0[0x40], o1[0x40], o2[0x40];
    g_self = self;
    g_recA = recA;
    g_recB = recB;
    g_objs[0] = o0;
    g_objs[1] = o1;
    g_objs[2] = o2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recA, sizeof recA);
    sc.add(recB, sizeof recB);
    sc.add(zA, sizeof zA);
    sc.add(zB, sizeof zB);
    sc.add(cellA, sizeof cellA);
    sc.add(cellB, sizeof cellB);
    sc.add(o0, sizeof o0);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::fill(c.rng, zA, sizeof zA);
        lab::fill(c.rng, zB, sizeof zB);
        lab::fill(c.rng, cellA, sizeof cellA);
        lab::fill(c.rng, cellB, sizeof cellB);
        for (uint8_t* o : g_objs) {
            lab::fill(c.rng, o, 0x40);
            lab::putp(o, 0, vtObj.slot);
            if (c.rng.below(4) == 0) lab::put32(o, 0x28, 0);        // "[+0x28] == 0"
            if (c.rng.below(3) == 0) o[0x20] &= (uint8_t)~8u;       // bit 3 clear
            if (c.rng.below(3) == 0) o[0x20] |= 8u;                 // bit 3 set
            if (c.rng.below(3) == 0) o[0x8] &= (uint8_t)~4u;        // bit 2 of obj->0x8 clear
            if (c.rng.below(3) == 0) o[0x8] |= 4u;                  // bit 2 of obj->0x8 set
        }
        lab::putp(zA, 0, vtZ.slot);
        lab::putp(zB, 0, vtZ.slot);
        lab::putp(self, 0, vtSelf.slot);
        // this->0x10->0x8 == 0 is not testable (the original dereferences it again at Ld9c and crashes): the Z objects are never null
        lab::putp(recA, 8, zA);
        lab::putp(recB, 8, zB);
        lab::putp(recA, 0x10, c.rng.below(4) == 0 ? nullptr : cellA);   // the pointer cell: null sometimes
        lab::putp(recB, 0x10, c.rng.below(4) == 0 ? nullptr : cellB);
        if (c.rng.below(3) == 0) { recA[4] &= (uint8_t)~5u; recB[4] &= (uint8_t)~5u; }    // (this->0x10->0x4 & 5) == 0 sometimes (random fill: mostly non-zero)
        lab::putp(self, 0x10, c.rng.coin() ? recA : recB);
        // target: one of the objects the 0x0040D7D0 mock returns, or a pointer that never matches (it is only dereferenced when it equals a returned object)
        void* const target = (c.rng.below(5) == 0) ? (void*)(uintptr_t)0x12345678u : (void*)g_objs[c.rng.below(3)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target); }, [&] { return h2::impl::ZGEOM_vf079(self, nullptr, target); });
    }
}
