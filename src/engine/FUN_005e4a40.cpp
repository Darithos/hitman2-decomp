// FUN_005e4a40 -- 0x005E4A40 -- SEH unwind funclet target (called from Unwind@0063926B): free the pointer stored at *this through 0x005F4400.
//
//   uint32_t __thiscall FUN_005e4a40(void* this);        // plain RET, no stack argument (`mov ecx,..; call` in the unwind funclet)
//
//   return 0x005F4400(*(void**)this);                    // `mov eax,[ecx] ; push eax ; call ; pop ecx ; ret`: __cdecl delete, EAX = its result (it writes EAX as its first instruction)
// Byte-identical to FUN_005e4a50 (not folded by the linker: two addresses).
// Verified in the function lab (tests/lab/FUN_005e4a40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e4a40(void* self, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0));
}

} // namespace h2::impl
