// Differential test: ZBaseGeom_GetTreeGroup (0x005BDA60), __thiscall, no stack argument, plain RET. Chain: this+0x54 -> A (+0xC -> B, flags dword at B+0x23, unaligned), this+0x50 -> C (+0x54 -> D1).
// Geometry objects D1..D3 share a mock vtable: slot 115 (RET 4, one argument) = MockBool (AL = 0/1, junk above), slot 9 (plain RET, no argument) = naked mock that logs ECX / the entry EAX
// and returns the next object from g_retPtrs (or null).
//   LIMIT: the slot-9 mock never returns its entry EAX (the original would loop on a vtable pointer as an object then: not drivable); the real slot targets are not run.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_GetTreeGroup.cpp"

namespace {
uint32_t __cdecl H9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv, eaxIn);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void M9() {
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005BDA60, 88, ZBaseGeom_GetTreeGroup) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDA60;
    lab::MockVT mvt;
    mvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    mvt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x80], A[0x40], B[0x80], C[0x80], D1[0x20], D2[0x20], D3[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    sc.add(C, sizeof C);
    sc.add(D1, sizeof D1);
    sc.add(D2, sizeof D2);
    sc.add(D3, sizeof D3);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        lab::fill(c.rng, C, sizeof C);
        lab::fill(c.rng, D1, sizeof D1);
        lab::fill(c.rng, D2, sizeof D2);
        lab::fill(c.rng, D3, sizeof D3);
        lab::putp(D1, 0, mvt.slot);
        lab::putp(D2, 0, mvt.slot);
        lab::putp(D3, 0, mvt.slot);
        const uint32_t r = c.rng.u32();
        lab::putp(self, 0x54, (r & 1) ? nullptr : (void*)A);
        lab::putp(A, 0xC, B);
        const uint32_t flags = (r & 2) ? 0x100000u : 0u;
        memcpy(B + 0x23, &flags, 4);
        lab::putp(self, 0x50, (r & 4) ? nullptr : (void*)C);
        lab::putp(C, 0x54, (r & 8) ? nullptr : (void*)D1);
        lab::g_retPtrs.clear();
        lab::g_retPtrs.push_back(D2);
        lab::g_retPtrs.push_back(D3);
        lab::g_retPtrs.push_back(nullptr);
        lab::putp(A, 0, mvt.slot);   // A is itself a geometry when its flag word has 0x100000
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBaseGeom_GetTreeGroup(self, nullptr); });
    }
}
