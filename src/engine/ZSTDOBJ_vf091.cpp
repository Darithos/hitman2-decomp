// ZSTDOBJ vtable slot 91 -- 0x004552F0 -- call slot 0x1C (index 7) of the object that g_pSysInterface+0x18A0 -> +0x18 points at, with the arguments
// (value, a1, a2), value = this->+8->+0x68; return what the callee leaves in EAX.
//
//   uint32_t __thiscall ZSTDOBJ_vf091(ZSTDOBJ* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of the virtual call
//
// eax = [[this+8]+0x68];  sys = [0x006A8C64];  obj = [[sys+0x18A0]+0x18];  obj->vt[0x1C](eax, a1, a2)  (callee RET 0xC; ECX = obj, EAX = value at the call)
// The stack arguments reach the callee in the order value, a1, a2 (the original pushes a2, a1, then the value). The receiver class is not known, so the call goes
// through a naked thunk (ZSTDOBJ_vf091_Vt3) that preloads ECX and EAX exactly as the original has them, and the callee's EAX reaches the RET.
// Global read: 0x006A8C64 (g_pSysInterface, a pointer, used unchecked). Verified in the function lab (tests/lab/ZSTDOBJ_vf091.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; push s3 ; push s2 ; push s1 ; call edx ; ret 24   -- three stack arguments, callee RET 12.
__declspec(naked) uint32_t __stdcall ZSTDOBJ_vf091_Vt3(uintptr_t fn, const void* obj, uint32_t eaxIn, uint32_t s1, uint32_t s2, uint32_t s3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZSTDOBJ_vf091(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t value = rd<uint32_t>(rdp(self, 0x08), 0x68);
    const void* const p = rdp(h2::gp(0x006A8C64), 0x18A0);
    const void* const obj = rdp(p, 0x18);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    return ZSTDOBJ_vf091_Vt3(reinterpret_cast<uintptr_t>(vt[0x1C / 4]), obj, value, value, a1, a2);
}

} // namespace h2::impl
