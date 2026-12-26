// CIngameMenu_ShowConfirmationDialog -- 0x00544C30 (ingamemenu.cpp; non-virtual, called from OnCommand at 0x005440C4 and 0x005442A0) -- configure the menu's GUI object for a confirmation dialog and store the dialog id.
//
//   uint32_t __thiscall CIngameMenu_ShowConfirmationDialog(void* this, uint32_t a1);    // RET 4; EAX = the result of the last virtual call (slot 183), all of EAX
//
//   g = this->vf33();                                    // call [vt+0x84], slot 33 of CIngameMenu's stored vtable 0x0065B578 (target 0x00530EB0: `mov ecx,[ecx+0x6E] ; mov eax,[ecx] ; jmp [eax+0x2A8]`), no stack argument
//   v = *(uint32_t*)(this + 0x6E);
//   buf[4] = { v, v, 0x41200000 (10.0f), 0 };            // four dwords pushed by `push 0 ; push 0x41200000 ; push ecx ; push ecx` (the frame is 16 bytes)
//   vt = [g];                                            // kept in EBX across the next call
//   0x004BE970(&buf, 0);                                 // __thiscall, RET 4: `mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx ; ret 4`: buf[0] = 0 (result is the buffer address, dead)
//   vt[204](g, 1, buf[0], buf[1], buf[2], buf[3]);       // call [ebx+0x330], slot 0x330 / 4 = 204 of a loaded pointer: `push 1` is the LAST push, the 16-byte buffer is passed by value; RET 0x14 (slot target 0x004BE1D0)
//   g2 = this->vf33();
//   g2->vf183(*(uint32_t*)(this + 0xAC));                // call [edx+0x2DC], slot 183, one stack argument; EAX at the call = g2; its result is EAX at the RET
//   *(uint32_t*)(this + 0x160) = a1;
//   return EAX;
//
// Callee-EAX: the result of the slot-183 call is returned: it goes through a naked preload thunk that enters the callee with EAX = the receiver (`mov ecx,eax` follows `call [eax+0x84]`'s result),
// the lab mock is a naked pass-through. The result of the slot-204 call is dead (EAX is overwritten by the second vf33 call).
// Verified in the function lab (tests/lab/CIngameMenu_ShowConfirmationDialog.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov edx,[ecx] ; push [esp+8] ; mov eax,ecx ; call [edx+0x2DC]   (EAX = the receiver at the call, result in EAX)
__declspec(naked) uint32_t __stdcall CShowCD_Call183(void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        mov  eax, ecx
        call dword ptr [edx + 2DCh]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CIngameMenu_ShowConfirmationDialog(void* self, void* /*edx*/, uint32_t a1) {
    void* const g = h2::vcall<void*>(self, 33);
    const uint32_t v = h2::rd<uint32_t>(self, 0x6E);
    uint32_t buf[4] = {v, v, 0x41200000u, 0u};
    void* const* const vt = static_cast<void* const*>(h2::rdp(g, 0));
    h2::callThis<uint32_t>(0x004BE970, buf, 0u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(vt[204])(g, 1u, buf[0], buf[1], buf[2], buf[3]);
    void* const g2 = h2::vcall<void*>(self, 33);
    const uint32_t r = CShowCD_Call183(g2, h2::rd<uint32_t>(self, 0xAC));
    h2::wr<uint32_t>(self, 0x160, a1);
    return r;
}

} // namespace h2::impl
