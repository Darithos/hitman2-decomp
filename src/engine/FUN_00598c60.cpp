// FUN_00598c60 -- 0x00598C60 -- constructor of a path-context class (zpathfinder3.cpp, class name string "CClassFrameUpdateContext" at 0x0069660C): initialise the header, run the base
// constructor (FUN_00598c20) on the embedded base object at +0x51, clear the byte at +0x22A, then copy the class-name string to the start of the object.
//
//   void* __thiscall FUN_00598c60(void* this, uint32_t a1);          // RET 4; EAX = this (ESI)
//
//   0x00598BC0(this, a1)             // thiscall, RET 4: header init
//   0x00598C20(this + 0x51, a1)      // thiscall, RET 4: the embedded base context's constructor
//   [this+0x22A] = 0 (byte)          // stored BEFORE the string copy (the copy can overwrite it only if the name were longer than 0x22A bytes)
//   strcpy(this, (char*)0x0069660C)  // byte loop, terminator included
//   return this ;
//
// Both call results are ignored (EAX is reloaded by `mov eax,0x69660C`). The string lives in .data and is only READ through its address (an address-of immediate, not gated).
// Verified in the function lab (tests/lab/FUN_00598c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598c60(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x00598BC0, self, a1);
    h2::callThis<uint32_t>(0x00598C20, static_cast<uint8_t*>(self) + 0x51, a1);
    h2::wr<uint8_t>(self, 0x22A, 0u);
    const volatile uint8_t* src = static_cast<const volatile uint8_t*>(h2::gaddr(0x0069660C));
    volatile uint8_t* dst = static_cast<volatile uint8_t*>(self);
    uint8_t ch;
    do {
        ch = *src++;
        *dst++ = ch;
    } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
