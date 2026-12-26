// Differential test: ZGEOM_vf069 (0x0043DE90) against the original code.
// Mocked: the three direct callees (0x005BDBA0 "ready" check with junk in the upper EAX bits, 0x0040D7D0 handle -> object, 0x005B2020 a __fastcall string compare
// taking ECX = obj->0x4 / EDX = name) and the vtable slots 17 / 18 / 21 of the Z object this->0x10->0x8. Slot 21 returns a pointer to a handle cell (or null). The
// slot mocks fill the WHOLE 12-byte frame the original reserves and log a checksum of it at entry (a wrong pointer is a MISMATCH). The mocks sometimes repoint
// this->0x10 at a second record (second Z object): fields the original re-reads after a call but ours caches would differ in the log.
// The full EAX is compared (the first callee's junk, the pointer this->0x10 when Z is null, or 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf069.cpp"

namespace {

uint8_t* g_self = nullptr;
uint8_t* g_recA = nullptr;
uint8_t* g_recB = nullptr;
uint8_t* g_objs[3] = {};
uint8_t* g_cells[2] = {};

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

uint32_t __fastcall Slot17(void* self, void*, uint32_t* p) {
    lab::rec(17, self, checksum(p, 3));
    fillDw(p, 3);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    fillDw(p, 3);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* p) {   // next: a pointer to a handle cell, or null (ends the loop)
    lab::rec(21, self, checksum(p, 3));
    fillDw(p, 3);
    mutate();
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)g_cells[(r >> 4) & 1];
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
uint32_t __fastcall M5B2020(void* ecx, void* edx) {      // __fastcall(ECX, EDX), no stack arguments; zero about 40% of the time
    lab::rec(0x005B2020, ecx, (uint32_t)(uintptr_t)edx);
    const uint32_t r = lab::ret32();
    return ((r % 5) < 2) ? 0u : (r | 1u);
}

} // namespace

LAB_TEST(0x0043DE90, 141, ZGEOM_vf069) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x0043DE90;
    lab::MockVT vtZ;
    vtZ.set(17, (void*)&Slot17);
    vtZ.set(18, (void*)&Slot18);
    vtZ.set(21, (void*)&Slot21);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x0043DE99, 0x0043DED2, 0x0043DEF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recA[0x20], recB[0x20];
    alignas(16) uint8_t zA[0x20], zB[0x20];
    alignas(16) uint8_t cell0[0x10], cell1[0x10];
    alignas(16) uint8_t o0[0x40], o1[0x40], o2[0x40];
    g_self = self;
    g_recA = recA;
    g_recB = recB;
    g_objs[0] = o0;
    g_objs[1] = o1;
    g_objs[2] = o2;
    g_cells[0] = cell0;
    g_cells[1] = cell1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recA, sizeof recA);
    sc.add(recB, sizeof recB);
    sc.add(zA, sizeof zA);
    sc.add(zB, sizeof zB);
    sc.add(cell0, sizeof cell0);
    sc.add(cell1, sizeof cell1);
    sc.add(o0, sizeof o0);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::fill(c.rng, zA, sizeof zA);
        lab::fill(c.rng, zB, sizeof zB);
        lab::fill(c.rng, cell0, sizeof cell0);
        lab::fill(c.rng, cell1, sizeof cell1);
        for (uint8_t* o : g_objs) {
            lab::fill(c.rng, o, 0x40);
            lab::put32(o, 0xC, c.rng.coin() ? 0u : c.rng.u32());     // the field the function writes: both zero and non-zero old values
        }
        lab::putp(zA, 0, vtZ.slot);
        lab::putp(zB, 0, vtZ.slot);
        const bool nullZ = (c.rng.below(8) == 0);                    // this->0x10->0x8 == 0 (both records: the mocks never run in that case)
        lab::putp(recA, 8, nullZ ? nullptr : zA);
        lab::putp(recB, 8, nullZ ? nullptr : zB);
        lab::putp(self, 0x10, c.rng.coin() ? recA : recB);
        const uint32_t name = c.rng.u32();                           // never dereferenced by the function (the 0x005B2020 mock only logs it)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const void*)(uintptr_t)name); },
                  [&] { return h2::impl::ZGEOM_vf069(self, nullptr, (const void*)(uintptr_t)name); });
    }
}
