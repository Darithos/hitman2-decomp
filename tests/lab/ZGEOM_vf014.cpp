// Differential test: ZGEOM_vf014 (0x0043BA00) against the original code.
//   direct calls (lab v2 mocks): 0x005BDBA0 (__thiscall, this = this->8, no stack args, AL = bool with junk in the upper bytes)
//                                0x0040D7D0 (__thiscall, this = the element handle, no stack args, result null or a pointer to a test object)
//   virtual calls: Q = this->0x10->8 (re-read from memory before every use) has vf17 / vf18 / vf20 (one stack arg = the address of the original's 12-byte local
//   "cookie", which the mocks fill completely and log BY VALUE); `this` has vf65 (object, object->0x10) in two different vtables.
// Every mock may re-point this->0x10, P->8 and the vtable of `this` (the original re-reads them all), which makes any cached read visible in the call log.
// vf20 returns the element and ends the walk by writing a zero first dword into the cookie after a scripted number of calls.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf014.cpp"

namespace {
struct World {
    uint8_t* self = nullptr;
    uint8_t* P[2] = {};
    uint8_t* Q[2] = {};
    uint8_t* R[2] = {};             // the objects 0x0040D7D0 may return (dereferenced at +0x10)
    void*    vt[2] = {};            // two vtables for `this`
    int      remaining = 0;         // how many more vf20 calls report "more elements"
} g_w;

void Churn() {                      // the mocks may re-point the fields the original re-reads
    const uint32_t r = lab::ret32();
    uint8_t* const np = g_w.P[(r >> 2) & 1];
    if ((r & 3) == 0 && lab::get32(np, 8) != 0) lab::putp(g_w.self, 0x10, np);   // only to a P that still has a list object (the original does not re-test it)
    if (((r >> 3) & 3) == 0) lab::putp(g_w.P[(r >> 5) & 1], 8, g_w.Q[(r >> 6) & 1]);
    if (((r >> 7) & 3) == 0) lab::putp(g_w.self, 0, g_w.vt[(r >> 9) & 1]);
}
uint32_t NonZero() {                // non-zero dwords of different shapes (a byte or word test of the cookie would miss some)
    const uint32_t v = lab::ret32();
    switch (v & 7) {
        case 0: return 0x00000100u;
        case 1: return 0x01000000u;
        case 2: return 0x00010000u;
        case 3: return 1u;
        default: return v | 0x80u;
    }
}

uint32_t __fastcall M5BDBA0(void* x, void*) {
    lab::rec(0x005BDBA0, x);
    Churn();
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();        // AL decides; the upper bytes are junk (and reach EAX when AL == 0)
}
void* __fastcall M40D7D0(void* elem, void*) {
    lab::rec(0x0040D7D0, elem);
    Churn();
    const uint32_t v = lab::ret32();
    return ((v & 3) == 0) ? nullptr : (void*)g_w.R[(v >> 2) & 1];
}
uint32_t __fastcall S18(void* q, void*, uint32_t* ck) {
    lab::rec(18, q);                                             // the cookie is not initialised yet: not logged
    for (int k = 0; k < 3; ++k) ck[k] = lab::ret32();            // the whole 12-byte region
    Churn();
    return lab::ret32();
}
uint32_t __fastcall S20(void* q, void*, uint32_t* ck) {
    lab::rec(20, q, ck[0], ck[1], ck[2]);                        // the cookie as the previous list call left it
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    ck[0] = (g_w.remaining > 0) ? NonZero() : 0u;
    if (g_w.remaining > 0) --g_w.remaining;
    Churn();
    return lab::ret32();                                         // the element handle (also the EAX of the exits that follow vf20)
}
uint32_t __fastcall S17(void* q, void*, uint32_t* ck) {
    lab::rec(17, q, ck[0], ck[1], ck[2]);
    ck[1] = lab::ret32();
    ck[2] = lab::ret32();
    Churn();
    return lab::ret32();
}
uint32_t __fastcall S65a(void* self, void*, void* obj, uint32_t f) { lab::rec(65, self, obj, f); Churn(); return lab::ret32(); }
uint32_t __fastcall S65b(void* self, void*, void* obj, uint32_t f) { lab::rec(165, self, obj, f); Churn(); return lab::ret32(); }
}

LAB_TEST(0x0043BA00, 137, ZGEOM_vf014) {
    typedef uint32_t(__thiscall * Fn)(void*);                    // plain RET; EAX as described in the reimplementation header
    const Fn original = (Fn)0x0043BA00;
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.sites({0x0043BA09, 0x0043BA42});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, qvt;
    vtA.set(65, (void*)&S65a);
    vtB.set(65, (void*)&S65b);
    qvt.set(17, (void*)&S17);
    qvt.set(18, (void*)&S18);
    qvt.set(20, (void*)&S20);
    alignas(16) uint8_t self[0x40], P[2][0x20], Q[2][0x10], R[2][0x40];
    g_w.self = self;
    g_w.P[0] = P[0]; g_w.P[1] = P[1];
    g_w.Q[0] = Q[0]; g_w.Q[1] = Q[1];
    g_w.R[0] = R[0]; g_w.R[1] = R[1];
    g_w.vt[0] = vtA.slot; g_w.vt[1] = vtB.slot;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P[0], sizeof P[0]); sc.add(P[1], sizeof P[1]);
    sc.add(Q[0], sizeof Q[0]); sc.add(Q[1], sizeof Q[1]);
    sc.add(R[0], sizeof R[0]); sc.add(R[1], sizeof R[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P[0], sizeof P[0]); lab::fill(c.rng, P[1], sizeof P[1]);
        lab::fill(c.rng, Q[0], sizeof Q[0]); lab::fill(c.rng, Q[1], sizeof Q[1]);
        lab::fill(c.rng, R[0], sizeof R[0]); lab::fill(c.rng, R[1], sizeof R[1]);
        lab::putp(self, 0, g_w.vt[c.rng.u32() & 1]);
        lab::putp(self, 0x10, P[c.rng.u32() & 1]);
        for (int k = 0; k < 2; ++k) {
            lab::putp(Q[k], 0, qvt.slot);
            lab::putp(P[k], 8, (c.rng.below(5) == 0) ? nullptr : (void*)Q[c.rng.u32() & 1]);    // sometimes no list object (the early exit)
        }
        const int remaining = (int)c.rng.below(5);                // 0..4 elements
        auto run = [&](auto&& f) { g_w.remaining = remaining; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self); }); },
                  [&] { return run([&] { return h2::impl::ZGEOM_vf014(self, nullptr); }); });
    }
}
