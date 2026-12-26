// ZWaypointBeacon_ActivateBeacon -- 0x0050FF90 -- resolve the geometry reference at this+0x1E to an object; if that object has flag 0x0800001A (vf115) call 0x00404C80, else SendBeaconLocation (0x0050FFD0).
//
//   uint32_t __thiscall ZWaypointBeacon_ActivateBeacon(void* this);       // plain RET, no stack argument (caller 0x0050FF7A in ClassCommand: `mov ecx,..; call`)
//
//   a   = *(uint32_t*)(this+0x1E) ;                                       // unaligned dword
//   eng = [g_pSysInterface (0x006A8C64)] + 0x98 ;                         // pointer global read unchecked, then the engine object
//   obj = 0x00424330(eng, a) ;                                            // __thiscall (a bare `mov ecx,[ecx+4] ; jmp 0x00428470`), ONE stack argument (RET 4); the result is a full EAX (0 or [x+0x54])
//   r1  = obj.vf115(0x0800001A) ;                                         // `call [edx+0x1CC]`, edx = [obj], ONE stack argument (RET 4), ECX = obj, EAX = obj at the call
//   if (al(r1) != 0) return 0x00404C80(this) ;                            // `jmp 0x00404C80`: a bare `ret` (ECX = this, no stack argument): returns r1 untouched
//   return 0x0050FFD0(this, obj) ;                                        // `push esi ; call 0x0050FFD0` (__thiscall, RET 4), EAX = r1 at the call; its result is the EAX we return
//
// EAX AT THE RET: no dependence on the caller's EAX. Both paths return a callee's EAX untouched: (1) 0x00404C80 is a one-byte `ret`, so r1 (the vf115 result, possibly only AL written,
// possibly the entry EAX = obj unchanged) comes back as it is; (2) 0x0050FFD0 ends in `call [edx+0x120]` (a virtual call on its own this, result untouched, then `ret 4`), so it can hand
// back r1 (its entry EAX) or a partial EAX. Both slots are virtual / data dependent, so the calls go through naked thunks that load ECX, EAX (= r1 at both direct calls, = obj at the virtual
// call) and the stack arguments as the original does. The result of 0x00424330 is a full EAX (its callee 0x00428470 writes EAX on every path), no thunk.
// Global read: 0x006A8C64 (pointer, read unchecked, once). The PS2 twin (`SendBeaconLocationList` vs `SendBeaconLocation`) agrees on the shape.
// Verified in the function lab (tests/lab/ZWaypointBeacon_ActivateBeacon.cpp; leaky naked mocks). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push a0 ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- ONE stack argument; EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall F90_VCallEax1(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a0*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 8]
        mov  edx, [ecx]
        add  edx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [edx]
        ret  16
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall F90_CallThisEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a0 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall F90_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a0*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZWaypointBeacon_ActivateBeacon(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x1E);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, eng, a);
    const uint32_t r1 = F90_VCallEax1(obj, 0x1CCu, obj, 0x0800001Au);
    if ((r1 & 0xFFu) != 0u) return F90_CallThisEax0(h2::resolveCall(0x00404C80), bitsOf(self), r1);
    return F90_CallThisEax1(h2::resolveCall(0x0050FFD0), bitsOf(self), r1, obj);
}

} // namespace h2::impl
