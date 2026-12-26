// CLevelControl01_Load -- 0x004F9330 -- CLevelControl01::Load(stream) (c0_1.cpp): run the base load 0x005069F0; when it reports success (AL != 0) read this+0x26C and this+0x318 (0x0042C010) and
// the byte this+0x267 (0x0042BE20) from the stream and return 1 in AL, else return the base load's EAX.
//
//   uint32_t __thiscall CLevelControl01_Load(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005069F0(this, stream);            // __thiscall, one stack argument (RET 4); entered with the caller's EAX (never written before the call); writes only AL on some paths
//   if ((uint8_t)r == 0) return r;
//   0x0042C010(stream, this+0x26C);  0x0042C010(stream, this+0x318);  r2 = 0x0042BE20(stream, this+0x267);   // __thiscall on the stream, one stack argument each (RET 4)
//   return (r2 & 0xFFFFFF00) | 1;            // `mov al,1`
//
// Callee-EAX: 0x005069F0 through a naked preload thunk with EAX = entryEax (as CLevelControl71_Load). Verified in tests/lab/CLevelControl01_Load.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; push a ; mov eax,eaxIn ; call edx   -- an original __thiscall callee with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall CLC01Load_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl01_Load(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLC01Load_CallThisEax1(h2::resolveCall(0x005069F0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042C010, stream, p + 0x26C);
    h2::callThis<uint32_t>(0x0042C010, stream, p + 0x318);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x267);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
