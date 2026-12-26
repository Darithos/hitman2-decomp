// Differential test: ZBaseGeom_RemoveDynamicParent (0x005BB500) against the original. The recursive call (site 0x005BB532, __thiscall, no stack argument, plain RET) is mocked: the mock logs
// ECX, returns a scripted FULL EAX (the real callee writes all of EAX on every path) and sometimes CHANGES the next-sibling pointer at this+0x60 (the original re-reads it AFTER the call).
// Cases: parent record null (flags = 0x200002, no loop); a record whose class node has bit 0x100000 clear/set; 0..3 children; the record being the geom itself.
// Not drivable: a non-null record whose +0x0C node pointer is null (the original dereferences null + 0x23; page 0 cannot be mapped).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBaseGeom_RemoveDynamicParent.cpp"

namespace {
uint8_t* g_tail = nullptr;                                   // the terminal sibling: never rewritten, so a rewritten chain cannot loop
uint32_t __fastcall MRecurse(void* self, void*) {
    lab::rec(0x005BB500, self);
    const uint32_t sel = lab::ret32();
    if (self != g_tail) {
        if (sel & 4) lab::putp(self, 0x60, g_tail);             // splice the tail in: a cached next pointer would miss this
        else if (sel & 8) lab::put32(self, 0x60, 0);            // or cut the chain
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005BB500, 64, ZBaseGeom_RemoveDynamicParent) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BB500;
    lab::CallMocks cm;
    cm.mock(0x005BB500, (void*)&MRecurse);
    cm.sites({0x005BB532});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec[0x80];
    alignas(16) uint8_t cls[0x40];
    alignas(16) uint8_t kid[4][0x80];
    alignas(16) uint8_t tail[0x80];
    g_tail = tail;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(cls, sizeof cls);
    for (auto& k : kid) sc.add(k, sizeof k);
    sc.add(tail, sizeof tail);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, cls, sizeof cls);
        for (auto& k : kid) lab::fill(c.rng, k, sizeof k);
        lab::fill(c.rng, tail, sizeof tail);
        uint8_t* parent = rec;
        const uint32_t mode = c.rng.below(8);
        if (mode == 0) parent = nullptr;                                  // no parent record
        else if (mode == 1) parent = self;                                // the record is the geom itself (writes to this+0x3C / +0x5C feed the reads)
        lab::putp(self, 0x54, parent);
        uint8_t* pr = parent ? parent : rec;
        lab::putp(pr, 0x0C, cls);
        const uint32_t nk = c.rng.below(5);                               // 0..4 children, linked through +0x60, the last one pointing at null
        lab::putp(pr, 0x50, nk ? kid[0] : nullptr);
        for (uint32_t k = 0; k < 4; ++k) lab::putp(kid[k], 0x60, k + 1 < nk ? (void*)kid[k + 1] : nullptr);
        lab::put32(tail, 0x60, 0);
        uint32_t flags;                                                   // the class node's dword at +0x23: bit 0x100000 clear or set, boundary values
        switch (c.rng.below(5)) {
            case 0: flags = 0x00100000u; break;
            case 1: flags = 0xFFEFFFFFu; break;
            case 2: flags = c.rng.u32() | 0x00100000u; break;
            case 3: flags = c.rng.u32() & ~0x00100000u; break;
            default: flags = c.rng.u32(); break;
        }
        lab::put32(cls, 0x23, flags);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBaseGeom_RemoveDynamicParent(self, nullptr); });
    }
}
