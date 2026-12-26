// Differential test: ZItem_vf185 (0x00474650) against the original code. The direct callees are mocked (tests/lab/callmock.h). The cdecl mock of 0x005BDA30 plays the
// real callee's job of unlinking the item (it rewrites the list head this+0x50 with a scripted next pointer, 0 after a few rounds), so the loop terminates and the
// per-round re-read of this+0x50 is exercised; the vf158 mock sometimes rewrites this+0x50 too, which the final `mov eax,[edi+0x50]` must pick up.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf185.cpp"

namespace {

uint8_t* g_self = nullptr;
int g_rounds = 0;

void __cdecl M5BDA30(uint32_t item) {                                  // __cdecl, one stack argument, result unused
    lab::rec(0x005BDA30, nullptr, item);
    const uint32_t r = lab::ret32();
    const uint32_t next = ((r & 3) == 0 || ++g_rounds >= 6) ? 0u : (r | 0x1000u);
    lab::put32(g_self, 0x50, next);
}
uint32_t __fastcall Slot158(void* self, void*, uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(158, self, a, b, cc, d);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x50, lab::ret32());
    return lab::ret32();
}

} // namespace

LAB_TEST(0x00474650, 107, ZItem_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00474650;
    lab::MockVT vt;
    vt.set(158, (void*)&Slot158);
    lab::CallMocks cm;
    cm.mock(0x005BA620, (void*)&lab::MockU32<0x005BA620>::fn);          // thiscall, no stack arguments (result unused by the original)
    cm.mock(0x005BDA30, (void*)&M5BDA30);
    cm.sites({0x00474666, 0x0047466C, 0x00474689, 0x0047468F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x50, 0);                   // empty list
        else lab::put32(self, 0x50, c.rng.u32() | 1u);
        const uint32_t name = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_rounds = 0; return original(self, name); }, [&] { g_rounds = 0; return h2::impl::ZItem_vf185(self, nullptr, name); });
    }
}
