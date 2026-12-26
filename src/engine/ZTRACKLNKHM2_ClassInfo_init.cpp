// ZTRACKLNKHM2_ClassInfo_init -- 0x00509260 -- registers the runtime class info (ZTRACKLNKHM2) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006AFB70.
//
//   uint32_t __cdecl ZTRACKLNKHM2_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// The real callee returns the ClassInfo object (its ECX, 0x006AFB70) in EAX and writes EAX before anything else, so it cannot leak the caller's EAX.
//
// callThis(0x0042CE60, 0x006AFB70, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x0068E08C (class name "ZTRACKLNKHM2") a2=0x7B5 (object size) a3=0x00686618 (parent name "ZActor") a4=0x002003E9 (type id) a5=0 a6=0 a7=0x0050CE00 (create routine)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZTRACKLNKHM2_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006AFB70),
                                  0x0068E08Cu, 0x7B5u, 0x00686618u, 0x002003E9u, 0u, 0u, 0x0050CE00u);
}

} // namespace h2::impl
