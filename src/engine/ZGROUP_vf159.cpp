// ZGROUP vtable slot 159 -- 0x00440480 -- forward a request either to this group's own slot 158 (with the class info of an id) or, through the database object at
// g_pSysInterface->0x98 + 4, to a looked-up object.
//
//   uint32_t __thiscall ZGROUP_vf159(ZGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);    // RET 0x14; EAX = the result of the last call, see below
//
// engine = [g_pSysInterface + 0x98];
// if ((0x004246B0(engine) & 0xFF) != 0) {                         // __thiscall, no stack args; ONLY AL is tested
//     ci = 0x00422BD0([g_pSysInterface + 0x98] /*ECX, re-read*/, a3);   // GetClassInfo: RET 4 (does not read ECX); the result is dereferenced UNCHECKED
//     return this.vf158(a1, [ci], a4, a5);                        // call [vtable+0x278], 4 stack args (RET 0x10), EAX = its result
// }
// recv = [[g_pSysInterface (re-read)] + 0x98] + 4;                // an object (any class), used unchecked
// r = recv.vf7(a1, a2, a3);                                       // call [vtable+0x1C], 3 stack args (RET 0xC); EDI = r, tested as a FULL dword
// if (r == 0) return 0;                                           // EAX = 0 (the callee result just tested)
// this.vf156(r, a4, a5);                                          // call [vtable+0x270], 3 stack args, result ignored
// return [r + 0x54];
//
// Callee-EAX: (1) recv is a loaded pointer (any class) and the slot-7 targets 0x0043BC70, 0x00561DB0 and 0x005953F0 can return without writing EAX: the original enters the call with
// EAX = the vtable pointer ([ECX] was just loaded into EAX), so r is then that vtable pointer (non-zero!). The call goes through a naked preload thunk (ECX = recv, EAX = vtable).
// (2) slot 158 of the receiver `this` (ZGROUP and its 37 descendants all use 0x00440430) and 0x004246B0 are not leaky (tools/audit_callee_eax.py leaky()); a plain call is exact.
// Global read: 0x006A8C64 (pointer, re-read before every use, used unchecked). Verified in the function lab (tests/lab/ZGROUP_vf159.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push a3 ; push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call [eax+0x1C]   -- the original enters the slot-7 call with EAX = the vtable pointer (a method that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGROUP_vf159_CallSlot7(uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call dword ptr [eax + 0x1C]
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGROUP_vf159(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    if ((h2::callThis<uint32_t>(0x004246B0, engine) & 0xFFu) != 0) {
        const void* const engine2 = rdp(h2::gp(0x006A8C64), 0x98);
        const void* const ci = h2::callThis<const void*>(0x00422BD0, engine2, a3);
        const uint32_t first = rd<uint32_t>(ci, 0);
        return h2::vcall<uint32_t>(self, 158, a1, first, a4, a5);
    }
    const void* const recv = rdp(rdp(h2::gp(0x006A8C64), 0x98), 4);
    const uint32_t r = ZGROUP_vf159_CallSlot7(ptrBits(recv), rd<uint32_t>(recv, 0), a1, a2, a3);
    if (r == 0) return 0u;
    h2::vcall<uint32_t>(self, 156, r, a4, a5);
    return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0x54);
}

} // namespace h2::impl
