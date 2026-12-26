// Differential test: ZGEOM_vf065 (0x0043D550) against the original code. The two direct callees are mocked (0x004DFA10 __cdecl "allocate 8", 0x00472250 __thiscall
// constructor taking `this`), the vtable slots 17 (on this) and 22 (on p) are mocked too. The mocks of slot 17, 0x004DFA10 and 0x00472250 sometimes switch
// this->0x10 to the second record, so a field that the original RE-READS after a call but ours caches (or the other way round) is a MISMATCH.
// The result of the ctor mock is a random value: the original stores THAT (not the allocation) into rec->0x10. The full EAX is compared (early exits return this->0x8).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf065.cpp"

namespace {

uint8_t* g_self = nullptr;
uint8_t* g_recA = nullptr;
uint8_t* g_recB = nullptr;

void mutate() {                                          // maybe repoint this->0x10 at the other record
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0x10, (r & 2) ? g_recA : g_recB);
}

uint32_t __fastcall Slot17(void* self, void*) {
    lab::rec(17, self);
    mutate();
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    mutate();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;                       // null about half of the time
}
uint32_t __fastcall M472250(void* self, void*, uint32_t a) {
    lab::rec(0x00472250, self, a);
    mutate();
    return lab::ret32();
}

} // namespace

LAB_TEST(0x0043D550, 142, ZGEOM_vf065) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);                 // RET 8: the second stack argument is never read
    const Fn original = (Fn)0x0043D550;
    lab::MockVT vtSelf, vtP;
    vtSelf.set(17, (void*)&Slot17);
    vtP.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00472250, (void*)&M472250);
    cm.sites({0x0043D5A0, 0x0043D5AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owner[0x50];
    alignas(16) uint8_t recA[0x20];
    alignas(16) uint8_t recB[0x20];
    alignas(16) uint8_t p[0x40];
    g_self = self;
    g_recA = recA;
    g_recB = recB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(recA, sizeof recA);
    sc.add(recB, sizeof recB);
    sc.add(p, sizeof p);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, recA, sizeof recA);
        lab::fill(c.rng, recB, sizeof recB);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 8, owner);
        lab::putp(self, 0x10, c.rng.coin() ? recA : recB);
        lab::putp(p, 0, vtP.slot);
        // rec->0x10: zero about half of the time (the helper object is only created when it is null)
        if (c.rng.coin()) { lab::put32(recA, 0x10, 0); }
        if (c.rng.coin()) { lab::put32(recB, 0x10, 0); }
        // p->0x20 flags: zero, only bit 0x200, bit 3 present/absent, random
        uint32_t flags = c.rng.u32();
        switch (c.rng.below(8)) {
            case 0: flags = 0; break;
            case 1: flags = 0x200; break;
            case 2: flags |= 0x200; flags |= 8; break;
            case 3: flags &= ~0x200u; flags |= 8; break;
            case 4: flags &= ~8u; break;
            default: break;
        }
        lab::put32(p, 0x20, flags);
        // the old flag word of the record: sometimes already holding bit 3
        if (c.rng.below(4) == 0) { lab::put32(recA, 4, lab::get32(recA, 4) | 8u); }
        if (c.rng.below(4) == 0) { lab::put32(recB, 4, lab::get32(recB, 4) | 8u); }
        const uint32_t junk = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p, junk); }, [&] { return h2::impl::ZGEOM_vf065(self, nullptr, p, junk); });
    }
}
