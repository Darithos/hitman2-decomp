// Differential test: ZLNKWHANDS_vf284 (0x004824B0) against the original code: virtual calls only (slots 311, 310 on this; 203, 196, 115 on pool objects), a JUMP TABLE switch on the
// result of the chained call a.vf203().vf196() (cmp eax,7; ja; jmp [eax*4+0x48256C]).
//   Every table target is driven: values 0 and 1 (-> 0x4824F9: the b-object branch), 2..6 (-> 0x48254B), 7 (-> 0x482555) and > 7 (default; including 0x100 / 0x80000000 / 0xFFFFFFFF that
//   have a zero low byte or a sign bit: the original compares the FULL EAX unsigned). vf115 returns junk in bits 8..31 and 0 / non-zero in AL (the original tests AL only).
//   vf311 / vf310 return a pool object or null (null a -> `mov eax,[this+0x281]`, null b -> default). Everything the original returns is a `mov eax,[this+X]`: full EAX compared.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf284.cpp"

namespace {
alignas(16) uint8_t g_pool[4][0x40];
lab::MockVT g_vtObj;

template <unsigned SLOT> void* __fastcall MPick(void* self, void*) {          // a pool object (index 0..3) or null
    lab::rec(SLOT, self);
    const uint32_t r = lab::ret32() % 6;
    return r >= 4 ? nullptr : g_pool[r];
}
void* __fastcall M203(void* self, void*) {                                    // never null: the original dereferences the result
    lab::rec(203, self);
    return g_pool[lab::ret32() & 3];
}
uint32_t __fastcall M196(void* self, void*) {                                 // the switch value
    lab::rec(196, self);
    static const uint32_t v[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0x100, 0x80000000u, 0xFFFFFFFFu, 0, 1, 1};
    return v[lab::ret32() % (sizeof v / sizeof v[0])];
}
uint32_t __fastcall M115(void* self, void*, uint32_t a1) {                    // AL = 0 / non-zero, bits 8..31 junk
    lab::rec(115, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x10) ? ((r & 0xFF) | 1u) : 0u);
}
}

LAB_TEST(0x004824B0, 185, ZLNKWHANDS_vf284) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004824B0;
    lab::MockVT vtSelf;
    vtSelf.set(311, (void*)&MPick<311>);
    vtSelf.set(310, (void*)&MPick<310>);
    g_vtObj.set(203, (void*)&M203);
    g_vtObj.set(196, (void*)&M196);
    g_vtObj.set(115, (void*)&M115);
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_pool, sizeof g_pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_pool, sizeof g_pool);
        lab::putp(self, 0, vtSelf.slot);
        for (auto& o : g_pool) lab::putp(o, 0, g_vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf284(self, nullptr); });
    }
}
