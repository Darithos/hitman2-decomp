// ZEventRelay_RelayMessage -- 0x004D4E80 -- forward a message to the target object stored at +0x6E: virtual call [vtable+0x11C] of that object with (the dword at +0x78, the word at +0x74
// zero-extended, the message).
//
//   uint32_t __thiscall ZEventRelay_RelayMessage(void* this, uint32_t msg);   // RET 4; EAX = whatever the virtual call leaves in EAX (see below)
//
//   obj = *(void**)(this+0x6E);                                 // receiver of the virtual call (a loaded pointer: any class)
//   return obj->vf71(*(uint32_t*)(this+0x78), *(uint16_t*)(this+0x74), msg);      // `call [edx+0x11C]` = slot 0x11C/4 = 71; three stack arguments (the slot target of every class in
//                                                               // data/vtables_raw.json, 0x0043E460, is RET 0xC); ECX = obj
//
// Callee-EAX rule: the result of the call stays in EAX and a derived class may return without writing it, so the call goes through a naked thunk that enters the callee with the original's
// EAX = the dword read from +0x78 (`mov eax,[eax+0x78]` is the last load before the pushes). The slot number is a plain 0x11C/4 of the receiver's own vtable (the receiver is a loaded pointer,
// not `this`: no stored vtable address applies). PS2 twin: ZEventRelay::RelayMessage (same call shape; field offsets are PS2 ones there).
// Verified in the function lab (tests/lab/ZEventRelay_RelayMessage.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push c ; push b ; push a ; call [edx+0x11C]      (EAX = a = the dword from +0x78 at the call)
__declspec(naked) uint32_t __stdcall ZEventRelay_RelayMessage_Call71(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x11C]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZEventRelay_RelayMessage(void* self, void* /*edx*/, uint32_t msg) {
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t word = h2::rd<uint16_t>(self, 0x74);
    const uint32_t dw = h2::rd<uint32_t>(self, 0x78);
    return ZEventRelay_RelayMessage_Call71(obj, dw, dw, word, msg);
}

} // namespace h2::impl
