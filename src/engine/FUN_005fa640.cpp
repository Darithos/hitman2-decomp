// FUN_005fa640 -- 0x005FA640 -- vtable slot 20 (0x006616A8) of the class with vtable 0x00661658 (also 0x006616D0, 0x00661C08, 0x00661DA8, 0x00661F58): "is the current value inside my window":
// run a function through a global function pointer, ask vf13 for a value, test  n1*n0 <= value < n1*(n0+1).
//
//   uint32_t __thiscall FUN_005fa640(void* this);                    // plain RET, no stack argument (vtable-only); EAX = (r2 & 0xFFFFFF00) | b, b = 0 or 1
//
//   fn = [[0x006643D4]] ;                // 0x006643D4 (.rdata) holds the ADDRESS of the global 0x006A8C88; the original reads that global once
//   if (fn) r1 = fn();                   // `call eax`, ECX = this, no stack argument, EAX = fn at the call; the result is only passed on as the EAX of the next call
//   else    INT3 ;                       // null function pointer: a breakpoint (crashes the game without a debugger), then execution goes on with EAX = 0
//   r2 = this->vf13();                   // call [vt+0x34], no stack argument (slot targets are plain RET), ECX = this, EDX = vtable, EAX at the call = r1
//   n0 = [this+0x4099] ; n1 = [this+0x4095] ;       // re-read after the call
//   b = (int)r2 >= (int)(n1*n0) && (int)r2 < (int)((n0+1)*n1)      // two signed 32-bit IMULs (low half), signed compares
//   return (r2 & 0xFFFFFF00) | b ;       // `mov al,1` / `xor al,al` write only AL
//
// EAX AT THE RET (R1, callee-EAX): bits 8..31 are those of r2, the vf13 result; some slot targets leave EAX untouched (0x005F1B40 is a tail `jmp [vt+4]` into any class), and the function
// pointer's callee is unknown, so BOTH calls go through naked thunks that load ECX/EAX/EDX like the original. Global: 0x006A8C88 (read, a code pointer; declared in the lab test).
// Verified in the function lab (tests/lab/FUN_005fa640.cpp: naked EAX pass-through mocks; the INT3 path is driven with a vectored handler that resumes after the breakpoint). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](this) ; mov eax,[esp+8](fn) ; call eax      (EAX = the function pointer at the call, ECX = this)
__declspec(naked) uint32_t __stdcall F640_CallFn(void* /*self*/, uint32_t /*fn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call eax
        ret  8
    }
}
// mov ecx,[esp+4](this) ; mov eax,[esp+8](r1) ; mov edx,[ecx] ; call [edx+0x34]      (EAX = r1 at the call)
__declspec(naked) uint32_t __stdcall F640_Call13(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x34]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fa640(void* self, void* /*edx*/) {
    const uint32_t fn = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
    uint32_t r1 = 0u;
    if (fn) r1 = F640_CallFn(self, fn);
    else __debugbreak();                                    // INT3, then on with EAX = 0 (the loaded null)
    const uint32_t r2 = F640_Call13(self, r1);
    const uint32_t n0 = h2::rd<uint32_t>(self, 0x4099);
    const uint32_t n1 = h2::rd<uint32_t>(self, 0x4095);
    const int32_t lo = static_cast<int32_t>(n1 * n0);
    const int32_t hi = static_cast<int32_t>((n0 + 1u) * n1);
    const bool in = !(static_cast<int32_t>(r2) < lo) && static_cast<int32_t>(r2) < hi;
    return (r2 & 0xFFFFFF00u) | (in ? 1u : 0u);
}

} // namespace h2::impl
