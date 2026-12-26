// Differential test: FUN_0059c850 (0x0059C850) against the original code. __thiscall, 3 stack arguments (RET 0xC). Two direct calls are mocked:
//   0x0059C890 (site 0x0059C869): __thiscall, 2 stack arguments (RET 8), ECX = [this]; writes the 8-byte local frame buffer (the mock fills the WHOLE 8 bytes), EAX random.
//   0x0059C9C0 (site 0x0059C883): __thiscall, 5 stack arguments (RET 0x14), ECX = [this] (re-read); logs the BYTES of the local buffer (its address differs between runs); EAX = its result.
// The byte flag a3 is written first (it may alias the object).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059c850.cpp"

namespace {
uint32_t __fastcall M59C890(void* self, void*, uint8_t* buf, uint32_t a2) {
    lab::rec(0x0059C890, self, a2);
    for (int i = 0; i < 8; ++i) buf[i] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M59C9C0(void* self, void*, void* a1, const uint8_t* in, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(0x0059C9C0, self, a1, a3, a4, a5);
    for (int i = 0; i < 8; ++i) lab::g_env.log.push_back(in[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059C850, 63, FUN_0059c850) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x0059C850;
    lab::CallMocks cm;
    cm.mock(0x0059C890, (void*)&M59C890);
    cm.mock(0x0059C9C0, (void*)&M59C9C0);
    cm.sites({0x0059C869, 0x0059C883});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], inner[0x20], out[0x20];
    uint8_t flag[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    sc.add(out, sizeof out);
    sc.add(flag, sizeof flag);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, flag, sizeof flag);
        lab::putp(self, 0, inner);
        const uint32_t a2 = c.rng.u32();
        uint8_t* a3 = flag;
        if (c.rng.below(5) == 0) a3 = self;                               // the flag byte aliases the object's first byte
        if (c.rng.below(7) == 0) a3 = reinterpret_cast<uint8_t*>(self) + 1;   // ... or the pointer [this] itself: the re-read sees the written byte
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, a2, a3); }, [&] { return h2::impl::FUN_0059c850(self, nullptr, out, a2, a3); });
    }
}
