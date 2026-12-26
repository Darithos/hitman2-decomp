// CCheckVisible_AddSeerObject -- 0x0048E9A0 -- CCheckVisible::AddSeerObject(uint seer, uint object) (checkvisible.cpp): mark the (seer, object) pair visible-pending the first time it is added and store a
// 14-bit timestamp (the system time scaled by 0x19000 and shifted down) in the pair's status word.
//
//   uint32_t __thiscall CCheckVisible_AddSeerObject(void* this, uint32_t seer, uint32_t object);     // RET 8; EAX = the pair's index on the early exit, else the new 16-bit status word (upper bits 0)
//
//   idx = seer * 0xD8 + object;   w = (uint16*)(this + 0x6DE + idx*2);                    // the status words: 0xD8 per seer; this+0x6DE is the table base (also seen as +0x6E0 in the PS2 build)
//   s = *w (zero-extended);
//   if (s & 0x8000) return idx;                                                            // `shr ecx,0xf ; test cl,1 ; jnz exit`: EAX = idx (the value `imul/add` left in EAX)
//   s = (s & 0x3FFF) | 0x8000;  *w = (uint16)s;                                            // flag "added", the 14-bit time field cleared
//   t = (int64)(int32)[g_pSysInterface + 0x38] * 0x19000;                                  // `cdq ; push 0 ; push 0x19000 ; push edx ; push eax ; call 0x005A2380` = __allmul(lo, hi, 0x19000, 0) -> EDX:EAX
//   t = t >> 10 (arithmetic, 64-bit);  r = (int32)lo32(t) >> 10;                           // `mov ecx,10 ; call 0x005A2350` (__allshr, EDX:EAX by CL) then `sar eax,0xa`: the shift happens TWICE
//   e = ((r ^ s) & 0x3FFF) ^ s;   *w = (uint16)e;   return e;                              // replaces the low 14 bits of s by those of r
//
// The two CRT helpers are pure integer code (no memory, no globals, 0x005A2380 is __stdcall RET 0x10 with four dword args, 0x005A2350 takes CL in ECX and EDX:EAX, no stack arg and no ECX use besides CL):
// the lab does NOT mock them (both sides run the real code, so the arithmetic itself is checked). The second shift goes through a naked thunk that loads ECX = 10, EAX, EDX like the original.
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), read once on the full path; the early exit reads no global. x87: none. Callers: none direct (vtable slot only).
// PS2 twin: same shape. No virtual call.
// Verified in the function lab (tests/lab/CCheckVisible_AddSeerObject.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// eax:edx = (edx:eax) >> cl (arithmetic) through the CRT helper: mov eax,lo ; mov edx,hi ; mov ecx,10 ; call 0x005A2350   (returns the low dword in EAX)
__declspec(naked) uint32_t __stdcall CCVASO_Sar10(uint32_t /*lo*/, uint32_t /*hi*/) {
    __asm {
        push ebx
        mov  ebx, 0x005A2350
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        mov  ecx, 10
        call ebx
        pop  ebx
        ret  8
    }
}
} // namespace

uint32_t __fastcall CCheckVisible_AddSeerObject(void* self, void* /*edx*/, uint32_t seer, uint32_t object) {
    const uint32_t idx = seer * 0xD8u + object;
    const uint32_t off = 0x6DEu + idx * 2u;
    uint32_t s = h2::rd<uint16_t>(self, off);
    if (((s >> 15) & 1u) != 0u) return idx;
    s = (s & 0x3FFFu) | 0x8000u;
    h2::wr<uint16_t>(self, off, static_cast<uint16_t>(s));
    const uint32_t lo = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38);
    const uint32_t hi = static_cast<uint32_t>(static_cast<int32_t>(lo) >> 31);
    const uint64_t t = h2::callStd<uint64_t>(0x005A2380, lo, hi, 0x19000u, 0u);
    const uint32_t shifted = CCVASO_Sar10(static_cast<uint32_t>(t), static_cast<uint32_t>(t >> 32));
    const uint32_t r = static_cast<uint32_t>(static_cast<int32_t>(shifted) >> 10);
    const uint32_t e = ((r ^ s) & 0x3FFFu) ^ s;
    h2::wr<uint16_t>(self, off, static_cast<uint16_t>(e));
    return e;
}

} // namespace h2::impl
