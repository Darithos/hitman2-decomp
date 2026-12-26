// Differential test: FUN_005ccfc0 (0x005CCFC0) against the original code (__thiscall, one stack argument, RET 4): a = [this+0x1D] (unaligned allocator pointer); vt = [a] (kept); r = FUN_005cce50(this, node)
// (direct call 0x005CCFD0, thiscall RET 4, mocked); a2 = [this+0x1D] RE-READ; call [vt+0x20](a2, r) (slot 8, one stack argument, mocked); EAX = 0.
// The mock of 0x005CCE50 also MUTATES memory the original reads afterwards (depending on a per-case mode): mode 1 redirects [this+0x1D] to a second allocator object (the original uses the new
// object as ECX but keeps the OLD vtable pointer it had loaded), mode 2 replaces the first allocator's vtable pointer in memory (the original still calls the slot of the cached vtable). A
// reimplementation that re-reads either value differently logs a different call.
// ASSUMPTION (limit): the allocator's slot 8 pops one argument (`push eax ; call [edi+0x20]` and nothing cleans up afterwards); the allocator class behind [this+0x1D] is not known statically.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ccfc0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_allocA = nullptr;
uint8_t* g_allocB = nullptr;
void* g_vtB = nullptr;
int g_mode = 0;
uint32_t __fastcall MockCce50(void* self, void*, uint32_t node) {
    lab::rec(0x005CCE50u, self, node);
    const uint32_t r = lab::ret32();
    if (g_mode == 1) lab::putp(g_self, 0x1D, g_allocB);
    if (g_mode == 2) lab::putp(g_allocA, 0, g_vtB);
    return r;
}
} // namespace

LAB_TEST(0x005CCFC0, 35, FUN_005ccfc0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005CCFC0;
    lab::CallMocks cm;
    cm.mock(0x005CCE50, (void*)&MockCce50);
    cm.sites({0x005CCFD0});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT vtA, vtB;
    vtA.set(8, (void*)&lab::MockU32<0x1008, uint32_t>::fn);
    vtB.set(8, (void*)&lab::MockU32<0x2008, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], allocA[0x20], allocB[0x20];
    g_self = self; g_allocA = allocA; g_allocB = allocB; g_vtB = vtB.slot;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(allocA, sizeof allocA);
    sc.add(allocB, sizeof allocB);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, allocA, sizeof allocA);
        lab::fill(c.rng, allocB, sizeof allocB);
        lab::putp(allocA, 0, vtA.slot);
        lab::putp(allocB, 0, vtB.slot);
        lab::putp(self, 0x1D, allocA);
        g_mode = (int)c.rng.below(3);
        const uint32_t node = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005ccfc0(self, nullptr, node); });
    }
    g_self = g_allocA = g_allocB = nullptr; g_vtB = nullptr;
}
