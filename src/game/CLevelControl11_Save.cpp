// CLevelControl11_Save -- 0x004FAA90 -- CLevelControl11::Save(stream) (c1_1.cpp): run the base save 0x005066E0; when it reports success (AL != 0) write the bytes this+0x262, +0x261, +0x263, +0x264
// (each zero-extended, 0x0042BE00) and the dword this+0x265 (0x0042BDC0) to the stream and return 1 in AL, else return the base save's EAX.
//
//   uint32_t __thiscall CLevelControl11_Save(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005066E0(this, stream);            // __thiscall, one stack argument (RET 4); entered with the caller's EAX; may write only AL (vtable slot 1 family)
//   if ((uint8_t)r == 0) return r;
//   0x0042BE00(stream, byte[this+0x262]);  0x0042BE00(stream, byte[this+0x261]);  0x0042BE00(stream, byte[this+0x263]);  0x0042BE00(stream, byte[this+0x264]);   // __thiscall on the stream, RET 4
//   r2 = 0x0042BDC0(stream, dword[this+0x265]);                                                                                                  // same shape, RET 4
//   return (r2 & 0xFFFFFF00) | 1;            // both writers end in `mov eax,esi` (= the stream), so r2 is the full stream pointer
//
// Callee-EAX: 0x005066E0 through a naked preload thunk (as CLevelControl01_Save). 0x0042BE00 / 0x0042BDC0 write EAX = ECX on their only path (read from their asm). Size 108.
// Verified in tests/lab/CLevelControl11_Save.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall CLC11Save_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl11_Save(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = CLC11Save_CallThisEax1(h2::resolveCall(0x005066E0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x262)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x261)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x263)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x264)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x265));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
