// Differential test: ZLoadGame_GetRefTabRaw_0042BC40 (0x0042BC40) against the original code. Virtual slots 3 and 32 of the table object and slot 5 of the load object
// are vtable mocks; the direct callee 0x0042BDE0 ("read 4 bytes") is mocked by call-site rewriting (callmock.h).
//
//  * slot 5 writes the (small, scripted) count through the pointer it is given -- in the original that is the function's own ARGUMENT SLOT, in ours a local;
//  * 0x0042BDE0 fills the WHOLE room the original has for the local it is handed (R2): &C = 4 bytes, &A = 12 bytes (A, B, C adjacent, A lowest), &B = 8 bytes;
//  * slot 32 sometimes rewrites the count through the slot-5 pointer (never below the iterations done, so the loop ends) and sometimes swaps the vtable of the
//    table object: the original re-reads the count and the table's vtable after every iteration, and the vtable of `this` only after the slot-3 call (which
//    swaps it half of the time).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZLoadGame_GetRefTabRaw_0042BC40.cpp"

namespace {
void* g_self = nullptr;
void* g_tab = nullptr;
lab::MockVT* g_vtSelfB = nullptr;
lab::MockVT* g_vtTabA = nullptr;
lab::MockVT* g_vtTabB = nullptr;
uint32_t* g_countPtr = nullptr;
uint32_t g_count = 0;     // scripted count for this case
uint32_t g_iter = 0;      // slot-32 calls so far in this run
uint32_t g_reads = 0;     // 0x0042BDE0 calls so far in this run
const unsigned kRoom[3] = {4, 12, 8};   // room of the local handed to the 1st call (&C), the 2nd (&A) and the 3rd (&B) of an iteration

uint32_t __fastcall Slot3(void* self, void*) {
    lab::rec(3, self);
    if (lab::ret32() & 1) lab::putp(g_self, 0, g_vtSelfB->slot);
    return lab::ret32();
}
template <unsigned TAG> uint32_t __fastcall Slot5(void* self, void*, uint32_t* p) {
    lab::rec(TAG, self);                 // the pointer is a stack address (differs between the two runs): not logged
    g_countPtr = p;
    *p = g_count;
    return lab::ret32();
}
template <unsigned TAG> uint32_t __fastcall Slot32(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(TAG, self, a, b, c);
    ++g_iter;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) *g_countPtr = g_iter + ((r >> 2) & 3);
    if ((r & 0x300) == 0) lab::putp(g_tab, 0, (r & 0x400) ? g_vtTabB->slot : g_vtTabA->slot);
    return lab::ret32();
}
uint32_t __fastcall M0042BDE0(void* self, void*, uint8_t* p) {      // __thiscall, RET 4
    lab::rec(0x0042BDE0, self);
    const unsigned room = kRoom[g_reads++ % 3];
    for (unsigned i = 0; i < room; ++i) p[i] = static_cast<uint8_t>(lab::ret32());
    return reinterpret_cast<uint32_t>(self);
}
} // namespace

LAB_TEST(0x0042BC40, 127, ZLoadGame_GetRefTabRaw_0042BC40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042BC40;
    lab::MockVT vtSelfA, vtSelfB, vtTabA, vtTabB;
    vtSelfA.set(5, (void*)&Slot5<5>);
    vtSelfB.set(5, (void*)&Slot5<0x105>);
    vtTabA.set(3, (void*)&Slot3);
    vtTabA.set(32, (void*)&Slot32<32>);
    vtTabB.set(3, (void*)&Slot3);
    vtTabB.set(32, (void*)&Slot32<0x120>);
    g_vtSelfB = &vtSelfB;
    g_vtTabA = &vtTabA;
    g_vtTabB = &vtTabB;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M0042BDE0);
    cm.sites({0x0042BC77, 0x0042BC83, 0x0042BC8F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], tab[0x40];
    g_self = self;
    g_tab = tab;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::putp(self, 0, vtSelfA.slot);
        lab::putp(tab, 0, vtTabA.slot);
        g_count = (c.rng.below(6) == 0) ? 0u : 1u + c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_iter = 0; g_reads = 0; return original(self, tab); },
                  [&] { g_iter = 0; g_reads = 0; return h2::impl::ZLoadGame_GetRefTabRaw_0042BC40(self, nullptr, tab); });
    }
}
