// Differential test: FUN_00491d80 (0x00491D80, __thiscall, one argument, RET 4) against the original code. The owner object at this+0x6E has a mock vtable; slot 72 (+0x120) takes three stack
// arguments (id, the zero-extended word at this+0x80, the address of a one-dword stack local; RET 12): the mock logs ECX, id and the word, and (two thirds of the time) stores a random
// dword through the pointer; otherwise the local keeps the 0 the function initialised it with. The call result is dead in the original (random). EAX = the local, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00491d80.cpp"

namespace {
uint32_t __fastcall M72(void* self, void*, uint32_t id, uint32_t w, uint32_t* out) {
    lab::rec(72, self, id, w);
    const uint32_t k = lab::ret32();
    lab::g_env.log.push_back(*out);                       // the local must have been cleared
    if (k % 3 != 0) *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00491D80, 50, FUN_00491d80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00491D80;
    lab::MockVT vt;
    vt.set(72, (void*)&M72);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0x6E, owner);
        lab::putp(owner, 0, vt.slot);
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::FUN_00491d80(self, nullptr, id); });
    }
}
