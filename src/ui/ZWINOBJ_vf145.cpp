// ZWINOBJ::vf145 -- 0x004BBEF0 -- pack the three arguments into a 12-byte array and hand its address to vf29.
//
//   uint32_t __thiscall ZWINOBJ_vf145(ZWINOBJ* this, uint32_t a, uint32_t b, uint32_t c);              // RET 0xC; EAX = the result of the vf29 call (callers use it)
//
// uint32_t v[3] = {a, b, c};  return this.vf29(&v);
//
// EAX AT THE RET (partial-EAX review fix, 2026-10-11): the vf29 call is the last thing that matters (ADD ESP / RET do not touch EAX). The slot-29 method of the window objects
// (0x004BA160, the slot-29 entry of all 8 vtables that hold this function: ZWINOBJ's and its descendants') does not always write EAX: its early exit is `fnstsw ax` (AX only, the x87 status word) and then a plain
// `pop esi ; ret 4`, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFF0000) | FSW. The EAX at the original's call is `lea eax,[esp]` = the ADDRESS OF THE 12-BYTE ARRAY (also pushed as the
// argument). A plain C++ vcall returns whatever EAX the compiler held, so the call goes through a small naked thunk (ZWINOBJ_vf145_CallVf29) that reads the vtable
// (`mov edx,[ecx]`), loads EAX = &v, pushes it and calls `[edx+0x74]` exactly like the original. The returned value can therefore be the address of the local array (a stack
// address, as in the original).
//
// Verified in the function lab (tests/lab/ZWINOBJ_vf145.cpp), full EAX compared; the slot-29 mock is a naked EAX pass-through (sometimes no write, AL only, AX only, full).
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,self ; mov edx,[ecx] ; mov eax,p ; push eax ; call [edx+0x74]   (vtable slot 29; the callee pops its one stack argument; this thunk pops its own 2 dwords)
__declspec(naked) uint32_t __stdcall ZWINOBJ_vf145_CallVf29(void* self, uint32_t* p) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push eax
        call dword ptr [edx + 0x74]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZWINOBJ_vf145(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    uint32_t v[3] = {a, b, c};
    return ZWINOBJ_vf145_CallVf29(self, &v[0]);
}

} // namespace h2::impl
