// CBriefingMenu_SetObjective -- 0x0052FC20 (briefingmenu.cpp; called from FUN_0052eb30) -- unpack a two-dword record and forward it to the real SetObjective 0x0052FC40.
//
//   uint32_t __thiscall CBriefingMenu_SetObjective(void* this, const uint32_t* rec);    // RET 4; EAX = the callee's EAX
//
//   b = rec[1]; a = rec[0];                                    // `mov edx,[eax+4] ; mov eax,[eax]` (the second dword is read FIRST)
//   return 0x0052FC40(this /*ECX untouched*/, a, b);           // `push edx ; push eax ; call` : __thiscall, 2 stack arguments (RET 8, read in its asm: [esp+0x2c] and [esp+0x30])
//
// PS2 twin: SetObjective(this, rec[0], (char*)rec[1]) (the same shape).
// Callee-EAX: 0x0052FC40 can return without writing EAX (its `jz 0x0052fca5` path when its first argument is 0 returns the caller's EAX, which is that first argument, i.e. `a`), and its other
// exits return the result of a virtual call. EAX at the call is `a` (`mov eax,[eax]` is the last write), so the call goes through a naked preload thunk with EAX = a.
// Verified in the function lab (tests/lab/CBriefingMenu_SetObjective.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall CBriefingMenu_SetObjective_Call2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall CBriefingMenu_SetObjective(void* self, void* /*edx*/, const void* rec) {
    const uint32_t b = h2::rd<uint32_t>(rec, 4);
    const uint32_t a = h2::rd<uint32_t>(rec, 0);
    return CBriefingMenu_SetObjective_Call2(h2::resolveCall(0x0052FC40), ptrBits(self), a, a, b);
}

} // namespace h2::impl
