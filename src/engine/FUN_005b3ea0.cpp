// FUN_005b3ea0 -- 0x005B3EA0 -- (zstring.cpp) apply a2 to every element of a holder found by a lookup: h = this.vf3(a1); if (!h) return false; obj = [h]; walk obj's elements and call vf4(a2) on each.
//
//   uint32_t __thiscall FUN_005b3ea0(void* this, uint32_t a1, uint32_t a2);    // RET 8; EAX = 0 (h == 0), else (EAX_last & 0xFFFFFF00) | 1  (`mov al,1`; EAX_last = h or the last slot-20 result)
//
//   h = this.vf3(a1);                       // call [vt+0xC], one stack argument; EAX at the call = the vtable pointer ([ecx]) -> naked preload thunk; the result is tested whole
//   if (!h) return 0;                       // `xor al,al` with EAX = 0
//   obj = [h];  if (!obj) return (h & ~0xFF) | 1;
//   obj.vf18(&it);                          // call [vt+0x48], one stack argument = the 12-byte frame slot `it` (R2: the original reserves 0xC bytes; the mock writes all 12)
//   e = obj.vf20(&it);                      // call [vt+0x50]; EAX at the call = obj's vtable pointer -> preload thunk (also in the loop)
//   if (it[0] == 0) return (e & ~0xFF) | 1;
//   do { e.vf4(a2);                         // call [vt+0x10], one stack argument; the result is overwritten before it reaches EAX
//        e = obj.vf20(&it); } while (it[0] != 0);      // `obj` is re-read from [h] before each slot-20 call (`mov ecx,[esi]`)
//   return (e & ~0xFF) | 1;
//
// Slots: 3, 18, 20, 4 (0xC / 0x48 / 0x50 / 0x10 over 4) of objects whose class is not named here: receiver unknown slot 3 / 18 / 20 / 4 (wide mixed-pop sets, the central audit decides).
// The original keeps `lea ecx,[ecx]` (3 bytes at 0x005B3EDD) as loop alignment filler: pad 005B3EDD(3 bytes, skipped).
// Verified in the function lab (tests/lab/FUN_005b3ea0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push a1 ; call [eax+0xC]      EAX = the vtable pointer at the call
__declspec(naked) uint32_t __stdcall FUN_005b3ea0_Call3(void* /*this*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC]
        ret  8
    }
}
// mov ecx,[esi] ; mov eax,[ecx] ; lea edx,[it] ; push edx ; call [eax+0x50]   (obj = [h], EAX = obj's vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005b3ea0_Call20(void* /*obj*/, uint32_t* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b3ea0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t it[3];                                     // the original's 0xC-byte frame slot
    const uint32_t h = FUN_005b3ea0_Call3(self, a1);
    if (h == 0) return 0u;
    uint32_t e = h;
    void* obj = h2::rdp(reinterpret_cast<void*>(h), 0);
    if (obj != nullptr) {
        h2::vcall<uint32_t>(obj, 0x48 / 4, it);
        obj = h2::rdp(reinterpret_cast<void*>(h), 0);
        e = FUN_005b3ea0_Call20(obj, it);
        if (it[0] != 0) {
            do {
                h2::vcall<uint32_t>(reinterpret_cast<void*>(e), 0x10 / 4, a2);
                obj = h2::rdp(reinterpret_cast<void*>(h), 0);
                e = FUN_005b3ea0_Call20(obj, it);
            } while (it[0] != 0);
        }
    }
    return (e & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
