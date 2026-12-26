// Differential test: FUN_004cd690 (0x004CD690, __thiscall, no args, plain RET) against the original code. The embedded list object lives at this+0x6B (its vtable dword at +0x6B), slots 18
// (iterator init, writes the 12-byte frame), 21 (next: 0, an element pointer, or WITHOUT writing EAX = the entry EAX = &it) and 3 (final call, entry EAX must be 0, sometimes returns it
// unchanged). Direct callee 0x004029D0 is a cdecl mock logging its argument. Naked pass-through mocks log the entry EAX (not for slot 21: it is a stack address). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cd690.cpp"

namespace {
uint32_t __cdecl H18(uint32_t eaxIn, void* self, uint32_t* it) {
    lab::rec(18, self, eaxIn);
    it[0] = 0; it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint8_t g_recs[4][16];
uint32_t __cdecl H21(uint32_t eaxIn, void* self, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    it[0]++;
    const uint32_t x = lab::ret32();
    if (x % 4 == 0 || it[0] > 12) return 0;
    if (x % 7 == 0) return eaxIn;
    return (uint32_t)(uintptr_t)&g_recs[x % 4][0];
}
uint32_t __cdecl H3(uint32_t eaxIn, void* self) {
    lab::rec(3, self, eaxIn);
    const uint32_t x = lab::ret32();
    switch (x % 3) { case 0: return eaxIn; case 1: return (eaxIn & 0xFFFFFF00u) | (x & 0xFF); default: return x; }
}
__declspec(naked) void M18() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H18
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void M21() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H21
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void M3() { __asm { push ecx
                                      push eax
                                      call H3
                                      add  esp, 8
                                      ret } }
static uint32_t __cdecl M4029D0(uint32_t a) { lab::rec(0x4029D0, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004CD690, 79, FUN_004cd690) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CD690;
    lab::MockVT vt;
    vt.set(18, (void*)&M18);
    vt.set(21, (void*)&M21);
    vt.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(&g_recs[0][0], sizeof g_recs);
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x004CD6BB});
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, &g_recs[0][0], sizeof g_recs);
        lab::putp(self, 0x6B, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cd690(self, nullptr); });
    }
}
