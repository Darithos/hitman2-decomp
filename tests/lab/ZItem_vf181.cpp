// Differential test: ZItem_vf181 (0x00474140) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h, +0x98 = the helper object passed to 0x00424330).
// Direct calls mocked (callmock.h): 0x00424330 (helper, ref; RET 4) -> the object block `ob` (its slot 185 is mocked); 0x00473F60 (this, 0; RET 4) -> the block `rb` (the original's modify target);
//   0x0048A960 / 0x0048A970 (ECX = rb, NO stack argument, plain RET): NAKED pass-through mocks that do what the real code does (clear / set bit 0 of [rb+0x84]) and DO NOT TOUCH EAX
//   (the callee-EAX rule: the original returns its own EAX at the call, (rb & 0xFFFFFF00) | (flag & 0xFF); the log records whether the entry EAX had that value).
// Virtual: ob slot 185 (0x2E4, no argument, plain RET): NAKED, EAX pass-through (a leaky callee) in 1/4 of the cases, 0 in 1/4, only AL changed in 1/4, random otherwise; it logs whether its entry
//   EAX equalled `ob` (the original's EAX at the call).
// EAX compared in full. Post-state: this block, `rb` (the bit changes), the global itself.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf181.cpp"

namespace {
uint8_t* g_ob = nullptr;
uint8_t* g_rb = nullptr;
uint32_t g_flag = 0;

uint32_t __fastcall M424330(void* self, void*, uint32_t ref) { lab::rec(0x00424330, self, ref); return (uint32_t)(uintptr_t)g_ob; }
uint32_t __fastcall M473F60(void* self, void*, uint32_t z) { lab::rec(0x00473F60, self, z); return (uint32_t)(uintptr_t)g_rb; }
uint32_t __cdecl H185(void* self, uint32_t eaxIn) {
    lab::rec(185, self, eaxIn == (uint32_t)(uintptr_t)self ? 1u : 0u);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M185() {                                                    // __thiscall, no stack args, plain RET, EAX pass-through
    __asm {
        push eax
        push ecx
        call H185
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H960(void* self, uint32_t eaxIn) {
    lab::rec(0x0048A960, self, eaxIn == ((((uint32_t)(uintptr_t)g_rb) & 0xFFFFFF00u) | (g_flag & 0xFFu)) ? 1u : 0u);
    lab::put32(self, 0x84, lab::get32(self, 0x84) & 0xFFFFFFFEu);
    return eaxIn;
}
uint32_t __cdecl H970(void* self, uint32_t eaxIn) {
    lab::rec(0x0048A970, self, eaxIn == ((((uint32_t)(uintptr_t)g_rb) & 0xFFFFFF00u) | (g_flag & 0xFFu)) ? 1u : 0u);
    lab::put32(self, 0x84, lab::get32(self, 0x84) | 1u);
    return eaxIn;
}
__declspec(naked) void M960() { __asm { push eax
                                        push ecx
                                        call H960
                                        add  esp, 8
                                        ret } }
__declspec(naked) void M970() { __asm { push eax
                                        push ecx
                                        call H970
                                        add  esp, 8
                                        ret } }
} // namespace

LAB_TEST(0x00474140, 78, ZItem_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00474140;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00473F60, (void*)&M473F60);
    cm.mock(0x0048A960, (void*)&M960);
    cm.mock(0x0048A970, (void*)&M970);
    cm.sites({0x00474156, 0x0047416D, 0x0047417C, 0x00474185});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t ob[0x20], rb[0x100];
    lab::MockVT ovt;
    ovt.set(185, (void*)&M185);
    g_ob = ob; g_rb = rb;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rb, sizeof rb);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ob, sizeof ob);
        lab::fill(c.rng, rb, sizeof rb);
        sys.fill(c.rng);
        lab::putp(ob, 0, ovt.slot);
        if (c.rng.below(6) == 0) lab::put32(self, 0x60, 0);                                // no reference: EAX = 0
        g_flag = (c.rng.below(3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();        // low byte 0 in a third of the cases (the upper bits are ignored by the test)
        const uint32_t fl = g_flag;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, fl); }, [&] { return h2::impl::ZItem_vf181(self, nullptr, fl); });
    }
}
