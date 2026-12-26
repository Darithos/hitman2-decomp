// CIngameMenu_HideConfirmationDialog -- 0x00544C90 (ingamemenu.cpp; non-virtual, called from OnCommand at 0x005443DF) -- reset the menu's GUI object after a confirmation dialog and clear the dialog id.
//
//   uint32_t __thiscall CIngameMenu_HideConfirmationDialog(void* this);    // plain RET, no stack argument; EAX = the result of the last virtual call (slot 185), all of EAX
//
//   g = this->vf33();                                    // call [vt+0x84], slot 33 of CIngameMenu's stored vtable 0x0065B578 (target 0x00530EB0), no stack argument
//   v = *(uint32_t*)(this + 0x6E);
//   buf[2] = { v, v };                                   // two dwords pushed by `push ecx ; push ecx` (the frame is 8 bytes)
//   vt = [g];                                            // kept in EBX across the next call
//   0x004BE970(&buf, 0);                                 // __thiscall, RET 4: buf[0] = 0 (result is the buffer address, dead)
//   vt[205](g, 1, buf[0], buf[1]);                       // call [ebx+0x334], slot 0x334 / 4 = 205 of a loaded pointer: `push 1` is the LAST push, the 8-byte buffer is passed by value; RET 0xC (slot target 0x004BE240)
//   g2 = this->vf33();
//   g2->vf185();                                         // call [edx+0x2E4], slot 185, no stack argument; EAX at the call = g2; its result is EAX at the RET
//   *(uint32_t*)(this + 0x160) = 0xFFFFFFFF;
//   return EAX;
//
// Callee-EAX: the result of the slot-185 call is returned: naked preload thunk (EAX = the receiver at the call) and a naked pass-through mock in the test. The slot-205 result is dead.
// Verified in the function lab (tests/lab/CIngameMenu_HideConfirmationDialog.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov edx,[ecx] ; mov eax,ecx ; call [edx+0x2E4]   (EAX = the receiver at the call, result in EAX)
__declspec(naked) uint32_t __stdcall CHideCD_Call185(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, ecx
        call dword ptr [edx + 2E4h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CIngameMenu_HideConfirmationDialog(void* self, void* /*edx*/) {
    void* const g = h2::vcall<void*>(self, 33);
    const uint32_t v = h2::rd<uint32_t>(self, 0x6E);
    uint32_t buf[2] = {v, v};
    void* const* const vt = static_cast<void* const*>(h2::rdp(g, 0));
    h2::callThis<uint32_t>(0x004BE970, buf, 0u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt[205])(g, 1u, buf[0], buf[1]);
    void* const g2 = h2::vcall<void*>(self, 33);
    const uint32_t r = CHideCD_Call185(g2);
    h2::wr<uint32_t>(self, 0x160, 0xFFFFFFFFu);
    return r;
}

} // namespace h2::impl
