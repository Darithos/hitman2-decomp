// Differential test: CHM2Control_HM2Save (0x00533D30, RET 4) against the original code. The callee 0x0042BDC0 (ZSaveGame::operator<<, __thiscall, 1 stack argument, RET 4, returns `this` in
// full EAX) is mocked: it logs ECX and the value and returns a random full EAX; in some cases the FIRST call overwrites the dword this+8 (the save object overlaps the control), which
// proves that [this+8] is re-read after the first call. The full EAX (= second result with AL forced to 1) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CHM2Control_HM2Save.cpp"

namespace {
bool g_first = true;
uint32_t __fastcall MSave(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    if (g_first && (lab::ret32() & 1)) lab::put32(self, 0, lab::ret32());     // the save object overlaps the control: ECX = this+8 in those cases
    g_first = false;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00533D30, 37, CHM2Control_HM2Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00533D30;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MSave);
    cm.sites({0x00533D3E, 0x00533D49});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t save[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(save, sizeof save);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, save, sizeof save);
        void* const s = (c.rng.below(3) == 0) ? (void*)(self + 8) : (void*)save;     // overlap: the mock's write at ECX hits this+8
        lab::Both(c, sc, c.rng.u32(), [&] { g_first = true; return original(self, s); }, [&] { g_first = true; return h2::impl::CHM2Control_HM2Save(self, nullptr, s); });
    }
}
