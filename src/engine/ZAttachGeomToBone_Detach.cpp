// ZAttachGeomToBone_Detach -- 0x004B29D0 -- Detach() of ZAttachGeomToBone: when the attached flag (byte this+0x82) is set and an attached object (dword this+0x83, unaligned) exists, clears the
// flag, converts the geometry reference this+0x76 with the helper of the system interface and calls virtual slot 158 of the attached object with (converted->0x08, this+0x7A).
//
//   uint32_t __thiscall ZAttachGeomToBone_Detach(ZAttachGeomToBone* this);          // plain RET, no stack argument; second parameter = the caller's EAX (entryEax), see below
//
// EAX AT THE RET, three paths:
//   flag byte == 0            -> `mov al,[this+0x82]` then ret: only AL written, AL = 0:  EAX = entryEax & 0xFFFFFF00
//   this+0x83 == 0            -> EAX = the loaded dword, 0 (tested zero):                 EAX = 0
//   otherwise                 -> EAX = the result of the virtual call (slot 0x278/4 = 158 of the attached object's own vtable; the receiver is a loaded pointer, so any class: a call that can pass EAX through).
//                                Its entry EAX is the value pushed first (`mov eax,[eax+8]`), so it is called through the naked preload thunk ZAttachGeomToBone_Detach_VCallEax.
// helper = [[g_pSysInterface] + 0x98];  r = 0x00424330(helper, this[0x76]);   // __thiscall, one stack arg (tail jump 0x00428470, as in ZItem_vf177), full EAX (0 or a field), the result is dereferenced
// Global: g_pSysInterface 0x006A8C64 (pointer, read once, unchecked). The slot number comes from the call's own displacement (0x278): the receiver's class is unknown (no stored vtable to count from).
// Verified in the function lab (tests/lab/ZAttachGeomToBone_Detach.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx,[ecx] ; mov eax, eaxIn ; push a2 ; push a1 ; call [edx+0x278]   (vtable slot 158, __thiscall, two stack args)
__declspec(naked) uint32_t __stdcall ZAttachGeomToBone_Detach_VCallEax(uint32_t obj, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  edx, [ecx]
        mov  eax, [esp + 16]
        call dword ptr [edx + 0x278]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZAttachGeomToBone_Detach(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x82) == 0) return entryEax & 0xFFFFFF00u;
    if (h2::rd<uint32_t>(self, 0x83) == 0) return 0u;
    const uint32_t geomRef = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint8_t>(self, 0x82, 0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const conv = h2::callThis<const void*>(0x00424330, helper, geomRef);
    const uint32_t obj = h2::rd<uint32_t>(self, 0x83);
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x7A);
    const uint32_t a1 = h2::rd<uint32_t>(conv, 0x08);
    return ZAttachGeomToBone_Detach_VCallEax(obj, a1, a1, a2);
}

} // namespace h2::impl
