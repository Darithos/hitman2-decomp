// Differential test: ZPlayer_vf380 (0x0045F5E0) against the original code. Everything the original calls is a virtual call: the table entries' slot 1 (entry mocks, which log `self` and
// the flags and sometimes raise the table count at this+0x9B5 so the re-read of the count is exercised), and the object's own slots 385/381/382/383/384 (getters) and 379 / 387
// (setters), all mocks. A getter mock sometimes swaps dword 0 of the object to an ALTERNATIVE vtable (whose mocks log a different tag) so the original's "vtable pointer read once per pair,
// used for the getter AND the setter" behaviour is compared. Counts 0, 1 .. 34 (past the 0x20-dword table: the extra entries are valid pointers too), null and non-null entries.
#include "lab.h"
#include "../../src/player/ZPlayer_vf380.cpp"

namespace {
lab::MockVT g_vt, g_vtAlt, g_evt;
uint8_t* g_self = nullptr;
alignas(16) uint8_t g_ent[40][0x40];
bool g_swap = false;

uint32_t __fastcall EntDtor(void* self, void*, uint32_t flags) {
    lab::rec(1, self, flags);
    const uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) {                                 // raise (or keep) the count: never below idx+1, so the loop still terminates
        const uint32_t idx = (uint32_t)(((uint8_t*)self - &g_ent[0][0]) / 0x40);
        uint32_t nc = idx + 1 + lab::ret32() % 3;
        if (nc > 34) nc = 34;
        lab::put32(g_self, 0x9B5, nc);
    }
    return r;
}
template <unsigned SLOT, unsigned TAG> struct Get {
    static uint32_t __fastcall fn(void* self, void*) {
        lab::rec(SLOT | TAG, self);
        const uint32_t r = lab::ret32();
        if (TAG == 0 && g_swap && (lab::ret32() & 1)) lab::putp(self, 0, g_vtAlt.slot);
        return r;
    }
};
template <unsigned SLOT, unsigned TAG> struct Set {
    static uint32_t __fastcall fn(void* self, void*, uint32_t a) {
        lab::rec(SLOT | TAG, self, a);
        return lab::ret32();
    }
};
} // namespace

LAB_TEST(0x0045F5E0, 176, ZPlayer_vf380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045F5E0;
    alignas(16) uint8_t self[0xB00];
    g_self = self;
    g_vt.set(385, (void*)&Get<385, 0>::fn);  g_vt.set(381, (void*)&Get<381, 0>::fn);  g_vt.set(382, (void*)&Get<382, 0>::fn);
    g_vt.set(383, (void*)&Get<383, 0>::fn);  g_vt.set(384, (void*)&Get<384, 0>::fn);
    g_vt.set(379, (void*)&Set<379, 0>::fn);  g_vt.set(387, (void*)&Set<387, 0>::fn);
    g_vtAlt.set(385, (void*)&Get<385, 0x1000>::fn);  g_vtAlt.set(381, (void*)&Get<381, 0x1000>::fn);  g_vtAlt.set(382, (void*)&Get<382, 0x1000>::fn);
    g_vtAlt.set(383, (void*)&Get<383, 0x1000>::fn);  g_vtAlt.set(384, (void*)&Get<384, 0x1000>::fn);
    g_vtAlt.set(379, (void*)&Set<379, 0x1000>::fn);  g_vtAlt.set(387, (void*)&Set<387, 0x1000>::fn);
    g_evt.set(1, (void*)&EntDtor);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_ent, sizeof g_ent);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_ent, sizeof g_ent);
        for (auto& e : g_ent) lab::putp(e, 0, g_evt.slot);
        lab::putp(self, 0, g_vt.slot);
        uint32_t cnt;
        switch (c.rng.below(6)) { case 0: cnt = 0; break; case 1: cnt = 1; break; case 2: cnt = 32; break; case 3: cnt = 33 + c.rng.below(2); break; default: cnt = 1 + c.rng.below(34); }
        lab::put32(self, 0x9B5, cnt);
        const uint32_t nullBias = c.rng.below(4);                  // 0: all non-null, 1: mostly null, else mixed
        for (int k = 0; k < 40; ++k) {
            const bool isNull = nullBias == 0 ? false : nullBias == 1 ? (c.rng.below(4) != 0) : (c.rng.below(3) == 0);
            lab::putp(self, 0x9B9 + 4 * k, isNull ? nullptr : (void*)g_ent[k]);
        }
        g_swap = c.rng.below(3) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf380(self, nullptr); });
    }
}
