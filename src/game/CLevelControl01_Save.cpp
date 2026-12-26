// CLevelControl01_Save -- 0x004F92E0 -- CLevelControl01::Save(stream) (c0_1.cpp): run the base save 0x005066E0; when it reports success (AL != 0) write the sub-objects this+0x26C and this+0x318
// (0x0042BFF0, destination pointer) and the byte this+0x267 zero-extended (0x0042BE00, value) to the stream and return 1 in AL, else return the base save's EAX.
//
//   uint32_t __thiscall CLevelControl01_Save(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005066E0(this, stream);            // __thiscall, one stack argument (RET 4); entered with the caller's EAX; may write only AL
//   if ((uint8_t)r == 0) return r;
//   0x0042BFF0(stream, this+0x26C);  0x0042BFF0(stream, this+0x318);  r2 = 0x0042BE00(stream, (uint32_t)byte[this+0x267]);   // __thiscall on the stream, one stack argument each
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x005066E0 through a naked preload thunk (as CLevelControl71_Save). Verified in tests/lab/CLevelControl01_Save.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall CLC01Save_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl01_Save(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLC01Save_CallThisEax1(h2::resolveCall(0x005066E0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BFF0, stream, p + 0x26C);
    h2::callThis<uint32_t>(0x0042BFF0, stream, p + 0x318);
    const uint32_t v = h2::rd<uint8_t>(self, 0x267);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE00, stream, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
