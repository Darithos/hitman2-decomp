// ZHitmanActionAttachBomb_NotifyActors -- 0x00523020 -- ZHitmanActionAttachBomb (zhitman2actions.cpp): look up an object by name through the engine and notify it. Static helper (no `this`:
// ECX is never read; one caller, ZHitmanActionAttachBomb::CallBack at 0x00522FDD).
//
//   uint32_t __fastcall ZHitmanActionAttachBomb_NotifyActors(void* /*ecx*/, void* /*edx*/);   // plain RET, no stack argument; EAX = 0 (nothing found) or the slot-74 result in full
//
//   sys = [0x006A8C64];  holder = [[sys + 0x98] + 0xAD8];  vt = holder[0];
//   o = holder->vf144(0x006864E0, 0);              // call [vt+0x240]: pushes 0 then 0x006864E0 (C order: 0x006864E0, 0), RET 8; EAX at the call = sys (the pointer loaded from the global)
//   if (o == 0) return 0;                          // `test esi,esi ; jz` with EAX = ESI = 0
//   sys = [0x006A8C64] (re-read);  vt2 = o[0];
//   id = [[sys + 0x98]]->0x004206E0(0x00690380, 0, 0x006902F8, 0x0000036F);     // RegisterZMsg, __thiscall, RET 0x10 (4 arguments, the pushes of the two zeros before them belong to the next call)
//   return o->vf74(id, 0, 0);                      // call [vt2+0x128]: THREE stack arguments (id on top, then the two zeros pushed before the 0x4206E0 pushes), RET 0xC; EAX = id at the call
//
// Nested-call shape: the first two `push 0` of the 0x4206E0 call sequence are NOT its arguments (0x4206E0 ends in RET 0x10 = 4 arguments): they stay on the stack and become arguments 2 and 3 of the
// slot-74 call (the original's frame would be unbalanced otherwise). Callee-EAX: both virtual calls are of unknown classes and go through naked preload thunks (EAX = sys / id at the call); 0x004206E0
// starts with `mov eax,fs:[0]` (writes EAX), a plain call keeps its result.
// Globals: 0x006A8C64 (pointer, read twice, unchecked).
// Verified in the function lab (tests/lab/ZHitmanActionAttachBomb_NotifyActors.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,holder ; mov edx,vt ; mov eax,eaxPre ; push 0 ; push 0x006864E0 ; call [edx+0x240]       (the callee pops its 8 bytes)
__declspec(naked) uint32_t __stdcall NotifyActors_Call240(void* /*holder*/, uint32_t /*vt*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push 0x006864E0
        call dword ptr [edx + 0x240]
        ret  12
    }
}
// mov ecx,o ; mov edx,vt ; mov eax,id ; push 0 ; push 0 ; push eax ; call [edx+0x128]       (the callee pops its 12 bytes)
__declspec(naked) uint32_t __stdcall NotifyActors_Call128(void* /*o*/, uint32_t /*vt*/, uint32_t /*id*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push 0
        push eax
        call dword ptr [edx + 0x128]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionAttachBomb_NotifyActors(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const holder = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    const uint32_t vt = h2::rd<uint32_t>(holder, 0);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(NotifyActors_Call240(holder, vt, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)))));
    if (o == nullptr) return 0u;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt2 = h2::rd<uint32_t>(o, 0);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x00690380u, 0u, 0x006902F8u, 0x0000036Fu);
    return NotifyActors_Call128(o, vt2, id);
}

} // namespace h2::impl
