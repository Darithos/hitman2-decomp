// ZWINGROUP_MainMenu_ClassInfo_init -- 0x0054CD20 -- registers the runtime class info (ZWINGROUP_MainMenu) by calling the ClassInfo constructor 0x00447B50 on the static object 0x006B0660.
//
//   uint32_t __cdecl ZWINGROUP_MainMenu_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites them)
//
// EAX = whatever 0x00447B50 (__thiscall, RET 52 = 13 stack dwords) returns: it is the last thing the original does before POP/POP/RET.
//   (0x00447B50 is straight-line code that starts with `mov eax,ecx` and never touches EAX again: it always writes EAX, = this = the static object.)
//
// callThis(0x00447B50, 0x006B0660, a1..a13) with, in C argument order (the original pushes them in reverse):
//   a1=0x006928DC a2=0xC6 a3=0 a4=0x00684590 a5=0x0068AA9C a6=0x1 a7=0x23
//   a8..a11 = the 16-byte by-value block {0x00447B40, 0, 0, 0} (SUB ESP,0x10 then four stores, copied inline on the stack)
//   a12=0 a13=0x0054E200
// Nothing else is written or read; ESI/EDI are only saved and restored. Verified in the function lab (tests/lab/ZWINGROUP_MainMenu_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINGROUP_MainMenu_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006B0660),
                                  0x006928DCu, 0xC6u, 0u, 0x00684590u, 0x0068AA9Cu, 0x1u, 0x23u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0054E200u);
}

} // namespace h2::impl
