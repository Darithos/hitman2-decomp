// ZBaseGeom::ChkUpdateMinMax -- 0x005BBC50 -- may this geometry's min/max box be recalculated now? Not while the engine has the min/max locked, and not for an object with control bit 0x40000.
//
//   uint32_t __thiscall ZBaseGeom_ChkUpdateMinMax(void* this);       // plain RET, no stack argument (caller 0x005BB6A5: `mov ecx,edi ; call ; test al,al`); EAX = (callee's EAX & ~0xFF) | AL, see below
//
//   eng = [[sys=[[0x006643D8]]]+0x98];                 // 0x006643D8 (.rdata) holds the ADDRESS of g_pSysInterface (0x006A8C64): sys = its value, eng = [sys+0x98]
//   r = (*[0x006643E8])(eng);                          // `call dword ptr [0x006643E8]`: a function pointer cell in .rdata (value 0x0041CDC0 = ZEngineDataBase::MinMaxLocked: `mov eax,[ecx+0xBB3] ;
//                                                      //   test eax,eax ; setg al ; ret`), __thiscall, no stack argument, called THROUGH THE CELL (read at the call)
//   al = (r & 0xFF) == 0 && ([this+0x3C] & 0x40000) == 0 ? 1 : 0;
//   return (r & 0xFFFFFF00) | al;                      // `mov al,1` / `xor al,al` only write AL: the upper 24 bits of EAX are the callee's
//
// Callee-EAX rule: 0x0041CDC0 writes ALL of EAX (the loaded dword, then `setg al` replaces the low byte), so its upper 24 bits are what the original returns in bits 8..31; a plain call through the
// cell returns exactly that EAX. If the cell held another function the same holds only if it writes EAX fully (the cell is a constant in .rdata). Globals: 0x006A8C64 (read, a pointer; the lab
// uses the sysif fixture).
// Verified in the function lab (tests/lab/ZBaseGeom_ChkUpdateMinMax.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_ChkUpdateMinMax(void* self, void* /*edx*/) {
    void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t r = h2::callThis<uint32_t>(h2::g<uint32_t>(0x006643E8), eng);
    uint32_t al = 0u;
    if ((r & 0xFFu) == 0u && (h2::rd<uint32_t>(self, 0x3C) & 0x40000u) == 0u) al = 1u;
    return (r & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
