// ZSNDOBJ_SoundVolumetricSource_ClassInfo_init -- 0x004A45D0 -- startup function that fills in the static ClassInfo object of ZSNDOBJ_SoundVolumetricSource by calling 0x00447B50.
//
//   uint32_t __cdecl ZSNDOBJ_SoundVolumetricSource_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original loads ECX itself);
//                                    // EAX = the result of the 0x00447B50 call (the last call before the RET; POP EDI/ESI do not write EAX; nothing touches EAX after it)
//
//   0x00447B50 is a __thiscall with this = 0x006AD140 (the static ClassInfo) and 13 stack dwords (RET 52). In C argument order (lowest stack address first):
//     a1=0x00689944 a2=0x103 a3=0x0 a4=0x00689964 a5=0x00685CC8 a6=0x0 a7=0x15
//     a8..a11 = a 16-byte record passed by value {0x00447B40, 0, 0, 0} (built on the stack by the original: `sub esp,0x10 ; mov edi,esp` + four dword stores)
//     a12=0x0 a13=0x004AB860 (the create routine)
// The record dwords are written by the original BEFORE the call (all four stores precede it), so they are reproduced as four explicit dwords.
// 0x00447B50 writes EAX = ECX (`mov eax,ecx` as its second instruction, never changed afterwards, single RET 52) on its only path, so a plain callThis returns EAX = this
// exactly (full 32 bits); the lab scripts a random EAX to prove the full 32-bit pass-through. Verified in the function lab (tests/lab/ZSNDOBJ_SoundVolumetricSource_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_SoundVolumetricSource_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AD140u),
                                  0x00689944u, 0x103u, 0u, 0x00689964u, 0x00685CC8u, 0u, 0x15u, 0x00447B40u, 0u, 0u, 0u, 0u, 0x004AB860u);
}

} // namespace h2::impl
