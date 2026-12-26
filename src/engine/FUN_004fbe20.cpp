// FUN_004fbe20 -- 0x004FBE20 -- level-script method (c2_3phonemobile.cpp): decode the value passed in ECX-argument form into this+0x72, then register the string "rPhoneMobile" with the
// scene's com object through its virtual slot 24.
//
//   uint32_t __thiscall FUN_004fbe20(void* this, void* a1, void* a2);   // RET 8; a1 is never read; a2 is the ECX of the decoder call; EAX = the slot-24 call's EAX
//
//   [this+0x72] = 0x005C1430(a2);                                       // __thiscall, plain RET, no stack argument; ECX = a2 (the second stack argument); EAX = EDX on every path
//   com  = 0x00422270([[0x006A8C64]+0x98]);                              // `lea eax,[ecx+0x1C4B]`, no stack argument
//   vt   = [com];                                                       // read before the next calls (the original's EBX)
//   ref  = 0x00424310([[0x006A8C64]+0x98], [this+0x6E]);                 // GeomPtrToRef: __thiscall, ONE stack argument (jmp 0x004283E0, RET 4); `push 0x10` BEFORE it is NOT its argument
//   return com->vf24(0x0068CD60, ref, 0x10);                             // call [vt+0x60]: THREE stack arguments (0x68CD60, ref, 0x10), RET 12 (as src/engine/CMapIconDraw_create.cpp)
//
// NESTED-CALL TRAP: `push 0x10 ; push ecx ; call 0x00424310` gives 0x00424310 only the pushed ECX; the 0x10 is the last argument of the slot-24 call. Callee-EAX: the slot-24 result is
// returned and a subclass may leave EAX untouched: naked thunk with ECX = com, EAX = ref (EAX at the call is the 0x00424310 result), EDX = the vtable read earlier (the original's EBX).
// Globals: 0x006A8C64 (pointer, unchecked), read twice (before 0x00422270 and again before 0x00424310). No direct caller (vtable slot only): convention from the asm (`ret 8`).
// Verified in tests/lab/FUN_004fbe20.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,com ; mov edx,vt ; mov eax,ref ; push 0x10 ; push eax ; push 0x68CD60 ; call [edx+0x60]       (RET 12 callee)
__declspec(naked) uint32_t __stdcall FUN_004fbe20_Call24(void* /*com*/, uint32_t /*vt*/, uint32_t /*ref*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0x10
        push eax
        push 0x0068CD60
        call dword ptr [edx + 0x60]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004fbe20(void* self, void* /*edx*/, uint32_t /*a1*/, void* a2) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, a2));
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = h2::callThis<void*>(0x00422270, eng1);
    const uint32_t key = h2::rd<uint32_t>(self, 0x6E);
    void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t vt = h2::rd<uint32_t>(com, 0);
    void* const eng2 = h2::rdp(sys2, 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng2, key);
    return FUN_004fbe20_Call24(com, vt, ref);
}

} // namespace h2::impl
