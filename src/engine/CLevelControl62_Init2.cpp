// CLevelControl62_Init2 -- 0x00501130 -- CLevelControl62 mission-load initialiser (slot 27 of the vtable 0x006565D0: its slot 1 is the scalar deleting destructor 0x00501050, slot 27 is this
// function): run the base initialiser 0x00506310 on this, fetch the global-com object (0x00422260 on [g_pSysInterface]+0x98), call its slot 8 (0x0068C708, 0x0068D570) and slot 19
// (0x0068C6EC, 1), then ask THIS for a value: this->vf47(0x0068D564), stored at this+0x261 and returned.
//
//   uint32_t __thiscall CLevelControl62_Init2(void* this);        // plain RET, no stack argument; EAX = the slot-47 call's EAX (all 32 bits)
//
//   0x00506310(this);                              // __thiscall, no stack argument, plain RET; result dead
//   o = 0x00422260(eng);                           // eng = [[0x006A8C64]+0x98]; reads no ECX
//   o.vf8(0x0068C708, 0x0068D570);                 // call [vt+0x20], two stack arguments (pushes: 0x0068D570 first); result dead
//   o.vf19(0x0068C6EC, 1);                         // call [vt+0x4C], two stack arguments (pushes: 1 first); result dead
//   r = this->vf47(0x0068D564);                    // call [vt+0xBC]: slot 47 of the stored vtable 0x006565D0 = 0x00507120 (RET 4, one argument); entered with EAX = slot 19's result (the original does not reload EAX)
//   this->0x261 = r; return r;
//
// Callee-EAX rule: the slot-47 call's result is EAX at the `ret` and its entry EAX is slot 19's result (itself entered with EAX = o's vtable pointer); a derived class can leave EAX alone, so both
// calls sit in one naked helper and the lab mocks are naked pass-throughs. The receiver `o` of slots 8 / 19 is a loaded pointer (any class): their arity (RET 8 each) follows the original's pushes, not a vtable lookup.
// No direct caller (vtable slot only). Verified in the function lab (tests/lab/CLevelControl62_Init2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// the slot-19 and slot-47 calls with the original's registers:
//   mov ecx,o ; mov eax,[o] ; push 1 ; push 0x68C6EC ; call [eax+0x4C]          -- slot 19, two arguments (RET 8), entered with EAX = o's vtable pointer
//   mov edx,[this] ; push 0x68D564 ; mov ecx,this ; call [edx+0xBC]            -- slot 47, one argument (RET 4), entered with EAX = slot 19's EAX
__declspec(naked) uint32_t __stdcall CLC62I2_Tail(void* /*o*/, void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 1
        push 0x0068C6EC
        call dword ptr [eax + 4Ch]
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 0x0068D564
        call dword ptr [edx + 0BCh]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CLevelControl62_Init2(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    h2::vcall<uint32_t>(o, 8, h2::gaddr(0x0068C708), h2::gaddr(0x0068D570));
    const uint32_t r = CLC62I2_Tail(o, self);
    h2::wr<uint32_t>(self, 0x261, r);
    return r;
}

} // namespace h2::impl
