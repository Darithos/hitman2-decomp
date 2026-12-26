// FUN_00424b40 -- 0x00424B40 -- stream/serialiser method of the timer-event helper of enginedatabase.cpp: when this's tag field equals the constant 0x40800000, sample the clock and forward a record
// through the stream object; otherwise only forward through the stream.
//
//   uint32_t __thiscall FUN_00424b40(void* this, void* stream);     // RET 4; EAX = see below (the ENTRY EAX can reach the caller on one path: parameter `entryEax`)
//
//   if ([this+0x10] == 0x40800000) {
//       0x00424810(this, 0x00684AA4);                    // __thiscall, 1 stack argument (RET 4; reads ECX first): the clock sampler; its result is overwritten
//       stream.vf20(0x10, 0, 0);                         // call [[stream]+0x50], ECX = stream, pushes 0, 0, 0x10 (the slot pops 12: stack balance of the original); result discarded
//       return 0x00424860(this, [stream+4]);             // __thiscall, 1 stack argument (RET 4, reads ECX first; always writes EAX: `inc eax` result); EAX = its result in full
//   }
//   return stream.vf20(8, 0, 0);                         // (NOTE: 8, not 0x10, on this path) tail position: EAX = the slot-20 result, and EAX AT THE CALL = the CALLER's EAX (nothing wrote EAX on this path)
//
// Callee-EAX (R1): the virtual call on `stream` (a pointer argument: any class) is the function's EAX on the second path, so it goes through a naked thunk that enters the callee with the entry EAX
// (`uint32_t entryEax`, second parameter; the hook stub copies the caller's EAX into EDX for it). On the first path the slot-20 result is discarded and 0x00424860 writes all of EAX.
// Verified in the function lab (tests/lab/FUN_00424b40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](stream) ; mov eax,[esp+8](entryEax) ; mov edx,[ecx] ; push 0 ; push 0 ; push 8 ; call [edx+0x50]   (the slot pops its 3 arguments)
__declspec(naked) uint32_t __stdcall F4B40_Call20(void* /*stream*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push 0
        push 8
        call dword ptr [edx + 0x50]
        ret  8
    }
}
// mov ecx,[esp+4](stream) ; mov eax,[esp+8](vtable pointer) ; mov edx,[ecx] ; push 0 ; push 0 ; push 10h ; call [edx+0x50]   (the slot pops its 3 arguments)
__declspec(naked) uint32_t __stdcall F4B40_Call20A(void* /*stream*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push 0
        push 10h
        call dword ptr [edx + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00424b40(void* self, uint32_t entryEax, void* stream) {
    if (h2::rd<uint32_t>(self, 0x10) == 0x40800000u) {
        h2::callThis<uint32_t>(0x00424810, self, 0x00684AA4u);
        F4B40_Call20A(stream, h2::rd<uint32_t>(stream, 0));      // EAX at the call = the vtable pointer (`mov eax,[esi]`); the result is discarded
        return h2::callThis<uint32_t>(0x00424860, self, h2::rd<uint32_t>(stream, 4));
    }
    return F4B40_Call20(stream, entryEax);
}

} // namespace h2::impl
