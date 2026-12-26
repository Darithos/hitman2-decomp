// FUN_00543d20 -- 0x00543D20 (ingamemenu.cpp; slot 27 of the CIngameMenu vtable 0x0065B578 that the constructor stores at file offset 0x14561C; no direct caller) -- run the two base steps, register the
// menu's GUI object under a name in the scene com object, switch the GUI object on and clear a flag byte.
//
//   uint32_t __thiscall FUN_00543d20(void* this);     // plain RET, no stack argument; EAX = the result of the last virtual call (slot 48), all of EAX
//
//   0x0054BEC0(this);                                  // __thiscall, plain RET (161 bytes); result dead
//   0x00543D80(this);                                  // __thiscall, plain RET (370 bytes); result dead
//   com = 0x00422270([g_pSysInterface]->0x98);         // GetSceneCom: `lea eax,[ecx+0x1C4B]`, no stack argument; result in EDI
//   o = this->0x6E;  eng2 = [g_pSysInterface]->0x98;   // g_pSysInterface is RE-READ here (`mov edx,[0x006A8C64]`)
//   vt = [com];                                        // kept in EBX across the next call
//   ref = 0x00424310(eng2, o);                         // GeomPtrToRef: __thiscall, RET 4, writes all of EAX (the `push 0x10` below stays on the stack for the virtual call)
//   vt[24](com, 0x0068C950, ref, 0x10);                // call [ebx+0x60], slot 0x60 / 4 = 24 of a loaded pointer: three stack arguments (pushed 0x10, ref, 0x0068C950)
//   o2 = this->0x6E;                                   // re-read after the calls
//   r = o2->vf48(1);                                   // call [eax+0xC0] with EAX = the vtable pointer `mov eax,[ecx]`; one stack argument; its result is EAX at the RET
//   *(uint8_t*)(this + 0x16A) = 0;
//   return r;
//
// Callee-EAX: the slot-48 result is returned, so the call goes through a naked preload thunk (EAX = the vtable pointer, ECX = o2) and the lab mock is a naked pass-through. The results of
// 0x0054BEC0, 0x00543D80 and the slot-24 call are dead; 0x00422270 and 0x00424310 write all of EAX.
// Global: g_pSysInterface 0x006A8C64 (pointer, read twice). Address-of: 0x0068C950 (immediate).
// Verified in the function lab (tests/lab/FUN_00543d20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push 1 ; call [eax+0xC0]   (EAX = the vtable pointer at the call, result in EAX)
__declspec(naked) uint32_t __stdcall F3D20_Call48(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0C0h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00543d20(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0054BEC0, self);
    h2::callThis<uint32_t>(0x00543D80, self);
    void* const com = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    const uint32_t o = h2::rd<uint32_t>(self, 0x6E);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const* const vt = static_cast<void* const*>(h2::rdp(com, 0));
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng2, o);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt[24])(com, reinterpret_cast<uint32_t>(h2::gaddr(0x0068C950)), ref, 0x10u);
    const uint32_t r = F3D20_Call48(h2::rdp(self, 0x6E));
    h2::wr<uint8_t>(self, 0x16A, 0);
    return r;
}

} // namespace h2::impl
