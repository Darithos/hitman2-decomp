// ZMusicControl_SendMessage -- 0x004AA3B0 -- vtable method of ZMusicControl: resolve the stored geometry reference to an object and forward (a1, a2, 0) to its vf70 (SendCommand).
//
//   uint32_t __thiscall ZMusicControl_SendMessage(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0 without a target, else the vf70 result (see below)
//
//   ref = dword[this+0x122];                                          // unaligned dword
//   obj = ([g_pSysInterface+0x98])->0x00424330(ref);                  // GeomRefToPtr: __thiscall, one stack argument, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, RET 4); g_pSysInterface is a
//                                                                     // global pointer read unchecked, its field +0x98 is the engine object
//   if (obj == 0) return 0;                                           // `test eax,eax ; jz` leaves EAX = 0 (all of EAX: the callee's result was 0)
//   return obj->vf70(a1, a2, 0);                                      // `push 0 ; push a2 ; push a1 ; mov ecx,eax ; call [edx+0x118]`: three stack arguments, RET 12 (0x0043E4A0)
//
// Callee-EAX: the vf70 receiver is a pointer loaded from the game (any class), so the call goes through a naked preload thunk that enters the callee with the original's registers:
// ECX = obj AND EAX = obj (`mov ecx,eax` leaves EAX = obj), EDX = the vtable. The result of 0x00424330 reaches EAX only as 0 (the JZ path), and the callee writes all of EAX
// (`mov eax,[eax+0x54]` / `xor eax,eax` after 0x00428400 returned null, RET 4), which the test mocks as a full value.
// Convention: vtable data slot only (0x0064D9CC), asm-derived (`mov eax,[ecx+0x122]`, `[esp+4]` / `[esp+8]` after the call, `ret 8`).
// Verified in the function lab (tests/lab/ZMusicControl_SendMessage.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[ecx] ; push 0 ; push a2 ; push a1 ; call [edx+0x118]   (EAX = obj at the call, as after `mov ecx,eax`)
__declspec(naked) uint32_t __stdcall SM_CallVf70(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push 0
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x118]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMusicControl_SendMessage(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t ref = rd<uint32_t>(self, 0x122);
    void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, engine, ref)));
    if (obj == nullptr) return 0u;
    return SM_CallVf70(obj, a1, a2);
}

} // namespace h2::impl
