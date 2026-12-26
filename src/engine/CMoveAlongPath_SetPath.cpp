// CMoveAlongPath_SetPath -- 0x00597390 -- movealongpath.cpp: SetPath by object id: look the path object up in the engine (id -> object) and attach it with 0x005972E0.
//
//   uint32_t __thiscall CMoveAlongPath_SetPath(void* this, uint32_t pathId, uint32_t startArg);     // RET 8
//
//   if (pathId == 0) return 0;                                  // EAX = the argument (`mov eax,[esp+4]`), which is zero here: all of EAX
//   eng = [[g_pSysInterface 0x006A8C64] + 0x98];                // the global is read AFTER the test
//   r1  = 0x00424330(eng, pathId);                              // __thiscall, RET 4 (tail jump to 0x00428470, which writes ALL of EAX on every path)
//   return 0x005972E0(this, r1, startArg);                      // __thiscall, RET 8; pushed as (r1, startArg); entered with EAX = r1 (`push eax` leaves EAX untouched): that function returns the
//                                                               //   ENTRY EAX when r1 is null, so the call goes through a naked preload thunk and its EAX is the result
//
// Global: 0x006A8C64 (pointer, read once). ESI = this is kept across the calls. Verified in the function lab (tests/lab/CMoveAlongPath_SetPath.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push p2 ; push p1 ; call edx    -- an original __thiscall callee with two stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CMoveAlongPath_SetPath_CallEax2(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*p1*/, uint32_t /*p2*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall CMoveAlongPath_SetPath(void* self, void* /*edx*/, uint32_t pathId, uint32_t startArg) {
    if (pathId == 0u) return 0u;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, eng, pathId);
    return CMoveAlongPath_SetPath_CallEax2(h2::resolveCall(0x005972E0), self, r1, r1, startArg);
}

} // namespace h2::impl
