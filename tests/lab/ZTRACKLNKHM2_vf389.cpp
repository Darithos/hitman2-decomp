// Differential test: ZTRACKLNKHM2_vf389 (0x0050A630): flag byte +0x7A3 (bit 7 clear -> 0; bit 0 set -> dword +0x79F); obj = this.vf309(); p = obj.vf177(); two __strcmpi calls on the string at p+4
// (default 0x00684A94 when null) against 0x0068E118 / 0x0068E110 select dword +0x78B / +0x793; everything else tail-calls (E9 site 0x0050A6B7) 0x0046A050(this). EAX compared in all 32 bits.
//  * slot 309 of this (no args): NAKED EAX pass-through mock; returns null, a pool object, or its ENTRY EAX unchanged (= this's vtable pointer in the original: `mov eax,[edi]`). To make that
//    last case survivable the "vtable" array is itself usable as an object (its dword 0 points at the vtable of the pool objects). A partial-AL result would be dereferenced as garbage by the
//    original too, so it is not scripted.
//  * slot 177 of the object (no args): NAKED EAX pass-through; returns its ENTRY EAX unchanged (= obj, original: `mov ecx,eax` after `mov edx,[eax]`) or a pool object (never null: dereferenced unchecked).
//  * 0x00619070 __strcmpi (__cdecl, 2 args, result only tested): logs both pointers; returns 0 / non-zero; sometimes rewrites the +4 field of every pool object (the original re-reads [esi+4]
//    for the second call).
//  * 0x0046A050 (tail target, no stack args): MockU32.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf389.cpp"

namespace {
lab::MockVT g_vt2;                                  // vtable of the pool objects (slot 177)
alignas(16) uint8_t g_pool[4][0x20];
alignas(16) uint8_t g_str[3][8];
void* g_V = nullptr;                                // the "vtable" array of `this`, which doubles as an object

uint32_t pickPool() { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_pool[lab::ret32() % 4])); }

uint32_t __cdecl M309_H(void* self, uint32_t eaxIn, const uint32_t*) {
    lab::rec(309, self);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return pickPool();
    }
}
uint32_t __cdecl M177_H(void* self, uint32_t eaxIn, const uint32_t*) {
    lab::rec(177, self);
    return (lab::ret32() & 1) ? eaxIn : pickPool();
}
uint32_t strAt(uint32_t r) {
    r %= 4;
    return r == 3 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_str[r]));
}
uint32_t pickStr() { return strAt(lab::ret32()); }
int __cdecl Mstrcmpi(const char* s1, const char* s2) {
    lab::rec(0x00619070, nullptr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s1)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s2)));
    if (lab::ret32() & 1)
        for (int i = 0; i < 4; ++i) lab::put32(g_pool[i], 4, pickStr());
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0 : static_cast<int>(r | 1u);
}
} // namespace
#define EAX_NAKED0(NAME)                                                                                                                \
    namespace {                                                                                                                         \
    __declspec(naked) void NAME() {                                                                                                     \
        __asm lea edx, [esp + 4]                                                                                                        \
        __asm push edx                                                                                                                  \
        __asm push eax                                                                                                                  \
        __asm push ecx                                                                                                                  \
        __asm call NAME##_H                                                                                                             \
        __asm add esp, 12                                                                                                               \
        __asm ret                                                                                                                       \
    }                                                                                                                                   \
    }
EAX_NAKED0(M309)
EAX_NAKED0(M177)

LAB_TEST(0x0050A630, 145, ZTRACKLNKHM2_vf389) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050A630;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&Mstrcmpi);
    cm.mock(0x0046A050, (void*)&lab::MockU32<0x0046A050>::fn);
    cm.sites({0x0050A677, 0x0050A69E, 0x0050A6B7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(309, (void*)&M309);
    vt.slot[0] = g_vt2.slot;                                        // vt.slot used as an object: its vtable is g_vt2
    g_vt2.set(177, (void*)&M177);
    g_V = vt.slot;
    alignas(16) uint8_t self[0x7C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4; ++i) sc.add(g_pool[i], sizeof g_pool[i]);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        for (int j = 0; j < 4; ++j) {
            lab::fill(c.rng, g_pool[j], sizeof g_pool[j]);
            lab::putp(g_pool[j], 0, g_vt2.slot);
            lab::put32(g_pool[j], 4, 0);
        }
        for (int j = 0; j < 4; ++j) lab::put32(g_pool[j], 4, strAt(c.rng.u32()));
        const uint32_t k = c.rng.below(8);
        uint8_t f = static_cast<uint8_t>(c.rng.u32());
        if (k < 2) f &= 0x7F;                                       // bit 7 clear: return 0
        else if (k < 4) f |= 0x81;                                  // bit 7 and bit 0: dword +0x79F
        else f = static_cast<uint8_t>((f | 0x80) & ~1u);            // bit 7 set, bit 0 clear: the vcall path
        self[0x7A3] = f;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf389(self, nullptr); });
    }
    g_V = nullptr;
}
