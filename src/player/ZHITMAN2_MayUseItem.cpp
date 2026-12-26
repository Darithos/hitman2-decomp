// ZHITMAN2_MayUseItem -- 0x00518110 -- true unless the item name equals the 15-byte string at 0x0068F64C (PS2: `strcmp(name, "GuidanceSystem") != 0`).
//
//   uint32_t __thiscall ZHITMAN2_MayUseItem(void* this, const char* name);    // RET 4; ECX is never read (the single caller 0x005184AB in ControlUseOneAlone pushes the name and calls); EAX = 0 or 1, ALL of EAX
//
//   xor eax,eax ; edi = 0x68F64C ; ecx = 15 ; repe cmpsb (esi = name, edi = the global string) ; setnz al
//   return memcmp(name, g[0x68F64C..], 15) != 0 ;     // the compare stops at the first differing byte, so no byte after it is read
//
// EAX AT THE RET: `xor eax,eax` before the compare and `setnz al` after it: EAX is exactly 0 or 1 (uint32_t, never bool). ESI/EDI are saved and restored; the flags after the REPE CMPSB are
// ZF = "all 15 bytes equal" (also when ECX reaches 0 on an equal last byte).
// Global: the 16 bytes at 0x0068F64C are only READ (byte by byte, in order, up to the first difference); the test declares them so they are random and compared.
// Verified in the function lab (tests/lab/ZHITMAN2_MayUseItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_MayUseItem(void* /*self*/, void* /*edx*/, const char* name) {
    const uint8_t* const s = reinterpret_cast<const uint8_t*>(name);
    for (uintptr_t i = 0; i < 15; ++i)
        if (s[i] != h2::g<uint8_t>(0x0068F64C + i)) return 1u;
    return 0u;
}

} // namespace h2::impl
