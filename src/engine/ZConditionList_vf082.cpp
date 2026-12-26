// ZConditionList vtable slot 82 -- 0x0046B3E0 -- base update, clear three fields (+0x39 byte, +0x3A dword, +0x3E dword) and tell the helper object at g_pSysInterface+0x1704 about a global buffer.
//
//   uint32_t __thiscall ZConditionList_vf082(ZConditionList* this);      // plain RET (no stack args); EAX = the result of the helper's vf3, untouched
//
// 0x00425D50(this);                                          // __thiscall (jmp 0x00404C80), no stack args; result dropped
// this.vf161();                                              // vtable +0x284 of THIS, no stack args; result dropped (the next instructions overwrite EAX)
// this->0x39 = 0 (byte);
// if (this+0x3A != &<4-byte stack slot made by `push ecx`>) this->0x3A = 0 (dword);     // a compiler-generated address compare against the function's own frame: the object can
//                                                            // never be that slot, so the store always happens (and the stack address cannot be reproduced anyway)
// this->0x3E = 0 (dword);
// h = [0x006A8C64]->0x1704;                                  // g_pSysInterface (pointer global, read unchecked) -> helper object (any class)
// return h.vf3(0x006AB808, 0x00686980, 0);                   // vtable +0xC, __thiscall, THREE stack args (RET 12): push 0 ; push 0x686980 ; push 0x6AB808; the LAST call: EAX stays
//
// EAX AT THE RET: the result of the vf3 call untouched. Callee-EAX: the helper is a loaded pointer (any class) and its slot-3 method may return without writing EAX; the original has
// EAX = [h] (h's vtable pointer, `mov eax,[ecx]`) at the call, so it goes through a naked thunk preloading ECX = h, EAX = the vtable pointer (the lab mock sometimes returns its entry
// EAX or changes only AL). The results of 0x00425D50 and this.vf161 never reach EAX.
// Global read: 0x006A8C64 (pointer). Address-of: 0x006AB808 (a global buffer), 0x00686980 (a constant string).
// Verified in the function lab (tests/lab/ZConditionList_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; push a0 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with THREE stack arguments (a0 = first C argument) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZConditionList_vf082_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZConditionList_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00425D50, self);
    h2::vcall<uint32_t>(self, 161);
    h2::wr<uint8_t>(self, 0x39, 0);
    h2::wr<uint32_t>(self, 0x3A, 0);
    h2::wr<uint32_t>(self, 0x3E, 0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    const uint32_t vt = h2::rd<uint32_t>(helper, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
    return ZConditionList_vf082_CallEax3(fn, ptrBits(helper), vt, ptrBits(h2::gaddr(0x006AB808)), ptrBits(h2::gaddr(0x00686980)), 0u);
}

} // namespace h2::impl
