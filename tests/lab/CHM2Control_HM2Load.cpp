// Differential test: CHM2Control_HM2Load (0x00533D60, RET 4) against the original code. The callee 0x0042BDE0 (ZLoadGame::operator>>, __thiscall, 1 stack argument = a pointer, RET 4,
// returns `this` in full EAX) is mocked: it logs ECX and the pointer, writes a scripted dword through it (so the post-state proves the pointers are this+4 and this+8) and returns a
// random full EAX. The full EAX (= second result with AL forced to 1) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CHM2Control_HM2Load.cpp"

namespace {
uint32_t __fastcall MLoad(void* self, void*, void* p) {
    lab::rec(0x0042BDE0, self, p);
    lab::put32(p, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00533D60, 37, CHM2Control_HM2Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00533D60;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MLoad);
    cm.sites({0x00533D6E, 0x00533D79});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t load[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(load, sizeof load);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, load, sizeof load);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, load); }, [&] { return h2::impl::CHM2Control_HM2Load(self, nullptr, load); });
    }
}
