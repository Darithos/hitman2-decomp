// Differential test: ZLNKWHANDS_vf276 (0x00482BA0) against the original code. Everything it calls is virtual (no direct call):
//   * slot 239 on `this` (AL tested; the mock returns AL = 0 / non-zero with random bits 8..31 and a per-iteration bias so deep paths are reached),
//   * slots 308 / 309 on `this` (object pointer or null), 271 (RET 8), 115 on the argument (AL), and slot 177 / 187 / 185 on loaded objects whose results the original USES:
//     those three are NAKED PASS-THROUGH mocks that return their entry EAX (the original's EAX at the call: the receiver pointer or the vtable pointer) half of the time, so a missing
//     EAX preload in the reimplementation shows up. Slot 185 sometimes swaps the receiver's vtable pointer for an alternative table (tag 0x1000 in the log) so the original's
//     re-read of [edi] before the second 0x2C4 call is compared.
//   * the global handler [0x006A8C88] (naked logging mock, or null: INT3 resumed by a vectored handler), reached only when [[arg+8]+0x3C] has bit 0x200000.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf276.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t ecx, uint32_t edx, uint32_t eaxIn) {
    lab::rec(0x00006A88u, (const void*)(uintptr_t)ecx, edx, eaxIn);
    return lab::ret32();
}
__declspec(naked) void HandlerMock() {
    __asm {
        push eax
        push edx
        push ecx
        call HHandler
        add  esp, 12
        ret
    }
}

// Same thunk for the original and for ours: ECX = self, EDX = edx, one stack argument popped by the callee.
__declspec(naked) uint32_t __stdcall CallFn(uintptr_t fn, void* self, uint32_t edx, void* a) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 16]
        call eax
        ret  16
    }
}

lab::MockVT g_vt, g_vtAlt, g_vtArg;
alignas(16) uint8_t g_objs[3][0x40];
uint32_t g_p239 = 128;           // probability (of 256) that vf239 reports true
bool g_swapVt = false;

uint32_t __fastcall Mock239(void* self, void*, uint32_t k) {
    lab::rec(239, self, k);
    const uint32_t hi = lab::ret32() & 0xFFFFFF00u;
    const bool b = (lab::ret32() & 0xFF) < g_p239;
    const uint32_t al = b ? ((lab::ret32() & 0xFF) | 1u) : 0u;
    return hi | al;
}
// Slot 177 / 187 / 185 on the loaded objects. The entry EAX is classified in the log (1: the receiver pointer, 2: the receiver's vtable pointer, 3: anything else) so a wrong preload
// shows up even when the result is not used as a value. Results: slot 177 -> an object pointer (the entry EAX only when it is the receiver itself: the vtable pointer is not an object),
// 187 / 185 -> an int (the entry EAX, 0, 1, 2 or random); slot 185 may swap the receiver's vtable.
uint32_t __cdecl LogPass(uint32_t slot, void* self, uint32_t eaxIn) {
    const uint32_t cls = eaxIn == (uint32_t)(uintptr_t)self ? 1u : eaxIn == lab::get32(self, 0) ? 2u : 3u;
    lab::rec(slot, self, cls);
    const uint32_t r = lab::ret32();
    if ((slot & 0xFFF) == 177) return ((r & 1) && cls == 1) ? eaxIn : (uint32_t)(uintptr_t)g_objs[(r >> 1) % 3];
    if ((slot & 0xFFF) == 185 && g_swapVt && (slot & 0x1000) == 0 && ((r >> 8) & 3) == 0) lab::putp(self, 0, g_vtAlt.slot);
    if (r & 1) return eaxIn;
    switch ((r >> 1) & 7) {
        case 0: case 1: return 0;
        case 2: case 3: return 1;
        case 4: case 5: return 2;
        default: return lab::ret32();
    }
}
#define PASS(NAME, SLOT) __declspec(naked) void NAME() { __asm { push eax } __asm { push ecx } __asm { push SLOT } __asm { call LogPass } __asm { add esp, 12 } __asm { ret } }
PASS(Pass177, 177)
PASS(Pass187, 187)
PASS(Pass185, 185)
PASS(Pass177a, 0x1000 + 177)
PASS(Pass187a, 0x1000 + 187)
PASS(Pass185a, 0x1000 + 185)
} // namespace

LAB_TEST(0x00482BA0, 416, ZLNKWHANDS_vf276) {
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    g_vt.set(239, (void*)&Mock239);
    g_vt.set(308, (void*)&lab::MockPtr<308>::fn);
    g_vt.set(309, (void*)&lab::MockPtr<309>::fn);
    g_vt.set(271, (void*)&lab::MockU32<271, uint32_t, uint32_t>::fn);
    g_vt.set(177, (void*)&Pass177);  g_vt.set(187, (void*)&Pass187);  g_vt.set(185, (void*)&Pass185);
    g_vtArg.set(177, (void*)&lab::MockU32<177>::fn);  g_vtArg.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    g_vtAlt.set(177, (void*)&Pass177a);  g_vtAlt.set(187, (void*)&Pass187a);  g_vtAlt.set(185, (void*)&Pass185a);
    g_vtAlt.set(239, (void*)&Mock239);  g_vtAlt.set(308, (void*)&lab::MockPtr<308>::fn);  g_vtAlt.set(309, (void*)&lab::MockPtr<309>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t a8[0x80];
    lab::g_retPtrs = {g_objs[0], g_objs[1], g_objs[2], nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(a8, sizeof a8);
    sc.add(g_objs, sizeof g_objs);
    sc.global(0x006A8C88);
    static const uint32_t kBias[] = {8, 40, 96, 128, 176, 224, 250};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, a8, sizeof a8);
        lab::fill(c.rng, g_objs, sizeof g_objs);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, g_vt.slot);
        lab::putp(arg, 0, g_vtArg.slot);
        lab::putp(arg, 8, a8);
        for (auto& o : g_objs) lab::putp(o, 0, g_vt.slot);
        uint32_t f = c.rng.u32();
        switch (c.rng.below(3)) { case 0: f |= 0x200000u; break; case 1: f &= ~0x200000u; break; default: f = 0x200000u; break; }
        lab::put32(a8, 0x3C, f);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        g_p239 = kBias[c.rng.below(7)];
        g_swapVt = c.rng.below(2) != 0;
        const uint32_t edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return CallFn(0x00482BA0, self, edx, arg); },
                  [&] { return CallFn((uintptr_t)&h2::impl::ZLNKWHANDS_vf276, self, edx, arg); });
    }
    RemoveVectoredExceptionHandler(veh);
}
