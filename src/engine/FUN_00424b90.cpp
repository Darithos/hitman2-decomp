// FUN_00424b90 -- 0x00424B90 -- stream/serialiser method of the timer-event helper of enginedatabase.cpp (sibling of 0x004248A0 / 0x00424B40): when this's tag field equals 0x40400000, sample the clock and
// forward a name through the stream object; otherwise only forward through the stream.
//
//   uint32_t __thiscall FUN_00424b90(void* this, void* stream);     // RET 4; EAX = see below (the ENTRY EAX can reach the caller on one path: parameter `entryEax`)
//
//   if ([this+0x10] == 0x40400000) {
//       0x00424810(this, 0x00684AB4);                    // __thiscall, 1 stack argument (RET 4; reads ECX first): the clock sampler; its result is overwritten
//       stream.vf86();                                   // call [[stream]+0x158], ECX = stream, no argument; result discarded
//       s = [stream+4];  if (s == 0) s = 0x00684A94;     // the string pointer, defaulting to a constant
//       return 0x00424860(this, s);                      // __thiscall, 1 stack argument (RET 4, reads ECX first; always writes EAX); EAX = its result in full
//   }
//   return stream.vf85();                                // call [[stream]+0x154], ECX = stream, no argument; tail position: EAX = the slot-85 result, and EAX AT THE CALL = the CALLER's EAX
//
// Callee-EAX (R1): the virtual call on `stream` (a pointer argument: any class) is the function's EAX on the second path, so it goes through a naked thunk that enters the callee with the entry EAX
// (`uint32_t entryEax`, second parameter). On the first path the slot-86 result is discarded and 0x00424860 writes all of EAX.
// Verified in the function lab (tests/lab/FUN_00424b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](stream) ; mov eax,[esp+8](entryEax) ; mov edx,[ecx] ; call [edx+0x154]   (no stack argument)
__declspec(naked) uint32_t __stdcall F4B90_Call85(void* /*stream*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x154]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00424b90(void* self, uint32_t entryEax, void* stream) {
    if (h2::rd<uint32_t>(self, 0x10) == 0x40400000u) {
        h2::callThis<uint32_t>(0x00424810, self, 0x00684AB4u);
        h2::vcall<uint32_t>(stream, 86);
        uint32_t s = h2::rd<uint32_t>(stream, 4);
        if (s == 0u) s = 0x00684A94u;
        return h2::callThis<uint32_t>(0x00424860, self, s);
    }
    return F4B90_Call85(stream, entryEax);
}

} // namespace h2::impl
