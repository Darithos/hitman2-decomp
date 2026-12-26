// FUN_005efc00 -- 0x005EFC00 -- walk a chain of linked objects (sound.cpp): start at a1.vf9(), follow vf9() until an object answers vf115(0x100021) with a non-zero AL or the object equals the
// engine's current one ([[g_pSysInterface]+0x98]+0xAD8); return the object reached.
//
//   uint32_t __stdcall FUN_005efc00(void* a1);          // RET 4; ECX is NOT read (loaded from the stack argument first); EAX = ESI = the object reached, in full
//
//   s = a1.vf9();                                        // call [vtbl+0x24], thiscall, no argument; EAX at the call = the vtable pointer
//   if (s != [[[0x006A8C64]]+0x98]+0xAD8) {              // g_pSysInterface re-read from the global (the original loads it through the rdata cell 0x006643D8 = &g_pSysInterface)
//       for (;;) {
//           if (s.vf115(0x100021) & 0xFF) break;         // call [vtbl+0x1CC], one stack argument, only AL is tested
//           s = s.vf9();                                 // call [vtbl+0x24]
//           if (s == [[[0x006A8C64]]+0x98]+0xAD8) break;
//       }
//   }
//   return s;
//
// Receiver classes are not fixed (objects reached through the chain), slots read from the loaded object's own vtable. Callee-EAX rule: vf9's result reaches EAX through ESI, so every vf9
// call goes through a naked thunk entering the callee with EAX = the vtable pointer ([obj], as the original's `mov eax,[ecx]`). Global read: 0x006A8C64 (declared in the lab test).
// Verified in the function lab (tests/lab/FUN_005efc00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; call [eax+0x24] ; ret 4
__declspec(naked) uint32_t __stdcall F5efc00_Call9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
inline uint32_t F5efc00_Target() {
    void* sys = h2::gp(0x006A8C64);
    void* eng = h2::rdp(sys, 0x98);
    return h2::rd<uint32_t>(eng, 0xAD8);
}
} // namespace

uint32_t __fastcall FUN_005efc00(void* /*ecx*/, void* /*edx*/, void* a1) {
    uint32_t s = F5efc00_Call9(a1);
    if (s == F5efc00_Target()) return s;
    for (;;) {
        const uint32_t al = h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(s)), 115, 0x100021u) & 0xFFu;
        if (al != 0u) return s;
        s = F5efc00_Call9(reinterpret_cast<void*>(static_cast<uintptr_t>(s)));
        if (s == F5efc00_Target()) return s;
    }
}

} // namespace h2::impl
