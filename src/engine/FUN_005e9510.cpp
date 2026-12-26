// FUN_005e9510 -- 0x005E9510 -- write a record to the stream argument: 0x10 bytes from this+0x14 (stream vf18), then the dwords [this+4] and [this+8] (stream vf11 twice).
//
//   uint32_t __thiscall FUN_005e9510(void* this, ZStream* stream);        // RET 4; EAX = the result of the LAST virtual call (stream vf11 with [this+8])
//
//   stream.vf18(this + 0x14, 0x10);           // call [vt+0x48], two stack arguments (pointer, count), ECX = stream, result ignored   (slot = 0x48/4 = 18)
//   stream.vf11([this+4]);                    // call [vt+0x2C], one stack argument, ECX = stream, result ignored                    (slot 11)
//   return stream.vf11([this+8]);             // same slot; its result is returned
// The receiver is the stream ARGUMENT (a pointer of unknown class, no stored vtable to read a slot base from): slot = offset / 4 relative to that object's own vtable pointer.
// Callee-EAX (R1): the last call is a virtual call on a pointer of unknown class, and a stream method may return without writing EAX: the call goes through a naked preload thunk that loads
// EAX with what the original had there (the dword [this+8] just loaded, still in EAX after `push eax`); the lab mock is a naked pass-through.
// Verified in the function lab (tests/lab/FUN_005e9510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,stream ; mov eax,eaxIn ; mov edx,[ecx] ; push eax ; call [edx+0x2C]   (EAX = the pushed dword at the call, like the original)
__declspec(naked) uint32_t __stdcall FUN_005e9510_Call11(void* /*stream*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x2C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005e9510(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(stream, 18, p + 0x14, 0x10u);
    FUN_005e9510_Call11(stream, rd<uint32_t>(p, 4));        // result ignored, but the callee is entered with EAX = [this+4] like the original
    return FUN_005e9510_Call11(stream, rd<uint32_t>(p, 8));
}

} // namespace h2::impl
