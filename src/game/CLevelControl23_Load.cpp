// CLevelControl23_Load -- 0x004FBA50 -- CLevelControl23::Load(stream) (c2_3.cpp): run the base load 0x005069F0; when it reports success (AL != 0) read six dwords from the stream into this+0x265,
// +0x269, +0x26D, +0x271, +0x275, +0x279 (0x0042BDE0, destination pointer) and the item at this+0x27D (0x0042BE20) and return 1 in AL, else return the base load's EAX.
//
//   uint32_t __thiscall CLevelControl23_Load(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005069F0(this, stream);            // __thiscall, one stack argument (RET 4); entered with the caller's EAX; may write only AL
//   if ((uint8_t)r == 0) return r;
//   0x0042BDE0(stream, this+0x265); ... (this+0x269, +0x26D, +0x271, +0x275, +0x279); r2 = 0x0042BE20(stream, this+0x27D);   // __thiscall on the stream, ONE stack argument, RET 4, each ends in `mov eax,esi` (full write)
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x005069F0 through a naked preload thunk (as CLevelControl01_Save). Size 128. Verified in tests/lab/CLevelControl23_Load.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall CLevelControl23_Load_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl23_Load(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLevelControl23_Load_CallThisEax1(h2::resolveCall(0x005069F0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t p = reinterpret_cast<uint32_t>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x265);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x269);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x26D);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x271);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x275);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x279);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x27D);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
