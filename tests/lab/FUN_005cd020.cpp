// Differential test: FUN_005cd020 (0x005CD020) against the original code (__thiscall, one stack argument, RET 4): n = this->vf2(key, 0) (slot 2 of this's vtable, 0x005CC7B0, RET 8, mocked: zero about
// half of the time) ; n == 0 -> EAX = 0 ; else vt = [[this+0x1D]] (kept) ; r = FUN_005cce50(this, n) (direct call 0x005CD03E, thiscall RET 4, mocked) ; a2 = [this+0x1D] RE-READ ; EAX = the result of
// call [vt+0x20](a2, r) (slot 8 of the cached allocator vtable, one argument, NAKED mock: sometimes returns its entry EAX = r untouched, sometimes writes only AL, sometimes all of EAX; the entry
// EAX is logged). The mock of 0x005CCE50 also mutates memory the original reads afterwards (mode 1: [this+0x1D] redirected to a second allocator; mode 2: the first allocator's vtable pointer
// replaced): the cached vtable pointer and the re-read pointer must behave as in the original. The full EAX is compared.
// ASSUMPTION (limit): the allocator's slot 8 pops one argument (`push eax ; call [edi+0x20]`, nothing cleans up afterwards); the allocator class behind [this+0x1D] is not known statically.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cd020.cpp"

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
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl HK8(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M8A() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 0x1008
                                       call HK8
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M8B() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 0x2008
                                       call HK8
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x005CD020, 47, FUN_005cd020) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005CD020;
    lab::CallMocks cm;
    cm.mock(0x005CCE50, (void*)&MockCce50);
    cm.sites({0x005CD03E});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT vtS, vtA, vtB;
    vtS.set(2, (void*)&lab::MockZ<2, uint32_t, uint32_t>::fn);
    vtA.set(8, (void*)&M8A);
    vtB.set(8, (void*)&M8B);
    alignas(16) uint8_t self[0x40], allocA[0x20], allocB[0x20];
    g_self = self; g_allocA = allocA; g_allocB = allocB; g_vtB = vtB.slot;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(allocA, sizeof allocA);
    sc.add(allocB, sizeof allocB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, allocA, sizeof allocA);
        lab::fill(c.rng, allocB, sizeof allocB);
        lab::putp(self, 0, vtS.slot);
        lab::putp(allocA, 0, vtA.slot);
        lab::putp(allocB, 0, vtB.slot);
        lab::putp(self, 0x1D, allocA);
        g_mode = (int)c.rng.below(3);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005cd020(self, nullptr, key); });
    }
    g_self = g_allocA = g_allocB = nullptr; g_vtB = nullptr;
}
