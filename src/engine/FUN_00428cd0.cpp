// FUN_00428cd0 -- 0x00428CD0 (36 bytes) -- geombuffer (guess from the tracked row before it): callback (its address is pushed at 0x00428B81 to a virtual
// method of the object in the global 0x006A8C58): lazily fill a cached dword at this + [this+0x5A] - 4 from slot 50 (+0xC8) of that global object.
//
//   uint32_t __thiscall FUN_00428cd0(void* this);                  // plain RET, no stack argument; ECX read first (`mov eax,ecx`)
//
//   slot = this + [this+0x5A] - 4 ;
//   if (*slot == 0) *slot = g_6A8C58->vf50(this) ;     // `mov ecx,[0x6A8C58] ; mov edx,[ecx] ; push eax ; call [edx+0xC8]`, EAX = this and EDX = the vtable at the call
//   return *slot ;                                       // re-read (`mov eax,[esi]`)
// EAX AT THE RET: the re-read dword. Callee-EAX rule: the stored value is the vf50 result; a virtual callee that returns without writing EAX hands back the
// EAX at the call (this), so the call goes through a naked thunk that enters with ECX = the global object, EAX = this, EDX = its vtable, like the original.
// Pop count of slot 50 (receiver class unknown: the object in the global 0x006A8C58): 4, from the frame: after the call only `mov [esi],eax ; mov eax,[esi] ;
// pop esi ; ret` follow, and `pop esi` restores the saved ESI only if the call popped its one pushed dword (rule (az)).
// Global 0x006A8C58 read once per call (an unchecked object pointer, only on the *slot == 0 path).
// Verified in the function lab (tests/lab/FUN_00428cd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push eax ; call [edx+0xC8]   with ECX = obj, EAX = self (the original's EAX at the call)
__declspec(naked) uint32_t __stdcall F428CD0_Call50(void* /*obj*/, void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0xC8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00428cd0(void* self, void* /*edx*/) {
    void* const slot = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + h2::rd<uint32_t>(self, 0x5A) - 4u);
    if (h2::rd<uint32_t>(slot, 0) == 0u) {
        void* const obj = h2::gp(0x006A8C58);
        h2::wr<uint32_t>(slot, 0, F428CD0_Call50(obj, self));
    }
    return h2::rd<uint32_t>(slot, 0);
}

} // namespace h2::impl
