// ZBUTTON vtable slot 210 -- 0x004BEDC0 -- guard + tail jump to 0x00441300 with a different `this`.
//
//   uint32_t __thiscall ZBUTTON_vf210(void* this, uint32_t a1);          // RET 4; EAX: see below
//
//   sys = [0x006A8C64];                                                    // g_pSysInterface, a POINTER global (EAX), used unchecked
//   if ([sys + 0x189C] == 0) return sys;                                   // `ret 4` with EAX still = the global's value (the pointer, NOT 0)
//   ecx = [[sys + 0x98] + 0xAD8];                                          // an object of the engine
//   jmp 0x00441300                                                         // tail jump: __thiscall-looking, RET 4, EAX = the callee's EAX
//
// 0x00441300 re-reads [0x6A8C64] and [sys+0x189C] itself (`mov ecx,..` overwrites the ECX we hand over), returns 0 (`xor eax,eax; ret 4`) when that is null, otherwise tail-jumps to
// vtable slot 63 (+0xFC) of that object. It pops exactly one stack argument, so does this thunk. (Static check, tools/audit_callee_eax: 0x00441300 writes EAX on its own paths.)
// EAX at the tail jump = sys (the global's value, `mov eax,[0x6A8C64]` is the only EAX write), preserved by a naked call thunk because the callee's own tail target may return
// without writing EAX.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZBUTTON_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original callee with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZBUTTON_vf210_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZBUTTON_vf210(void* /*self*/, void* /*edx*/, uint32_t a1) {
    void* const sys = h2::gp(0x006A8C64);
    if (h2::rdp(sys, 0x189C) == nullptr) return ptrBits(sys);
    void* const engine = h2::rdp(sys, 0x98);
    void* const obj = h2::rdp(engine, 0xAD8);
    return ZBUTTON_vf210_CallEax1(h2::resolveCall(0x00441300), ptrBits(obj), ptrBits(sys), a1);
}

} // namespace h2::impl
