// Differential test: ZLNKOBJ_vf128 (0x0047E470) against the original code. g_pSysInterface (sysif.h) -> [+0x18A0] = X, [X+0x18] = Y; the slot-34 methods of Y and X are NAKED mocks
// that return their entry EAX unchanged / a partial AL write / a scripted value; the first one sometimes re-points [sys+0x18A0] at another object X2 (the second call must go through the
// RE-READ pointer). The allocator 0x004DFA10 (cdecl) returns a heap block and sometimes changes [this+0x20] (the fill count is read AFTER the allocator); 0x00613880 (stdcall) returns a random
// full EAX and sometimes swaps [this] (vtable) - the vtable is read after it. The slot-170 mock may swap [this] again: slot 154 must still go through the vtable read once. Slots 170 / 154 are naked
// pass-throughs (the full EAX of slot 154 is compared; slot 170's EAX is pushed as slot 154's second argument). Counts 0, 1, many. The rep stosd fill is checked byte-exact (guard bytes after the heap block).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf128.cpp"

namespace {
uint8_t* g_self;
uint8_t* g_sys;
void* g_x2;
void* g_vtS2;
void* g_heap;
int g_flags;

uint32_t passResult(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
// small result (0..7) for the count: entry EAX is small in the test
uint32_t smallResult(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 7u);
        default: return (r >> 8) & 7u;
    }
}
uint32_t __cdecl H34Y(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(34, ecxv, a[0]);
    if (g_flags & 1) lab::put32(g_sys, 0x18A0, (uint32_t)(uintptr_t)g_x2);
    return smallResult(eaxIn);
}
uint32_t __cdecl H34X(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(0x134, ecxv, a[0]); return passResult(eaxIn); }
uint32_t __cdecl H34X2(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(0x234, ecxv, a[0]); return passResult(eaxIn); }
uint32_t __cdecl H170(void* ecxv, uint32_t eaxIn, const uint32_t*) {
    lab::rec(170, ecxv);
    if (g_flags & 2) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_vtS2);
    return passResult(eaxIn);
}
uint32_t __cdecl H154(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(154, ecxv, a[0], a[1]); return passResult(eaxIn); }
uint32_t __cdecl H170b(void* ecxv, uint32_t eaxIn, const uint32_t*) { lab::rec(0x1AA, ecxv); return passResult(eaxIn); }
uint32_t __cdecl H154b(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(0x19A, ecxv, a[0], a[1]); return passResult(eaxIn); }

#define NAKED_MOCK(NAME, HANDLER, RETN)       \
    __declspec(naked) void NAME() {           \
        __asm lea edx, [esp + 4]              \
        __asm push edx                        \
        __asm push eax                        \
        __asm push ecx                        \
        __asm call HANDLER                    \
        __asm add esp, 12                     \
        __asm ret RETN                        \
    }
NAKED_MOCK(M34Y, H34Y, 4)
NAKED_MOCK(M34X, H34X, 4)
NAKED_MOCK(M34X2, H34X2, 4)
NAKED_MOCK(M170, H170, 0)
NAKED_MOCK(M154, H154, 8)
NAKED_MOCK(M170b, H170b, 0)
NAKED_MOCK(M154b, H154b, 8)

uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x4DFA10, nullptr, size);
    if (g_flags & 4) lab::put32(g_self, 0x20, lab::ret32() % 13u);               // the count changes while allocating (<= 12 entries, the heap block holds 12)
    return (uint32_t)(uintptr_t)g_heap;
}
uint32_t __stdcall M613880(void* arg) {
    lab::rec(0x613880, nullptr, arg);
    if (g_flags & 8) lab::put32(g_self, 0, (uint32_t)(uintptr_t)g_vtS2);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047E470, 145, ZLNKOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047E470;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x00613880, (void*)&M613880);
    cm.sites({0x0047E4B8, 0x0047E4E2});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x100], obj2[0x100], X[0x40], X2[0x40], Y[0x40], heap[0x200];
    lab::MockVT vtS, vtS2, vtX, vtX2, vtY;
    vtS.set(170, (void*)&M170);      vtS.set(154, (void*)&M154);
    vtS2.set(170, (void*)&M170b);    vtS2.set(154, (void*)&M154b);
    vtY.set(34, (void*)&M34Y);
    vtX.set(34, (void*)&M34X);
    vtX2.set(34, (void*)&M34X2);
    g_self = self; g_x2 = X2; g_vtS2 = vtS2.slot; g_heap = heap;

    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(obj2, sizeof obj2);
    sc.add(X, sizeof X); sc.add(X2, sizeof X2); sc.add(Y, sizeof Y); sc.add(heap, sizeof heap);
    sys.declare(sc);
    g_sys = sys.blk;
    static const uint32_t counts[] = {0, 1, 2, 3, 5, 7, 9, 12};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, obj2, sizeof obj2);
        lab::fill(c.rng, X, sizeof X); lab::fill(c.rng, X2, sizeof X2); lab::fill(c.rng, Y, sizeof Y);
        lab::fill(c.rng, heap, sizeof heap);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(self, 8, obj2);
        lab::put32(obj2, 0x68, counts[c.rng.below(8)]);
        lab::putp(X, 0, vtX.slot); lab::putp(X, 0x18, Y);
        lab::putp(X2, 0, vtX2.slot); lab::putp(X2, 0x18, Y);
        lab::putp(Y, 0, vtY.slot);
        lab::putp(sys.blk, 0x18A0, X);
        g_flags = (int)(c.rng.u32() & 15u);
        if (c.rng.below(3) == 0) g_flags &= ~4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf128(self, nullptr); });
    }
}
