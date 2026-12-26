// FUN_00454420 -- 0x00454420 -- free a sound-pool block: ZSoundObject::operator delete(void*) (PS2 twin 0x0028F680): forward the pointer to the pool object g_pSysInterface+0x189C (vtable slot 61).
//
//   uint32_t __cdecl FUN_00454420(void* p);        // plain RET, one stack argument that the CALLER pops (`add esp,4`); EAX = the result of the virtual call (the callee's EAX, see below)
//
//   pool = [[0x006A8C64] + 0x189C];                // g_pSysInterface: global POINTER, read unchecked (no null test)
//   return pool->vf61(p);                           // call [[pool]+0xF4]; ECX = pool; EDX = the vtable pointer; the callee pops the one argument
// Convention: ECX is loaded before use (never read), the argument is read at [esp+4] and the function ends in a plain `RET`: __cdecl. All 27 callers (FUN_004547E0, Run, FrameUpdate, StopSound,
// SelectNext, FireRound, Command ...) do `push <p> ; call 0x454420 ; add esp,4`.
// Callee arity: the virtual call is followed directly by `ret`, which only works with a balanced stack, so slot 61 pops exactly the one pushed argument (RET 4).
// EAX AT THE RET: the virtual call's EAX, untouched. The pool is a loaded pointer (any class) and a callee may return without writing EAX, in which case EAX is the value the original had at the
// call (`mov eax,[esp+4]` = p), so the call goes through a naked thunk that loads ECX, EDX and EAX like the original.
// Global read: 0x006A8C64 (pointer; read once). Verified in the function lab (tests/lab/FUN_00454420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,pool ; mov eax,eaxIn ; mov edx,[ecx] ; push p ; call [edx+0xF4]       (callee pops 4)
__declspec(naked) uint32_t __stdcall F454420_Call61(void* /*pool*/, uint32_t /*eaxIn*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0xF4]
        ret  12
    }
}
} // namespace

uint32_t __cdecl FUN_00454420(uint32_t p) {
    void* const pool = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    return F454420_Call61(pool, p, p);
}

} // namespace h2::impl
