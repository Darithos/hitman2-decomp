// FUN_0049ae00 -- 0x0049AE00 -- toggle helper of the eventsbase class that FUN_0049abe0 calls (`mov ecx,esi ; call`): flip the byte flag this+0x7A, then walk the element list at
// [[sys+0x98]+0xAD8] and, for every element whose child (+0x54) has class id 0x200015 at [[child+0xC]+0x23], call 0x005BC450 on the element with the new flag.
//
//   uint32_t __thiscall FUN_0049ae00(void* this);   // plain RET, no stack argument; EAX = [[sys+0x98]+0xAD8] (the list object) when the list is empty, else the result of the last iterator call (virtual 21)
//
//   this[0x7A] = (this[0x7A] == 0);                       // setz al: byte store
//   list = [[g_pSysInterface+0x98]+0xAD8];  elem = [list+8];
//   if (elem == 0) return list;
//   do {                                                  // loop head carries the filler `lea esp,[esp]` (0x0049AE2C, 4 bytes, SKIPPED here)
//       child = [elem+0x54];
//       if (child && *(uint32*)([child+0xC] + 0x23) == 0x200015) 0x005BC450(elem, (uint8)this[0x7A]);   // __thiscall, one stack argument (zero-extended byte), RET 4
//       list = [[g_pSysInterface+0x98]+0xAD8];            // re-read every round (g_pSysInterface 0x006A8C64 too)
//       r = list.vf21(&elem);                             // call [vt+0x54], one stack argument = the address of the local `elem` (4-byte frame slot of the original), writes the next element
//   } while (elem != 0);
//   return r;
//
// Callee-EAX rule: the virtual iterator call's result is returned, so it goes through a naked preload thunk (EAX at the call = the vtable pointer [list], EDX = &elem like the original).
// The receiver is the loaded list object: `receiver unknown slot 21` (0x54 / 4). Local `elem`: the original reserves exactly one dword (`push ecx`), so a 4-byte local is enough.
// pad 0x0049AE2C(4 bytes `lea esp,[esp]`): executed in the original at the loop head, not reproduced.
// Verified in the function lab (tests/lab/FUN_0049ae00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov eax,[ecx] ; mov edx,pElem ; push edx ; call [eax+0x54]
__declspec(naked) uint32_t __stdcall F9AE00_Call21(void* /*list*/, void* /*pElem*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        push edx
        call dword ptr [eax + 0x54]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0049ae00(void* self, void* /*edx*/) {
    const uint8_t flag = h2::rd<uint8_t>(self, 0x7A);
    h2::wr<uint8_t>(self, 0x7A, flag == 0 ? 1 : 0);
    void* list = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    uint32_t elem = h2::rd<uint32_t>(list, 8);
    if (elem == 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(list));
    uint32_t r = 0u;
    do {
        void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(elem));
        void* const child = h2::rdp(e, 0x54);
        if (child != nullptr) {
            void* const cls = h2::rdp(child, 0xC);
            if (h2::rd<uint32_t>(cls, 0x23) == 0x200015u) {
                h2::callThis<uint32_t>(0x005BC450, e, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7A)));
            }
        }
        list = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
        r = F9AE00_Call21(list, &elem);
    } while (elem != 0u);
    return r;
}

} // namespace h2::impl
