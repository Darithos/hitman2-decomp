// Differential test: VehicleEventTranslator_t_handleEventTranslation (0x00568190): __stdcall (src, name, args), RET 12, ECX unread; EAX = r (src->vf6's result) compared in full.
// Fixtures: src (its vtable `vtSrc` is a raw array: [6] = a NAKED pass-through mock that logs ECX, the name argument and its entry EAX (= src's vtable pointer in the original)
// and returns 0, its entry EAX (then r = vtSrc itself, whose dword 0 points at vt19) or the r block; [0] = vt19, so r->vf19 works in both cases), r block (dword 0 = vt19),
// vt19[19] = a mock that logs ECX and entry EAX and returns vec. vec = {pp, start, count} with pp -> arr (16 8-byte elements); start 0..8, count 0..8 (every element check on
// both sides of the bound). name -> nm block (16 bytes; written by the INT3 path of the first element). args: 8 dwords, each a pointer to one of the 8-byte cells of `cells`
// (the handler path uses them as element pointers). Global 0x006A8C88: 0 (INT3 path: a vectored handler logs the breakpoint and resumes after it, as in
// tests/lab/FUN_005b0620.cpp; only where the original does not store through the resulting null element: NOT for the 7-element layout with count < 7, the original's own page-0
// fault) or a mock handler (__cdecl, no argument: logs the call).
// Direct mocks (all __thiscall RET 4, logging ECX and the argument): 0x00567360, 0x005690D0, 0x00569090, 0x00569110 (returns a random dword: only handed on as ECX);
// __strcmpi 0x00619070: __cdecl mock logging both pointers, 0 for the layout the test chose (vet_mode).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/VehicleEventTranslator_t_handleEventTranslation.cpp"

namespace {
void* vet_vtSrc[32];
void* vet_vt19[32];
uint8_t* vet_r = nullptr;
uint8_t* vet_vec = nullptr;
uint32_t __cdecl vet_V6h(uint32_t eaxIn, void* self, uint32_t name) {
    lab::rec(6, self, name, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return 0u;
        case 1: return eaxIn;
        default: return (uint32_t)(uintptr_t)vet_r;
    }
}
__declspec(naked) void vet_V6() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call vet_V6h
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl vet_V19h(uint32_t eaxIn, void* self) {
    lab::rec(19, self, eaxIn);
    return (uint32_t)(uintptr_t)vet_vec;
}
__declspec(naked) void vet_V19() {
    __asm {
        push ecx
        push eax
        call vet_V19h
        add  esp, 8
        ret
    }
}
// the layout is chosen by the test (vet_mode, the same for both runs): 0 = the first compare matches, 1 = the second, 2 = neither; a mismatch returns a scripted non-zero value
uint32_t vet_mode = 0;
int __cdecl vet_Strcmpi(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t key = (uint32_t)(uintptr_t)b;
    if ((vet_mode == 0 && key == 0x00693A60u) || (vet_mode == 1 && key == 0x00693A50u)) return 0;
    return (int)(lab::ret32() | 1u);
}
void __cdecl vet_Handler() { lab::rec(0x006A8C88, nullptr); }
volatile bool vet_armed = false;
LONG CALLBACK vet_BreakVeh(EXCEPTION_POINTERS* e) {
    if (!vet_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xB3B3B3B3u, nullptr);
    e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x00568190, 788, VehicleEventTranslator_t_handleEventTranslation) {
    typedef uint32_t(__stdcall * Fn)(void*, const char*, uint32_t*);
    const Fn original = (Fn)0x00568190;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&vet_Strcmpi);
    cm.mock(0x00567360, (void*)&lab::MockU32<0x00567360, uint32_t>::fn);
    cm.mock(0x005690D0, (void*)&lab::MockU32<0x005690D0, uint32_t>::fn);
    cm.mock(0x00569090, (void*)&lab::MockU32<0x00569090, uint32_t>::fn);
    cm.mock(0x00569110, (void*)&lab::MockU32<0x00569110, uint32_t>::fn);
    cm.sites({0x005681BE, 0x00568209, 0x00568248, 0x00568286, 0x005682C5, 0x00568304, 0x00568343, 0x0056837F, 0x0056839B, 0x005683D5,
              0x005683E2, 0x005683E9, 0x00568404, 0x0056840B, 0x00568418, 0x0056841F, 0x0056842C, 0x00568433, 0x00568440, 0x00568447,
              0x00568454, 0x0056845B, 0x00568468, 0x0056846F, 0x0056847C, 0x00568483, 0x00568490, 0x00568497});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 32; ++i) { vet_vtSrc[i] = (void*)&lab::TrapSlot; vet_vt19[i] = (void*)&lab::TrapSlot; }
    vet_vtSrc[0] = vet_vt19;
    vet_vtSrc[6] = (void*)&vet_V6;
    vet_vt19[19] = (void*)&vet_V19;
    alignas(16) static uint8_t src[0x10];
    alignas(16) static uint8_t rblk[0x10];
    alignas(16) static uint8_t vec[0x10];
    alignas(16) static uint8_t pp[0x10];
    alignas(16) static uint8_t arr[0x80];
    alignas(16) static uint8_t nm[0x10];
    alignas(16) static uint8_t args[0x20];
    // 256-aligned: when every element takes the handler path, the first one is the args block itself and the byte store args[4] = 2 turns args[1]
    // into cells + 2 (low byte replaced), which must still lie inside this block
    alignas(256) static uint8_t cells[0x100];
    vet_r = rblk;
    vet_vec = vec;
    PVOID veh = AddVectoredExceptionHandler(1, vet_BreakVeh);
    vet_armed = true;
    lab::Scene sc;
    sc.add(src, sizeof src);
    sc.add(rblk, sizeof rblk);
    sc.add(vec, sizeof vec);
    sc.add(pp, sizeof pp);
    sc.add(arr, sizeof arr);
    sc.add(nm, sizeof nm);
    sc.add(args, sizeof args);
    sc.add(cells, sizeof cells);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, rblk, sizeof rblk);
        lab::fill(c.rng, vec, sizeof vec);
        lab::fill(c.rng, pp, sizeof pp);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, nm, sizeof nm);
        lab::fill(c.rng, cells, sizeof cells);
        lab::putp(src, 0, vet_vtSrc);
        lab::putp(rblk, 0, vet_vt19);
        lab::putp(vec, 0, pp);
        lab::putp(pp, 0, arr);
        lab::put32(vec, 4, c.rng.below(9));
        const uint32_t count = c.rng.below(10);
        lab::put32(vec, 8, count);
        vet_mode = c.rng.below(3);
        for (int k = 0; k < 8; ++k) lab::putp(args, 4 * k, cells + 8 * c.rng.below(8));
        sc.randomizeGlobals(c.rng);
        // null handler (INT3) only where the original does not then store through the null element: the 7-element layout with count >= 7 (no check fails) and the other two
        const bool nullOk = vet_mode != 0 || count >= 7;
        sc.setG<uint32_t>(0x006A8C88, (nullOk && c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&vet_Handler);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(src, (const char*)nm, (uint32_t*)args); },
                  [&] { return h2::impl::VehicleEventTranslator_t_handleEventTranslation(nullptr, nullptr, src, (const char*)nm, (uint32_t*)args); });
    }
    vet_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
