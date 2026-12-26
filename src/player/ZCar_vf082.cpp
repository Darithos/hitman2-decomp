// ZCar vtable slot 82 -- 0x00590190 -- base update, re-initialise the embedded object at this+0x32E, look a name up through the helper object and call this->vf33 with two member addresses.
//
//   uint32_t __thiscall ZCar_vf082(ZCar* this);               // plain RET (no stack args); EAX = the result of this->vf33, untouched
//
// 0x00595440(this);                                           // __thiscall, no stack args; result dropped
// 0x00593B40(this+0x32E, this, this->0xFF4, this->0xFF8);     // __thiscall, THREE stack args (RET 12): push [0xFF8] ; push [0xFF4] ; push this; result dropped
// h = [0x006A8C64]->0x189C;                                   // g_pSysInterface (pointer global, read unchecked) -> helper object, may be NULL
// if (h) this->0x1004 = h.vf24([this+0xEA], 0x006962E8);      // vtable +0x60, __thiscall, TWO stack args (RET 8); the string 0x006962E8 is a global (its ADDRESS is passed)
// return this.vf33(this+0x6C, this+0x60);                     // vtable +0x84 of THIS, TWO stack args (RET 8): push this+0x60 ; push this+0x6C; the LAST call: EAX stays
//
// EAX AT THE RET: the result of the vf33 call, untouched. Callee-EAX: both virtual calls may return without writing EAX. The original has EAX = [h] (h's vtable pointer) at the
// helper call (its result is STORED to this+0x1004) and EAX = [this] (this's vtable pointer) at the vf33 call, so both go through naked thunks that preload ECX and EAX
// (the lab mocks sometimes return their entry EAX or change only AL). The results of 0x00595440 and 0x00593B40 never reach EAX (overwritten by later loads).
// Global read: 0x006A8C64 (pointer). Address-of: 0x006962E8.
// Verified in the function lab (tests/lab/ZCar_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; push a0 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (a0 = first C argument) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCar_vf082_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
uint32_t slotFn(uint32_t vtable, unsigned byteOff) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), byteOff); }
} // namespace

uint32_t __fastcall ZCar_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00595440, self);
    const uint32_t a8 = h2::rd<uint32_t>(self, 0xFF8);
    const uint32_t a4 = h2::rd<uint32_t>(self, 0xFF4);
    h2::callThis<uint32_t>(0x00593B40, static_cast<uint8_t*>(self) + 0x32E, ptrBits(self), a4, a8);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (helper) {
        const uint32_t id = h2::rd<uint32_t>(self, 0xEA);
        const uint32_t vtHelper = h2::rd<uint32_t>(helper, 0);
        const uint32_t r = ZCar_vf082_CallEax2(slotFn(vtHelper, 0x60), ptrBits(helper), vtHelper, id, ptrBits(h2::gaddr(0x006962E8)));
        h2::wr<uint32_t>(self, 0x1004, r);
    }
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    return ZCar_vf082_CallEax2(slotFn(vt, 0x84), ptrBits(self), vt, ptrBits(static_cast<uint8_t*>(self) + 0x6C), ptrBits(static_cast<uint8_t*>(self) + 0x60));
}

} // namespace h2::impl
