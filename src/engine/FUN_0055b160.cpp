// FUN_0055b160 -- 0x0055B160 -- selectlistdraw.cpp: resolve seven geometry references into pointers. this[0x26D2 / 0x26D6 / 0x26DA / 0x26DE / 0x26E2 / 0x26E6 / 0x26EA] =
// 0x00424330(a1 .. a7) (GeomRefToPtr, thiscall on [g_pSysInterface+0x98], ONE argument, RET 4), in the original's order.
//
//   uint32_t __thiscall FUN_0055b160(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1C
//   EAX AT THE RET: the seventh call's result (full EAX).
//
// EAX / callee-EAX: every call result is stored and the last one returned; 0x00424330 (a `mov ecx,[ecx+4] ; jmp` chain into 0x00428470 / 0x00428400) is not proven to write EAX on every path, so
// each call goes through the naked preload helper _CallRef which enters it with the EAX the ORIGINAL has at that call: a1 (call 1: `mov eax,[esp+4]`), the system-interface pointer (calls 2 and 5:
// `mov eax,[0x006A8C64]`), the previous call's result (calls 3 and 6: EAX is untouched between the store and the next call), a4 / a7 (calls 4 and 7: `mov eax,[esp+..]`). The lab mock is a naked
// pass-through that returns its entry EAX sometimes, so a missing preload fails the test. Global g_pSysInterface (0x006A8C64) is re-read for every call, as in the original (calls 2 and 5 keep
// the register: one read each); ECX = [sys+0x98] loaded fresh each time. No `this` method call, no virtual call, EDX is not involved. Receiver families: none (direct calls only).
// Verified in the function lab (tests/lab/FUN_0055b160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_0055b160_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(ecx, eaxIn, arg, addr): calls the (lab-resolvable) thiscall at addr with ECX = ecx, EAX = eaxIn at the entry and ONE stack argument; returns whatever EAX the callee leaves.
__declspec(naked) uint32_t __stdcall FUN_0055b160_CallRef(void* /*ecx*/, uint32_t /*eaxIn*/, uint32_t /*arg*/, uintptr_t /*addr*/) {
    __asm {
        push dword ptr [esp + 16]
        call FUN_0055b160_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
inline void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall FUN_0055b160(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    uint32_t r;
    r = FUN_0055b160_CallRef(engine(), a1, a1, 0x00424330);
    h2::wr<uint32_t>(self, 0x26D2, r);
    void* const sys = h2::gp(0x006A8C64);                      // call 2: EAX = the pointer, ECX = [EAX+0x98]
    r = FUN_0055b160_CallRef(h2::rdp(sys, 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)), a2, 0x00424330);
    h2::wr<uint32_t>(self, 0x26D6, r);
    r = FUN_0055b160_CallRef(engine(), r, a3, 0x00424330);                       // EAX still holds call 2's result
    h2::wr<uint32_t>(self, 0x26DA, r);
    r = FUN_0055b160_CallRef(engine(), a4, a4, 0x00424330);
    h2::wr<uint32_t>(self, 0x26DE, r);
    void* const sys2 = h2::gp(0x006A8C64);                     // call 5: EAX = the pointer
    r = FUN_0055b160_CallRef(h2::rdp(sys2, 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys2)), a5, 0x00424330);
    h2::wr<uint32_t>(self, 0x26E2, r);
    r = FUN_0055b160_CallRef(engine(), r, a6, 0x00424330);                       // EAX still holds call 5's result
    h2::wr<uint32_t>(self, 0x26E6, r);
    r = FUN_0055b160_CallRef(engine(), a7, a7, 0x00424330);
    h2::wr<uint32_t>(self, 0x26EA, r);
    return r;
}

} // namespace h2::impl
