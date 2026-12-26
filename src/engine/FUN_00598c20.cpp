// FUN_00598c20 -- 0x00598C20 -- constructor of a path-context class (zpathfinder3.cpp, class name string "CRespondToRequestContext" at 0x006965F0): initialise the header, run the base
// constructor (FUN_00598be0) on the embedded base object at +0x51, then copy the class-name string to the start of the object.
//
//   void* __thiscall FUN_00598c20(void* this, uint32_t a1);          // RET 4; EAX = this (ESI)
//
//   0x00598BC0(this, a1)             // thiscall, RET 4: header init
//   0x00598BE0(this + 0x51, a1)      // thiscall, RET 4: the embedded base context's constructor
//   strcpy(this, (char*)0x006965F0)  // byte loop, terminator included
//   return this ;
//
// Both results are ignored (EAX is reloaded by `mov eax,0x6965F0`). The string lives in .data and is only READ through its address (an address-of immediate, not gated).
// Verified in the function lab (tests/lab/FUN_00598c20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598c20(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x00598BC0, self, a1);
    h2::callThis<uint32_t>(0x00598BE0, static_cast<uint8_t*>(self) + 0x51, a1);
    const volatile uint8_t* src = static_cast<const volatile uint8_t*>(h2::gaddr(0x006965F0));
    volatile uint8_t* dst = static_cast<volatile uint8_t*>(self);
    uint8_t ch;
    do {
        ch = *src++;
        *dst++ = ch;
    } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
