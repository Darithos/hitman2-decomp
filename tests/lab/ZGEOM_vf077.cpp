// Differential test: ZGEOM_vf077 (0x0043E380) against the original code.
//   0x005BDBA0  __thiscall (ECX = this->8), only AL is tested; the mock returns AL == 0 with junk above it a quarter of the time (the EAX at that RET is the callee's whole EAX)
//   0x004029D0  __cdecl free(p); the mock may swap this->0x10 (the original re-reads it for the `->0x10 = 0` store)
//   0x0040D7D0  __thiscall (ECX = the slot-12 result), returns an object pointer or 0 (MockPtr: pointers from g_retPtrs, two null entries)
//   slot 5 (no args, whole EAX tested: sometimes non-zero with a zero low byte), slot 12 (arg 0), slot 16 (arg this), slot 0 (arg 1, the destructor call)
// To catch stale pointers, the mocks sometimes swap this->0x10 between two nodes and change a node's list pointer (to the other list object, or to null where the original
// null-checks it); the original re-reads this->0x10 and ->8 at every one of those points.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf077.cpp"

namespace {
uint8_t* g_self;
uint8_t* g_X[2];
uint8_t* g_Y[2];

void churn(bool allowNull) {
    const uint32_t r = lab::ret32();
    if ((r % 5) == 0) {                                                          // never swap in a node whose list pointer is null where the original does not check it
        uint8_t* const target = g_X[(r >> 8) & 1];
        if (allowNull || lab::get32(target, 8) != 0) lab::putp(g_self, 0x10, target);
    }
    if ((r % 7) == 0) {
        const uint32_t q = r >> 12;
        if (allowNull && (q & 3) == 0) lab::put32(g_X[(q >> 2) & 1], 8, 0);
        else lab::putp(g_X[(q >> 2) & 1], 8, g_Y[(q >> 3) & 1]);
    }
}
uint32_t __fastcall Mock5BDBA0(void* self, void*) {
    lab::rec(0x005BDBA0, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return r & 0xFFFFFF00u;                                    // AL == 0, junk above
    return (r & 0xFFFFFF00u) | ((r & 0xFF) ? (r & 0xFF) : 0x80u);                // AL != 0, junk above
}
uint32_t __cdecl FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    churn(true);
    return lab::ret32();
}
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    churn(false);                                                                // the original dereferences ->0x10->8 right after a non-zero result
    switch (r % 5) {
        case 0: case 1: return 0;                                                // ends the loop
        case 2: return 0x100u;                                                   // non-zero, low byte zero: the whole EAX is tested
        default: return r | 2u;
    }
}
uint32_t __fastcall Slot12(void* self, void*, uint32_t a) {
    lab::rec(12, self, a);
    churn(true);
    return lab::ret32();
}
uint32_t __fastcall Slot16(void* self, void*, void* a) {
    lab::rec(16, self, a);
    churn(true);
    return lab::ret32();
}
uint32_t __fastcall Slot0(void* self, void*, uint32_t a) {
    lab::rec(0, self, a);
    churn(true);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043E380, 151, ZGEOM_vf077) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043E380;
    lab::MockVT vt;
    vt.set(5, (void*)&Slot5);
    vt.set(12, (void*)&Slot12);
    vt.set(16, (void*)&Slot16);
    vt.set(0, (void*)&Slot0);
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&Mock5BDBA0);
    cm.mock(0x004029D0, (void*)&FreeMock);
    cm.mock(0x0040D7D0, (void*)&lab::MockPtr<0x0040D7D0>::fn);
    cm.sites({0x0043E386, 0x0043E3A2, 0x0043E3E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], X[2][0x20], Y[2][0x20], obj[4][0x40], buf[0x20];
    g_self = self;
    g_X[0] = X[0]; g_X[1] = X[1];
    g_Y[0] = Y[0]; g_Y[1] = Y[1];
    lab::g_retPtrs = {obj[0], obj[1], obj[2], obj[3], nullptr, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : X) sc.add(b, sizeof b);
    for (auto& b : Y) sc.add(b, sizeof b);
    for (auto& b : obj) sc.add(b, sizeof b);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : X) lab::fill(c.rng, b, sizeof b);
        for (auto& b : Y) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vt.slot); }
        for (auto& b : obj) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vt.slot); }
        lab::fill(c.rng, buf, sizeof buf);
        lab::put32(self, 8, c.rng.u32());                                        // the ECX of 0x005BDBA0: any value, it is only passed on
        lab::putp(self, 0x10, X[0]);
        lab::putp(X[0], 8, Y[0]);
        lab::putp(X[1], 8, Y[1]);
        lab::putp(X[0], 0x10, buf);                                              // the buffer that is freed ...
        lab::putp(X[1], 0x10, buf + 4);
        if (c.rng.below(4) == 0) lab::put32(X[0], 0x10, 0);                      // ... or not
        if (c.rng.below(5) == 0) lab::put32(X[0], 8, 0);                         // no list object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf077(self, nullptr); });
    }
}
