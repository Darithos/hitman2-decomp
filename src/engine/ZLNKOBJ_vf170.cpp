// ZLNKOBJ vtable slot 170 -- 0x0047E430 -- forward the value this->+8->+0x68 to the virtual method at slot 0x9C (index 39) of the object that
// g_pSysInterface+0x18A0 -> +0x18 points at, and return what that method leaves in EAX.
//
//   uint32_t __thiscall ZLNKOBJ_vf170(ZLNKOBJ* this);           // RET; EAX = the result of the virtual call
//
// eax = [[this+8]+0x68];  sys = [0x006A8C64];  p = [sys+0x18A0];  obj = [p+0x18];  obj->vt[0x9C](eax)     (__thiscall, one stack argument, callee RET 4)
// The value is in EAX at the call and is pushed as the argument. The receiver class is not known (any class with slot 0x9C), so the call goes through
// a naked thunk that loads ECX and EAX exactly as the original has them: EAX is the callee's result, or the value if the callee leaves EAX alone.
// Global read: 0x006A8C64 (g_pSysInterface, a pointer, used unchecked). Verified in the function lab (tests/lab/ZLNKOBJ_vf170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; push a1 ; call edx ; ret 16   -- __thiscall callee with one stack argument (RET 4), EAX preloaded.
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf170_Vt1(uintptr_t fn, const void* obj, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf170(void* self, void* /*edx*/) {
    const uint32_t value = rd<uint32_t>(rdp(self, 0x08), 0x68);
    const void* const p = rdp(h2::gp(0x006A8C64), 0x18A0);
    const void* const obj = rdp(p, 0x18);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    return ZLNKOBJ_vf170_Vt1(reinterpret_cast<uintptr_t>(vt[0x9C / 4]), obj, value, value);
}

} // namespace h2::impl
