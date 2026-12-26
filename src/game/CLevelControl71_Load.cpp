// CLevelControl71_Load -- 0x00501310 -- CLevelControl71::Load(stream) (vtable data references 0x006565DC / 0x006567D4): run the base-class load 0x005069F0; when it reports success (AL != 0)
// read the dword this+0x261 from the stream and return 1 in AL, else return the base load's EAX.
//
//   uint32_t __thiscall CLevelControl71_Load(void* this, void* stream);    // RET 4; EAX = see below; the second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005069F0(this, stream);                  // __thiscall, one stack argument (RET 4); entered with the caller's EAX (the original never writes EAX before this call)
//   if ((uint8_t)r == 0) return r;                 // `test al,al ; jnz` : failure path: EAX = the callee's EAX, all 32 bits
//   r2 = 0x0042BDE0(stream, this+0x261);           // ZLoadGame_op5_0042BDE0: __thiscall on the STREAM, one stack argument = the destination address (RET 4); returns its ECX (the stream)
//   return (r2 & 0xFFFFFF00) | 1;                  // `mov al,1` : only AL is written
//
// EAX (R1): 0x005069F0 ends `... mov al,1 ... ret 4` with the upper bits left by its last call (0x005B28D0), so it is called through a naked preload thunk with EAX = entryEax and its result is
// returned unchanged on the failure path; the success path keeps the upper 24 bits of 0x0042BDE0's result (the stream pointer).
// Verified in the function lab (tests/lab/CLevelControl71_Load.cpp): the callee 0x005069F0 is a naked EAX pass-through mock; the original runs through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; push a ; mov eax,eaxIn ; call edx   -- an original __thiscall callee with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall CLC71Load_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CLevelControl71_Load(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLC71Load_CallThisEax1(h2::resolveCall(0x005069F0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x261);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
