// Differential test: ZGEOM_vf064 (0x0043D980) against the original code.
// Mocked: the three direct callees (0x005BDBA0 "ready" check with junk in the upper EAX bits, 0x0040D7D0 handle -> object, 0x005B28D0 destructor-like on the
// 0x80-byte area frame+0xC) and the vtable slots 18 / 20 (iterator begin / next on the Z object this->0x10->0x8) and 113 (on this).
// The iterator mocks fill the WHOLE 0x8C-byte frame the original reserves with scripted data and log a checksum of it at entry, so a wrong pointer or a frame that is
// too small is a MISMATCH; the slot-113 mock fills the whole 0x80 bytes above frame+0xC and 0x005B28D0 logs a checksum of that area.
// The mocks sometimes repoint this->0x10 at a second record (second Z object): fields the original re-reads after a call but ours caches would differ in the log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf064.cpp"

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
    fillDw(p, 0x8C / 4);
    mutate();
    return lab::ret32();
}
uint32_t __fastcall Slot20(void* self, void*, uint32_t* p) {
    lab::rec(20, self, checksum(p, 0x8C / 4));
    const uint32_t h = lab::ret32();
    fillDw(p, 0x8C / 4);
    if ((lab::ret32() % 3) == 0) p[0] = 0;               // the iterator is exhausted
    mutate();
    return h;
}
uint32_t __fastcall Slot113(void* self, void*, uint32_t* p, uint32_t one) {
    lab::rec(113, self, one);
    fillDw(p, 0x80 / 4);                                 // the whole area above frame+0xC
    return lab::ret32();
}
uint32_t __fastcall M5BDBA0(void* self, void*) {         // AL = 0 / non-zero, the other EAX bits are junk (the original tests AL only and returns the FULL EAX only on later paths)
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
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr, checksum((const uint32_t*)ecx, 0x80 / 4));
    return lab::ret32();
}

} // namespace

LAB_TEST(0x0043D980, 169, ZGEOM_vf064) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043D980;
    lab::MockVT vtSelf, vtZ;
    vtSelf.set(113, (void*)&Slot113);
    vtZ.set(18, (void*)&Slot18);
    vtZ.set(20, (void*)&Slot20);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0043D98C, 0x0043D9C3, 0x0043DA06});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recA[0x20], recB[0x20];
    alignas(16) uint8_t zA[0x20], zB[0x20];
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
    sc.add(o0, sizeof o0);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::fill(c.rng, zA, sizeof zA);
        lab::fill(c.rng, zB, sizeof zB);
        for (uint8_t* o : g_objs) {
            lab::fill(c.rng, o, 0x40);
            if (c.rng.below(4) == 0) lab::put32(o, 0x28, 0);        // "[+0x28] == 0"
            if (c.rng.below(3) == 0) o[0x20] &= (uint8_t)~8u;       // bit 3 clear
            if (c.rng.below(3) == 0) o[0x20] |= 8u;                 // bit 3 set
        }
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(zA, 0, vtZ.slot);
        lab::putp(zB, 0, vtZ.slot);
        const bool nullZ = (c.rng.below(8) == 0);                    // this->0x10->0x8 == 0 (both records: the mocks may switch records)
        lab::putp(recA, 8, nullZ ? nullptr : zA);
        lab::putp(recB, 8, nullZ ? nullptr : zB);
        lab::putp(self, 0x10, c.rng.coin() ? recA : recB);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZGEOM_vf064(self, nullptr, a); });
    }
}
