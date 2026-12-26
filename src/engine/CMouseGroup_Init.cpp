// CMouseGroup_Init -- 0x004BE360 -- CMouseGroup::Init(ZWINGROUP*, DBREAD&) (winsys.cpp; slot of the vtable 0x0064FF40 that the constructor 0x004BE66F stores into [this]: (0x0064FFC0-0x0064FF40)/4 = slot 32):
// forward the second argument to CMouseGroup::Setup (0x004BE390).
//
//   uint32_t __thiscall CMouseGroup_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of Setup (the last call), see below
//
//   return 0x004BE390(this, a2);      // `mov eax,[esp+8] ; push eax ; call 0x004BE390 ; ret 8` : __thiscall, one stack argument (RET 4); a1 is ignored
//
// Callee-EAX: 0x004BE390 ends `call [esi+0x234] ; or [edi+0x30],0x400 ; ... ret 4`: its EAX is the result of a virtual call (any class), which may leave EAX untouched, so the original's
// EAX at the call (= a2, `mov eax,[esp+8]`) can come back. The call goes through a naked preload thunk (ECX = this, EAX = a2) and the lab mocks 0x004BE390 with a naked pass-through.
// Verified in the function lab (tests/lab/CMouseGroup_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, v ; push eax ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) entered with EAX = the argument.
__declspec(naked) uint32_t __stdcall CMouseGroup_Init_Call4(uintptr_t fn, uint32_t ecxv, uint32_t v) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CMouseGroup_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    return CMouseGroup_Init_Call4(h2::resolveCall(0x004BE390), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a2);
}

} // namespace h2::impl
