// ZParamAnim::Save -- 0x004B6670 -- (zparamanim.cpp) save-game writer: clear flag 0x40 of this+8, write the parameter fields to the stream and let the embedded member at this+0x83 save itself.
//
//   uint32_t __thiscall ZParamAnim_Save(void* this, void* stream);    // RET 4; EAX = (result of the member's save & 0xFFFFFF00) | 1
//
//   this[8] &= 0xFFFFFFBF;                                   // (read first, stored back before the first write call)
//   0x0042BE00(stream, (uint8_t) this[0x72]);                // WriteByte;   writers return their ECX = the stream in full (`mov eax,esi`) on every path
//   0x0042BD80(stream, (uint16_t) this[0x148]);              // WriteWord
//   0x0042BDC0(stream, this[0x73]);  0x0042BDC0(stream, this[0x77]);  0x0042BDC0(stream, this[0x7B]);  r = 0x0042BDC0(stream, this[0x7F]);     // WriteDword (unaligned fields)
//   m = this + 0x83;  r2 = m.vf6(stream);                    // slot 6 (0x18) of the vtable stored at this+0x83, ECX = this+0x83, one stack argument; EAX AT THE CALL = r (the last write result)
//   return (r2 & 0xFFFFFF00) | 1;                            // `mov al,1`
//
// Callee-EAX: the slot-6 result reaches EAX, so the call goes through a naked preload thunk (ECX = this+0x83, EAX = r, one stack argument) and the lab mock is a naked pass-through. The
// receiver is the embedded member at this+0x83 (class not named: `receiver unknown slot 6`; the one push is its own argument, RET 4 assumed as the call site pushes one).
// Verified in the function lab (tests/lab/ZParamAnim_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZParamAnim_Save_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZParamAnim_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t b72 = h2::rd<uint8_t>(self, 0x72);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, b72);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x148)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x73));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x77));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7B));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7F));
    const uint32_t vt = h2::rd<uint32_t>(self, 0x83);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 6u * 4u);
    const uint32_t member = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x83u;
    const uint32_t r2 = ZParamAnim_Save_T1(fn, member, r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
