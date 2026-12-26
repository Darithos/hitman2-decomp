// Differential test: ZActor_vf366 (0x004697D0) against the original code. Lab v2: the __cdecl callee 0x004029D0 (4 call sites) is mocked.
// EAX is compared in full: (vf362 result | mode) & 0xFFFFFF00 | byte(this+0x66F) when that byte is non-zero, else the vf367 result.
// The free mock logs this+0x5A9 / 0x5AD / 0x670 at call time (write order) and sometimes rewrites rec+0x10 / rec+0x14 / this+0x670 (the original re-reads them after the call);
// the vf370 / vf362 / vf367 mocks log the fields they can see.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf366.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_rec = nullptr;
void __cdecl M4029D0(void* p) {
    lab::rec(0x004029D0, nullptr, p, lab::get32(g_self, 0x5A9), lab::get32(g_self, 0x5AD), lab::get32(g_self, 0x670));
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_rec, 0x10, (r & 4) ? 0u : lab::ret32() | 1u);
    if ((r & 0x18) == 0) lab::put32(g_rec, 0x14, (r & 0x20) ? 0u : lab::ret32() | 1u);
    if ((r & 0x300) == 0) lab::put32(g_self, 0x670, (r & 0x400) ? 0u : lab::ret32() | 1u);
}
void __fastcall Slot370(void* self, void*, uint32_t a) { lab::rec(370, self, a, lab::get32(self, 0x5A9), lab::get32(self, 0x5AD), lab::get32(self, 0x670), lab::get32(self, 0x5B1)); }
uint32_t __fastcall Slot362(void* self, void*, void* p, uint32_t a) { lab::rec(362, self, p, a, lab::get32(self, 0x5A9), lab::get32(self, 0x5AD), lab::get32(self, 0x670), lab::get32(self, 0x5B1)); return lab::ret32(); }
uint32_t __fastcall Slot367(void* self, void*) { lab::rec(367, self, lab::get32(self, 0x5A9), lab::get32(self, 0x5AD), lab::get32(self, 0x670), lab::get32(self, 0x66C)); return lab::ret32(); }
} // namespace

LAB_TEST(0x004697D0, 176, ZActor_vf366) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004697D0;
    lab::MockVT vt;
    vt.set(370, (void*)&Slot370);                                                // 0x5c8 (0)
    vt.set(362, (void*)&Slot362);                                                // 0x5a8 (&this+0x57C, 1): full EAX result
    vt.set(367, (void*)&Slot367);                                                // 0x5bc: full EAX result
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);                                        // __cdecl, one pointer argument
    cm.sites({0x004697FA, 0x0046980A, 0x0046981A, 0x00469823});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t rec[0x40];
    g_self = self;
    g_rec = rec;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x5AD, 0); else lab::putp(self, 0x5AD, rec);
        if (c.rng.below(2) == 0) self[0x66F] = 0;
        for (unsigned off = 0x0C; off <= 0x14; off += 4) if (c.rng.below(3) == 0) lab::put32(rec, off, 0);
        uint32_t mode = c.rng.u32();
        if (c.rng.below(3) == 0) mode = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mode); }, [&] { return h2::impl::ZActor_vf366(self, nullptr, mode); });
    }
}
