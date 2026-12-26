// CActionController_Init -- 0x00488CD0 -- CActionController::Init(ZLIST*, DBREAD&) (action.cpp): looks a value up in the scene database and stores it in the controller.
//
//   uint32_t __thiscall CActionController_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; the two stack arguments are never read; EAX = the result of the virtual call (full EAX)
//
// db  = 0x00422270([g_pSysInterface+0x98]);                  // __thiscall, no stack arg (`lea eax,[ecx+0x1C4B]`, a pure getter: db = engine + 0x1C4B); result is the receiver below
// local = 0;
// r = db->vf[0x88/4 = 34](0x00684EB4, &local);               // 2 stack args (RET 8 assumed from the two pushes, the receiver class is not known); EAX = db at the call
// [this+0x76] = local;  [this+0x72] = 0;
// return r;                                                   // the vcall's EAX is not overwritten afterwards
// Callee-EAX: the virtual callee may return without writing EAX, so the call goes through a naked preload thunk (EAX = db at the call).
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked). `local` is the 4-byte frame slot (`push ecx`) of the original.
// Verified in tests/lab/CActionController_Init.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,db ; mov eax,db ; mov edx,[ecx] ; push &local ; push 0x684EB4 ; call [edx+0x88]   (EAX = db at the call)
__declspec(naked) uint32_t __stdcall CAI_Call34(void* /*db*/, uint32_t* /*local*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        push 0x00684EB4
        call dword ptr [edx + 0x88]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CActionController_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const db = h2::callThis<void*>(0x00422270, engine);
    uint32_t local = 0;
    const uint32_t r = CAI_Call34(db, &local);
    h2::wr<uint32_t>(self, 0x76, local);
    h2::wr<uint32_t>(self, 0x72, 0u);
    return r;
}

} // namespace h2::impl
