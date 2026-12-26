// ZAllocMany vtable slot 187 -- 0x0042C3E0 -- store g_pSysInterface->0x38 minus (float arg * constant, truncated by __ftol) into this->0x1C.
//
//   uint32_t __thiscall ZAllocMany_vf187(ZAllocMany* this, float f);     // RET 4; EAX = the __ftol result, or the address of the saved-ECX slot (see the alias case)
//
// Original frame: `push ecx` (the saved this, at E-4 where E is the entry ESP) ; `push esi` ; esi = this+0x1C ; eax = esp+4 (= E-4).
// if (this+0x1C == E-4) return E-4;                       // alias case: EAX = the address of the saved-ECX slot, nothing is written
// st0 = f * [0x0063BC1C];                                  // FLD float arg ; FMUL float constant (x87, the product stays in ST0 for the callee)
// q = __ftol();                                            // 0x005A145C: cdecl, no stack args, pops ST0, EAX = low dword of the 64-bit truncation
// this->0x1C = [0x006A8C64]->0x38 - q;                     // g_pSysInterface (global POINTER, used unchecked), the field read after the call
// return q;                                                // EAX of the last call stays in EAX
//
// The alias case is only reachable when the object itself sits on the stack just below the caller's frame; it is reproduced for EAX. The original's two push
// slots are not reproduced (a C++ frame cannot), so that case is not a bit-exact copy of the stack effects; see tests/lab/ZAllocMany_vf187.cpp.
// Globals read: 0x006A8C64 (pointer; the test gives it the lab::SysIf fixture), 0x0063BC1C (a .rdata constant, read with h2::g; not declared).
// Callee-EAX: __ftol writes EAX on its only exit (`mov eax,[ebp-0xc]`), so no preload is needed.
// Verified in the function lab (tests/lab/ZAllocMany_vf187.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf187(void* self, void* /*edx*/, uint32_t argBits) {
    const uint32_t savedEcxSlot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress()) - 4u);
    if (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x1Cu == savedEcxSlot) return savedEcxSlot;
    const uint32_t kBits = h2::g<uint32_t>(0x0063BC1C);
    __asm {
        lea  eax, argBits
        fld  dword ptr [eax]
        lea  eax, kBits
        fmul dword ptr [eax]
    }
    const uint32_t q = h2::callCdecl<uint32_t>(0x005A145C);
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t d = h2::rd<uint32_t>(sys, 0x38) - q;
    h2::wr<uint32_t>(self, 0x1C, d);
    return q;
}

} // namespace h2::impl
