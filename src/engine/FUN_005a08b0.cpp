// FUN_005a08b0 -- 0x005A08B0 -- constructor of the CFindPath3Context_packed record (timeslicing.h): init the base, init the embedded record at +0x51, store the class name.
//
//   void* __thiscall FUN_005a08b0(void* this, uint32_t a);      // RET 4
//
//   FUN_00598bc0(this, a) ;                     // __thiscall, RET 4
//   FUN_005a08f0(this + 0x51, a) ;              // __thiscall, RET 4 (the CFindPathTwoContext_packed constructor)
//   strcpy((char*)this, (const char*)0x006966E8) ;      // "CFindPath3Context_packed" + NUL (25 bytes), byte loop `mov cl,[src] ; mov [dst],cl ; inc ; test cl ; jnz`
//   return this ;                               // `mov eax,esi`
// The string is only read through the ADDRESS of the .data string (not an accessor read of a global).
// Verified in the function lab (tests/lab/FUN_005a08b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005a08b0(void* self, void* /*edx*/, uint32_t a) {
    h2::callThis<uint32_t>(0x00598BC0, self, a);
    h2::callThis<uint32_t>(0x005A08F0, static_cast<uint8_t*>(self) + 0x51, a);
    const uint8_t* src = static_cast<const uint8_t*>(h2::gaddr(0x006966E8));
    uint8_t* dst = static_cast<uint8_t*>(self);
    uint8_t ch;
    do {
        ch = *src;
        *dst = ch;
        ++src;
        ++dst;
    } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
