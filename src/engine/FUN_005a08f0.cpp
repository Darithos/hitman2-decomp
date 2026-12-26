// FUN_005a08f0 -- 0x005A08F0 -- constructor of the CFindPathTwoContext_packed record (timeslicing.h): init the base, init the embedded record at +0x65, store the class name.
//
//   void* __thiscall FUN_005a08f0(void* this, uint32_t a);      // RET 4
//
//   FUN_00598bc0(this, a) ;                     // __thiscall, RET 4
//   FUN_0059c1f0(this + 0x65, 0) ;              // __thiscall, RET 4
//   strcpy((char*)this, (const char*)0x00696704) ;      // "CFindPathTwoContext_packed" + NUL (27 bytes)
//   return this ;                               // `mov eax,esi`
// The string is only read through the ADDRESS of the .data string (not an accessor read of a global).
// Verified in the function lab (tests/lab/FUN_005a08f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005a08f0(void* self, void* /*edx*/, uint32_t a) {
    h2::callThis<uint32_t>(0x00598BC0, self, a);
    h2::callThis<uint32_t>(0x0059C1F0, static_cast<uint8_t*>(self) + 0x65, 0u);
    const uint8_t* src = static_cast<const uint8_t*>(h2::gaddr(0x00696704));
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
