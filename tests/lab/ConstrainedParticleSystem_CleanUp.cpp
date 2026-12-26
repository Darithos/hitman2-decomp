// Differential test: ConstrainedParticleSystem_CleanUp (0x004DF8B0) against the original code. Direct callees mocked (tests/lab/callmock.h):
//   0x004DFA10  cdecl alloc(size): logs the size; returns block k (k = 0,1,2: one new block per array, so every clone has room for 6 elements + margin), or NULL when size == 0 (about half the
//               time: the only NULL the original survives, its copy then writes 0 bytes)
//   0x004DEF20  thiscall ctor (array 1, 0x34-byte elements) and 0x004DF140 thiscall ctor (arrays 2/3, 12-byte elements): NAKED mocks that preserve ECX and EDX like the real callees (the
//               original keeps ECX/EDX alive across the 0x004DF140 calls), log the element pointer, scribble over the whole element (0x34 / 12 bytes) and sometimes CHANGE a count field of
//               the object (0..6), so the re-read of the counts before each copy is tested (the loop counters keep the first value)
//   0x004029D0  cdecl free(ptr): naked pass-through returning its ENTRY EAX half the time (the original's EAX at the call is the previous call's result, the first one the old1 pointer), else random.
// EAX = the result of the third free call, compared in full. Counts: 0 (also with the NULL allocator result), 1..6, and 0xC0000000 (negative, size wraps to 0: the signed `jl` skips the loop).
// Not driven: a NULL allocator result with a non-zero size (the original writes to page 0), counts that would make a loop run for millions of calls.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_CleanUp.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_new[3] = {};
int g_k = 0;

uint32_t __cdecl MAlloc(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    const uint32_t r = lab::ret32();
    uint8_t* p = g_new[g_k < 3 ? g_k : 2];
    ++g_k;
    if (size == 0 && (r & 1)) return 0;
    return (uint32_t)(uintptr_t)p;
}
void __cdecl HCtor(uint32_t slot, uint8_t* p, uint32_t size) {
    lab::rec(slot, p);
    for (uint32_t i = 0; i < size; i += 4) lab::put32(p, i, lab::ret32());
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) {
        const uint32_t which = slot == 0x004DEF20 ? 0x28u : ((r & 8) ? 0x2Cu : 0x30u);
        lab::put32(g_self, which, (r >> 8) % 7);
    }
}
void __cdecl H4DEF20(uint8_t* p) { HCtor(0x004DEF20, p, 0x34); }
void __cdecl H4DF140(uint8_t* p) { HCtor(0x004DF140, p, 12); }
__declspec(naked) void M4DEF20() { __asm { push ecx
                                           push edx
                                           push ecx
                                           call H4DEF20
                                           add  esp, 4
                                           pop  edx
                                           pop  ecx
                                           mov  eax, ecx
                                           ret } }
__declspec(naked) void M4DF140() { __asm { push ecx
                                           push edx
                                           push ecx
                                           call H4DF140
                                           add  esp, 4
                                           pop  edx
                                           pop  ecx
                                           mov  eax, ecx
                                           ret } }
uint32_t __cdecl H4029D0(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M4029D0() {            // cdecl, ONE stack argument; EAX at entry is passed on
    __asm {
        push eax
        push dword ptr [esp + 8]
        call H4029D0
        add  esp, 8
        ret
    }
}
uint32_t PickCount(lab::Rng& r) {
    switch (r.below(10)) {
        case 0: return 0;
        case 1: return 1;
        case 2: return 0xC0000000u;
        default: return r.below(7);
    }
}
} // namespace

LAB_TEST(0x004DF8B0, 349, ConstrainedParticleSystem_CleanUp) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004DF8B0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x004DEF20, (void*)&M4DEF20);
    cm.mock(0x004DF140, (void*)&M4DF140);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x004DF8DE, 0x004DF902, 0x004DF947, 0x004DF960, 0x004DF998, 0x004DF9B0, 0x004DF9E2, 0x004DF9EC, 0x004DF9F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], old1[0x180], old2[0x80], old3[0x80], new1[0x180], new2[0x80], new3[0x80];
    g_self = self;
    g_new[0] = new1; g_new[1] = new2; g_new[2] = new3;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(old1, sizeof old1); sc.add(old2, sizeof old2); sc.add(old3, sizeof old3);
    sc.add(new1, sizeof new1); sc.add(new2, sizeof new2); sc.add(new3, sizeof new3);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, old1, sizeof old1); lab::fill(c.rng, old2, sizeof old2); lab::fill(c.rng, old3, sizeof old3);
        lab::fill(c.rng, new1, sizeof new1); lab::fill(c.rng, new2, sizeof new2); lab::fill(c.rng, new3, sizeof new3);
        lab::putp(self, 0x0F, old1);
        lab::putp(self, 0x13, old2);
        lab::putp(self, 0x17, old3);
        lab::put32(self, 0x28, PickCount(c.rng));
        lab::put32(self, 0x2C, PickCount(c.rng));
        lab::put32(self, 0x30, PickCount(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { g_k = 0; return original(self); }, [&] { g_k = 0; return h2::impl::ConstrainedParticleSystem_CleanUp(self, nullptr); });
    }
}
