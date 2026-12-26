// FUN_004d6310 -- 0x004D6310 -- hm2lights helper: convert the geometry reference at +0x85 with the helper object at g_pSysInterface+0x98, then tell the object stored at +0x6E (virtual
// slot 72) about it together with the word at +0x7D and the byte at +0x76. Returns the virtual call's EAX.
//
//   uint32_t __thiscall FUN_004d6310(void* this);              // plain RET, no stack argument; EAX = the result of the virtual call (see below)
//
//   helper = [[0x006A8C64]+0x98];                              // g_pSysInterface: global POINTER, read once, unchecked
//   r1 = 0x00424330(helper, *(uint32_t*)(this+0x85));          // __thiscall, one stack argument (`mov ecx,[ecx+4] ; jmp 0x00428470`, RET 4); returns [ptr+0x54] or 0 in all of EAX
//   obj = *(void**)(this+0x6E);                                // re-read AFTER the call
//   return obj->vf72(r1, (uint16_t)*(this+0x7D), (uint8_t)*(this+0x76));      // `call [edx+0x120]` = slot 0x120/4 = 72, three stack arguments, ECX = obj
//
// Callee-EAX rule: EAX at the virtual call is r1 (`push eax` leaves it) and the receiver can be any class (a loaded pointer: data/vtables_raw.json gives 0x0043E420, RET 0xC, for the 114
// classes it lists, one class has 0x005AE070), which may return without writing EAX, so the call goes through a naked preload thunk. The slot number is the plain 0x120/4 of the receiver's own
// vtable (a loaded pointer, not `this`: no stored vtable address applies). Callers: 0x004D6246, 0x004D62A7 (both in 0x004D6200).
// Verified in the function lab (tests/lab/FUN_004d6310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push c ; push b ; push a ; call [edx+0x120]       (EAX = a = r1 at the call)
__declspec(naked) uint32_t __stdcall FUN_004d6310_Call72(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x120]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_004d6310(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x85);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, helper, ref);
    const uint32_t flag = h2::rd<uint8_t>(self, 0x76);
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t word = h2::rd<uint16_t>(self, 0x7D);
    return FUN_004d6310_Call72(obj, r1, r1, word, flag);
}

} // namespace h2::impl
