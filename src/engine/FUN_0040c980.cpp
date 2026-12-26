// FUN_0040c980 -- 0x0040C980 -- constructor of the input window-message object (vtable 0x0063B8D0): runs the base initialiser, sets the defaults,
// registers the window message and publishes `this` in the global 0x006A8C5C.
//
//   uint32_t __thiscall FUN_0040c980(void* this);                 // plain RET, no stack argument; EAX = this
//
//   0x0040C8F0(this) ;                                            // __thiscall, no stack argument (base initialiser), result not used
//   [this] = 0x0063B8D0 ; [this+0x28] = 0 ; byte [this+0x12] = 0 ; [this+0x18] = 0 ; [this+0x1C] = 0 ; byte [this+0x10] = 0 ; byte [this+0x13] = 0 ; [this+0x14] = 10 ; [this+0x24] = 0 ;
//   [this+4] = USER32!RegisterWindowMessageA(0x00683470) ;        // `call [0x0063B26C]` (IAT, __stdcall, one argument = the ADDRESS of the global 0x00683470, a string)
//   [0x006A8C5C] = this ;                                         // global written
//   return this ;
//
// Verified in the function lab (tests/lab/FUN_0040c980.cpp; the IAT slot is patched with a logging __stdcall mock there). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040c980(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(const void*);
    h2::callThis<uint32_t>(0x0040C8F0, self);
    h2::wr<uint32_t>(self, 0, 0x0063B8D0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint8_t>(self, 0x12, 0);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint8_t>(self, 0x10, 0);
    h2::wr<uint8_t>(self, 0x13, 0);
    h2::wr<uint32_t>(self, 0x14, 0xAu);
    h2::wr<uint32_t>(self, 0x24, 0u);
    const uint32_t msg = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B26C)))(h2::gaddr(0x00683470));
    h2::wr<uint32_t>(self, 4, msg);
    h2::gset<uint32_t>(0x006A8C5C, (uint32_t)(uintptr_t)self);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
