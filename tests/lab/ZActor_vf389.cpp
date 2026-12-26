// Differential test: ZActor_vf389 (0x0046A050) against the original code, with mock vtables for this, p and q.
#include "lab.h"
#include "../../src/player/ZActor_vf389.cpp"

namespace {
void* g_p = nullptr;
void* g_q = nullptr;
// slot 309 of this: p, or null now and then; slot 203 of p: always q; slot 196 of q: a small signed number around the accepted values (2 and 4..6)
void* __fastcall Slot309(void* self, void*) { lab::rec(309, self); return (lab::ret32() % 5 == 0) ? nullptr : g_p; }
void* __fastcall Slot203(void* self, void*) { lab::rec(203, self); return g_q; }
int32_t __fastcall Slot196(void* self, void*) { lab::rec(196, self); return (int32_t)(lab::ret32() % 12) - 2; }
} // namespace

LAB_TEST(0x0046A050, 86, ZActor_vf389) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046A050;
    lab::MockVT vtSelf, vtP, vtQ;
    vtSelf.set(309, (void*)&Slot309);
    vtP.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtP.set(203, (void*)&Slot203);
    vtQ.set(196, (void*)&Slot196);
    alignas(16) uint8_t self[0x6C0], p[0x40], q[0x40];
    g_p = p;
    g_q = q;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(q, sizeof q);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, q, sizeof q);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(p, 0, vtP.slot);
        lab::putp(q, 0, vtQ.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf389(self, nullptr); });
    }
}
