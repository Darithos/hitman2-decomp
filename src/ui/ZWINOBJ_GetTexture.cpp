// ZWINOBJ_GetTexture -- 0x004BADC0 -- look up the texture entry `idx` of this window object's table at this+0x3C, resolve it through the texture manager and return a 16-bit field of the result.
//
//   uint32_t __thiscall GetTexture(ZWINOBJ* this, uint32_t idx);    // RET 4; EAX = 0 when [this+0x3C] is null (`xor eax,eax`), else the ZERO-EXTENDED word at result + 4 (`movzx eax,word [eax+4]`, all of EAX)
//
//   tbl = [this+0x3C];  if (tbl == 0) return 0;
//   mgr = [[g_pSysInterface(0x006A8C64) + 0x18A0] + 0x18];           // two pointer loads, ECX = mgr; edx = [mgr] (its vtable pointer, read before the argument is loaded)
//   entry = tbl[idx];                                                // `mov eax,[eax+esi*4]` (unchecked index)
//   r = mgr.vf3(entry);                                              // call [edx+0xC], ONE stack argument, __thiscall (vtable start = the pointer [mgr], slot 0xC/4 = 3); result in EAX
//   return (uint16_t)[r + 4];
// Callee-EAX: the slot is a virtual call on a pointer loaded from game data (any class); the callee may return without writing EAX, then EAX = the entry at the call (`push eax` keeps it):
// the call goes through a naked preload thunk with EAX = entry; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/ZWINOBJ_GetTexture.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,mgr ; mov eax,entry ; mov edx,[ecx] ; push eax ; call [edx+0xC]   (EAX = the pushed entry at the call, like the original)
__declspec(naked) uint32_t __stdcall GetTexture_Call3(void* /*mgr*/, uint32_t /*entry*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZWINOBJ_GetTexture(void* self, void* /*edx*/, uint32_t idx) {
    const void* const tbl = rdp(self, 0x3C);
    if (tbl == nullptr) return 0u;
    const void* const sys = h2::gp(0x006A8C64);
    const void* const a = rdp(sys, 0x18A0);
    void* const mgr = rdp(a, 0x18);
    const uint32_t entry = rd<uint32_t>(tbl, static_cast<uintptr_t>(idx) * 4u);
    const uint32_t r = GetTexture_Call3(mgr, entry);
    return static_cast<uint32_t>(rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 4));
}

} // namespace h2::impl
