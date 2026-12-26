
// CPathRequestQueue_Save -- 0x00599660 -- zpathfinder3.cpp: writes the request queue to a stream (save game): the three dwords this+4, this+8, this+0xC each through 0x0042BDC0
// (thiscall on the stream, one stack argument = the value, RET 4; it is `stream << dword`), then the raw record array: stream->vf4(this->0, this->4 * 0x2C) (call [vtable+0x10], two stack
// arguments (buffer, byte count), the callee pops them). Returns true.
//
//   uint32_t __thiscall CPathRequestQueue_Save(void* this, void* stream);   // RET 4
//   EAX AT THE RET: `mov al,1` after the virtual call: EAX = (r & 0xFFFFFF00) | 1, r = the result of the virtual call (a virtual callee may return without writing EAX: then r = the
//   vtable pointer the original had loaded into EAX before the call). The virtual call therefore goes through a naked preload thunk (EAX = [stream], ECX = stream) as in FUN_0040e9f0.
//
// Slot 4 = (0x00599697 reads [eax+0x10]) of the STREAM object's vtable (the stream argument; its class is not named by this function: it is a save/load stream, the same slot-4 (buffer,
// count) write convention is used by 0x0042BDC0 right after `push 4 ; push &value`). The two pushes are both popped by that single call (rule (m): no leftover push), receiver unknown slot 4.
// Verified in the function lab (tests/lab/CPathRequestQueue_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,stream ; mov eax,[ecx] ; push len ; push ptr ; call [eax+0x10]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall CPRQ_Save_Call4(void* /*stream*/, uint32_t /*ptr*/, uint32_t /*len*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x10]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CPathRequestQueue_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 4));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 8));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xC));
    const uint32_t ptr = h2::rd<uint32_t>(self, 0);
    const uint32_t len = h2::rd<uint32_t>(self, 4) * 0x2C;
    const uint32_t r = CPRQ_Save_Call4(stream, ptr, len);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
