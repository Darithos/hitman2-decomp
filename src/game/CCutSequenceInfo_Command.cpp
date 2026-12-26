// CCutSequenceInfo_Command -- 0x00493CE0 -- command handler of CCutSequenceInfo (vtable slot, no direct caller): when the 16-bit command id equals the word at this+0x90, compare the
// name string of the request record with this event's name (the string pointer at this+0x72) and, when they are equal, store the address of that name field in the record's second
// dword. Always returns 0.
//
//   uint32_t __thiscall CCutSequenceInfo_Command(void* this, uint32_t cmd, uint32_t* req);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16)cmd == word[this+0x90]) {                      // `mov ax,[esp+4] ; cmp ax,[ecx+0x90]` : only the low word of the argument is compared
//       name = &[this+0x72];                                   // `lea esi,[ecx+0x72]`
//       if (0x00619070(req[0], [name]) == 0) req[1] = name;    // the case-insensitive string compare, __cdecl, two stack arguments (`add esp,8`), returns 0 on equal
//   }
//   return 0;
//
// 0x00619070 is the CRT stricmp: plain RET, reads no ECX, the caller cleans 8 bytes (`add esp,8`), so it is called with callCdecl. Its first argument is req[0] (pushed last),
// its second this->[0x72] (pushed first). Verified in the function lab (tests/lab/CCutSequenceInfo_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceInfo_Command(void* self, void* /*edx*/, uint32_t cmd, void* req) {
    if (static_cast<uint16_t>(cmd) == h2::rd<uint16_t>(self, 0x90)) {
        uint8_t* const name = static_cast<uint8_t*>(self) + 0x72;
        const uint32_t a = h2::rd<uint32_t>(req, 0);
        const uint32_t b = h2::rd<uint32_t>(name, 0);
        if (h2::callCdecl<uint32_t>(0x00619070, a, b) == 0u) h2::wr<uint32_t>(req, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name)));
    }
    return 0u;
}

} // namespace h2::impl
