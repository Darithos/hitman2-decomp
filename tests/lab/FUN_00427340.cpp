// Differential test: FUN_00427340 (0x00427340, __thiscall(a), RET 4, recursive) against the original code. 0x00429240 (__thiscall, plain RET, null-safe: returns 0 for a null ECX, else a
// random 0 / 1) decides the walk over the child list of `a` (nodes with the child at +0x54 and the next at +0x60); the recursion 0x00427340 (__thiscall, one stack argument) is
// mocked at its call site; the virtual slot 157 (= [vtable+0x274], TWO stack arguments, RET 8) of `a` is a mock that sometimes clears or replaces a+0x50 (so the loop ends). EAX = 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00427340.cpp"

namespace {
uint8_t* g_t7340nodes = nullptr;
uint32_t __fastcall T7340Chk(void* ecx, void*) {
    lab::rec(0x00429240, ecx);
    if (!ecx) return 0u;
    return lab::retBool();
}
uint32_t __fastcall T7340V157(void* self, void*, uint32_t node, uint32_t z) {
    lab::rec(157, self, node, z);
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::put32(self, 0x50, 0u);
    else if (r & 2u) lab::putp(self, 0x50, g_t7340nodes + 0x70 * ((r >> 4) % 6));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00427340, 81, FUN_00427340) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00427340;
    lab::CallMocks cm;
    cm.mock(0x00429240, (void*)&T7340Chk);
    cm.mock(0x00427340, (void*)&lab::MockU32<0x00427340, uint32_t>::fn);
    cm.sites({0x0042734E, 0x0042735D, 0x00427367});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(157, (void*)&T7340V157);                            // [vtable+0x274] of `a` (receiver loaded from the argument: vtable address unknown)
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t a[0x100];
    alignas(16) uint8_t nodes[0x70 * 6];
    g_t7340nodes = nodes;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::putp(a, 0, vt.slot);
        lab::putp(a, 0x50, c.rng.below(4) == 0 ? nullptr : static_cast<void*>(nodes + 0x70 * c.rng.below(6)));
        for (uint32_t n = 0; n < 6; ++n) lab::putp(nodes + 0x70 * n, 0x60, c.rng.below(5) == 0 ? nullptr : static_cast<void*>(nodes + 0x70 * c.rng.below(6)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00427340(self, nullptr, a); });
    }
}
