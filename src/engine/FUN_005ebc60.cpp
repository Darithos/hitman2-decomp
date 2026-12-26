// FUN_005ebc60 -- 0x005EBC60 -- runtime_signature.cpp: serialise the four tables of the runtime-signature object into one freshly allocated block.
//
//   void* __thiscall FUN_005ebc60(Obj* this, uint32_t* a1);   // RET 4; ECX = this (`mov ebx,ecx`); EAX = the new block on every path (`mov eax,[esp+0x28]`)
//
//   P = this->[+0x4A00]  (the signature data object);  A = P[+0x11E9], B = P[+0x11ED], C = P[+0x11F1], D = P[+0x11F5] (dword counts)
//   sizes: s1 = A*0xA4, s2 = C*12, s3 = B*8, s4 = D*4 ;  total = 0x10 + s1 + s2 + s3 + s4
//   buf = 0x005D4FD0(total)                                    (allocator, __cdecl, ONE stack argument: the caller pops it with `add esp,4` at 0x005EBD5F, no call in between)
//   buf[0] = A ; buf[1] = C ; buf[2] = B ; buf[3] = D          (header, 16 bytes)
//   copy s1 bytes from P[+0x11F9] to buf+0x10 ; s2 bytes from P[+0x11FD] ; s3 bytes from P[+0x1201] ; s4 bytes from P[+0x1205]   (`rep movsd` + `rep movsb`, back to back)
//   *a1 = total ;  return buf
//
// P (this+0x4A00) is re-read before every copy exactly as the original does. All the sizes are multiples of four, so the `rep movsb` tails copy 0 bytes (they are executed with ECX = 0).
// leftover push at 0x005EBCB3 consumed by 0x005EBD5F: no call in between, so it is one plain __cdecl call here.
// Verified in the function lab (tests/lab/FUN_005ebc60.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* Src(void* self, unsigned off) {
    return h2::rdp(h2::rdp(self, 0x4A00), off);
}
inline uint32_t Fld(void* self, unsigned off) {
    return h2::rd<uint32_t>(h2::rdp(self, 0x4A00), off);
}
} // namespace

void* __fastcall FUN_005ebc60(void* self, void* /*edx*/, uint32_t* a1) {
    const uint32_t a = Fld(self, 0x11E9);
    const uint32_t b = Fld(self, 0x11ED);
    const uint32_t c = Fld(self, 0x11F1);
    const uint32_t d = Fld(self, 0x11F5);
    const uint32_t s1 = a * 0xA4u;
    const uint32_t s2 = c * 12u;
    const uint32_t s3 = b * 8u;
    const uint32_t s4 = d * 4u;
    const uint32_t total = s4 + s3 + s2 + s1 + 0x10u;
    uint8_t* const buf = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005D4FD0, total)));
    h2::wr<uint32_t>(buf, 0, a);
    h2::wr<uint32_t>(buf, 4, c);
    h2::wr<uint32_t>(buf, 8, b);
    h2::wr<uint32_t>(buf, 12, d);
    uint8_t* dst = buf + 0x10;
    std::memcpy(dst, Src(self, 0x11F9), s1);
    dst += s1;
    std::memcpy(dst, Src(self, 0x11FD), s2);
    dst += s2;
    std::memcpy(dst, Src(self, 0x1201), s3);
    dst += s3;
    std::memcpy(dst, Src(self, 0x1205), s4);
    *a1 = total;
    return buf;
}

} // namespace h2::impl
