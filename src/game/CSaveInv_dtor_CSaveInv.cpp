// CSaveInv_dtor_CSaveInv -- 0x00552AB0 -- saveinv.cpp: fetch the global script/com manager and register four of this object's values with it (manager slot 23 = vtable offset 0x5C, 3 stack arguments).
//
//   uint32_t __thiscall CSaveInv_dtor_CSaveInv(void* this);   // plain RET, no stack argument; EAX = the result of the LAST manager call (callee-EAX rule, see below)
//
//   mgr = 0x00422260(g_pSysInterface->0x98);        // __thiscall, plain RET, 6 bytes `mov eax,[0x006A8C84] ; ret` (ignores ECX)
//   this[0] = mgr;
//   mgr->vf23(0x00692F04, this[1], 2);  mgr->vf23(0x00692F00, this[2], 2);  mgr->vf23(0x00692EFC, this[3], 2);  mgr->vf23(0x00692EF8, this[4], 2);
//        // `mgr` and its vtable are RE-READ from this[0] before each call (`mov ecx,[esi]`, `mov edx,[ecx]`); the four calls are the same slot 0x5C with the three pushes (2, value, address) each:
//        // the C arguments are (address, value, 2). g_pSysInterface (0x006A8C64) is read once.
//   return the 4th call's EAX.
//
// Callee-EAX rule: EAX at the 4th call is the value loaded from this[4] (`mov eax,[esi+0x10]` ... `push eax`), and a virtual callee may return without writing EAX, so the last call goes through a naked
// preload thunk that enters the slot with EAX = this[4] (the lab mock is a naked pass-through). The first three results are discarded (EAX is overwritten by the next load). The slot's arity (three
// stack arguments, RET 0xC) is read from the pushes only (nothing else consumes them); the manager's class is the object 0x00422260 returns, whose vtable is not visible here. The function is
// named *_dtor_ in the queue but it is not a destructor: nothing is freed. Verified in tests/lab/CSaveInv_dtor_CSaveInv.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,mgr ; mov eax,value ; mov edx,[ecx] ; push 2 ; push eax ; push 0x692EF8 ; call [edx+0x5C]   (EAX = value at the call)
__declspec(naked) uint32_t __stdcall CSaveInv_dtor_CSaveInv_Last(void* /*mgr*/, uint32_t /*value*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 2
        push eax
        push 0x00692EF8
        call dword ptr [edx + 0x5C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CSaveInv_dtor_CSaveInv(void* self, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64u), 0x98u);
    void* const mgr = h2::callThis<void*>(0x00422260u, eng);
    const uint32_t v1 = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, reinterpret_cast<uint32_t>(mgr));
    h2::vcall<uint32_t>(mgr, 23, 0x00692F04u, v1, 2u);
    const uint32_t v2 = h2::rd<uint32_t>(self, 8);
    h2::vcall<uint32_t>(h2::rdp(self, 0), 23, 0x00692F00u, v2, 2u);
    const uint32_t v3 = h2::rd<uint32_t>(self, 0xC);
    h2::vcall<uint32_t>(h2::rdp(self, 0), 23, 0x00692EFCu, v3, 2u);
    const uint32_t v4 = h2::rd<uint32_t>(self, 0x10);
    return CSaveInv_dtor_CSaveInv_Last(h2::rdp(self, 0), v4);
}

} // namespace h2::impl
