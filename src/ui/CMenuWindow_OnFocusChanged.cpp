// CMenuWindow_OnFocusChanged -- 0x0054CC60 -- (mainmenu.cpp) vtable method of CMenuWindow and its subclasses (about 25 data references, first 0x00659BA0; direct callers FUN_00556B00
// 0x00556C19 / 0x00556C46 and OnFocusChanged 0x00547FF8: `push a2 ; push a1 ; mov ecx,esi ; call`): when a2 is non-zero, resolve the geom reference a2 through the engine object
// (g_pSysInterface->0x98, 0x00424330) and hand the result to 0x0054C9D0(geom, 1); return 0 in AL.
//
//   uint32_t __thiscall CMenuWindow_OnFocusChanged(void* this, uint32_t a1 /*unused*/, uint32_t a2);   // RET 8; EAX = see below
//
//   if (a2 != 0) {
//       geom = 0x00424330(g_pSysInterface->0x98, a2);      // g_pSysInterface = 0x006A8C64, read once; __thiscall, one stack argument (RET 4), writes all of EAX on every path (checked)
//       r = 0x0054C9D0(this, geom, 1);                     // __thiscall, two stack arguments (RET 8): `push 1 ; push eax(geom)`, so geom is the FIRST argument
//   }
//   return a2 ? (r & 0xFFFFFF00) : 0;                      // `xor al,al`: with a2 == 0 EAX is a2 = 0 (`mov eax,[esp+8]`), else EAX = the 0x0054C9D0 result with AL cleared
//
// Callee-EAX (R1): 0x0054C9D0 begins with `mov eax,[ecx]`, so its result does not depend on the EAX it is entered with (the 0x00424330 result); no preload thunk is needed.
// Verified in the function lab (tests/lab/CMenuWindow_OnFocusChanged.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMenuWindow_OnFocusChanged(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    if (a2 == 0u) return 0u;
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, engine, a2);
    const uint32_t r = h2::callThis<uint32_t>(0x0054C9D0, self, geom, 1u);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
