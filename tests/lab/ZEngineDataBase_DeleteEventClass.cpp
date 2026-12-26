// Differential test: ZEngineDataBase_DeleteEventClass (0x0041C220) against the original code. Event nodes live in blocks; the event's prev/next pointers (+0x52/+0x56) are null, other
// nodes, the event itself, or point INTO `this` so that the unlink store lands on the list head (+0x5D13) / the counter (+0x5D17) (aliasing). Flag 0x10 of ev[8] is driven both ways; the
// object at this+8 is null or a mock whose slot 1 (RET 4, one argument) logs ECX and the argument and sometimes changes the counter (re-read by the original). EAX = the new counter.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_DeleteEventClass.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t g_bump = 0;
uint32_t __fastcall M1(void* self, void*, uint32_t a1) {
    lab::rec(1u, self, a1);
    if (g_bump & 1) lab::put32(g_self, 0x5D17, lab::get32(g_self, 0x5D17) + (g_bump >> 1));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041C220, 93, ZEngineDataBase_DeleteEventClass) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041C220;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    static uint8_t self[0x5E00];
    alignas(16) uint8_t ev[0x80];
    alignas(16) uint8_t nodeP[0x80];
    alignas(16) uint8_t nodeN[0x80];
    alignas(16) uint8_t obj[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    sc.add(nodeP, sizeof nodeP);
    sc.add(nodeN, sizeof nodeN);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, nodeP, sizeof nodeP);
        lab::fill(c.rng, nodeN, sizeof nodeN);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 8, c.rng.below(4) == 0 ? nullptr : (void*)obj);
        void* const links[] = {nullptr, nodeP, nodeN, ev, self + 0x5D17 - 0x56, self + 0x5D17 - 0x52, self + 0x5D13 - 0x56, self + 0x5D13 - 0x52};
        const uint32_t pk = c.rng.below(8), nk = c.rng.below(8);
        lab::putp(ev, 0x52, pk < 3 ? links[pk] : (pk == 3 ? nullptr : links[pk]));
        lab::putp(ev, 0x56, nk < 3 ? links[nk] : (nk == 3 ? nullptr : links[nk]));
        if (c.rng.below(3) == 0) lab::put32(ev, 0x52, 0);
        if (c.rng.below(3) == 0) lab::put32(ev, 0x56, 0);
        g_bump = c.rng.u32() & 0xFF;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ev); }, [&] { return h2::impl::ZEngineDataBase_DeleteEventClass(self, nullptr, ev); });
    }
}
