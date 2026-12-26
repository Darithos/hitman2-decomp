// FUN_005b1c50 -- 0x005B1C50 -- ccom.cpp: pack a message (header + two payloads) into a stack buffer and hand it to 0x005B1CC0 (a method of the same object).
//
//   uint32_t __thiscall FUN_005b1c50(CCom* this, const void* a, uint32_t n1, uint32_t tag, uint32_t n2, const void* b);    // RET 0x14; EAX = the callee's result, in full
//
//   buf = alloca((n1 + n2 + 12 + 3) & ~3)                       (`lea eax,[ebx+eax+0xc]; add eax,3; and eax,-4; call 0x005A1750` = the stack probe; ESP = buf afterwards)
//   buf[0x0C .. +n1) = a[0 .. n1)  (`rep movsd` n1/4 dwords then `rep movsb` n1&3);  buf[0x0C + n1 .. +n2) = b[0 .. n2);
//   buf->4 = tag;  buf->8 = n2;  buf->0 = n1;
//   return 0x005B1CC0(this, buf);                                (__thiscall, RET 4; EAX at the call = buf, so a callee path that leaves EAX untouched returns the STACK pointer buf:
//                                                                 naked preload thunk enters the callee with EAX = ECX-independent buf)
//
// R2: the frame the callee may write is the whole allocated region (size above), same as the original. The source buffers are copied forward dword-wise then byte-wise (std::memcpy here: the
// sources are never the stack buffer). Verified in the function lab (tests/lab/FUN_005b1c50.cpp: the mock of 0x005B1CC0 hashes the packed message and normalises "EAX == buf"). Not hooked.
#include <cstdint>
#include <cstring>
#include <malloc.h>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = this, EAX = eaxIn, one stack argument (buf), callee RET 4: mov edx,fn ; call edx
__declspec(naked) uint32_t __stdcall FUN_005b1c50_CallEax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005b1c50(void* self, void* /*edx*/, const void* a, uint32_t n1, uint32_t tag, uint32_t n2, const void* b) {
    const uint32_t size = (n1 + n2 + 0x0Cu + 3u) & 0xFFFFFFFCu;
    uint8_t* const buf = static_cast<uint8_t*>(_alloca(size));
    std::memcpy(buf + 0x0C, a, n1);
    std::memcpy(buf + 0x0C + n1, b, n2);
    h2::wr<uint32_t>(buf, 0x04, tag);
    h2::wr<uint32_t>(buf, 0x08, n2);
    h2::wr<uint32_t>(buf, 0x00, n1);
    const uint32_t bp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
    return FUN_005b1c50_CallEax(h2::resolveCall(0x005B1CC0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), bp, bp);
}

} // namespace h2::impl
