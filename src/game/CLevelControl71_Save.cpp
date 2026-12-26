// CLevelControl71_Save -- 0x005012E0 -- CLevelControl71::Save(stream) (vtable data references 0x006565D8 / 0x006567D0): run the base-class save 0x005066E0; when it reports success (AL != 0)
// write the dword this+0x261 to the stream and return 1 in AL, else return the base save's EAX.
//
//   uint32_t __thiscall CLevelControl71_Save(void* this, void* stream);    // RET 4; EAX = see below; the second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005066E0(this, stream);                  // __thiscall, one stack argument (RET 4); entered with the caller's EAX (the original never writes EAX before this call)
//   if ((uint8_t)r == 0) return r;                 // `test al,al ; jnz` : failure path: EAX = the callee's EAX, all 32 bits
//   v = *(uint32_t*)(this+0x261);                  // unaligned dword, read AFTER the first call
//   r2 = 0x0042BDC0(stream, v);                    // ZSaveGame_op6_0042BDC0: __thiscall on the STREAM, one stack argument (RET 4); returns its ECX (the stream) in all of EAX
//   return (r2 & 0xFFFFFF00) | 1;                  // `mov al,1` : only AL is written
//
// EAX (R1): 0x005066E0 ends `... mov al,1 ... ret 4` with the upper bits left by its last call (0x005B28D0), so it is called through a naked preload thunk with EAX = entryEax and its result is
// returned unchanged on the failure path; the success path keeps the upper 24 bits of 0x0042BDC0's result (the stream pointer).
// Verified in the function lab (tests/lab/CLevelControl71_Save.cpp): the callee 0x005066E0 is a naked EAX pass-through mock; the original runs through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; push a ; mov eax,eaxIn ; call edx   -- an original __thiscall callee with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall CLC71Save_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl71_Save(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLC71Save_CallThisEax1(h2::resolveCall(0x005066E0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t v = h2::rd<uint32_t>(self, 0x261);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
