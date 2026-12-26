// FUN_00504ad0 -- 0x00504AD0 -- ZExplosive helper (called once, from FUN_00504750 at 0x005047EC: `mov ecx,edi; call 0x00504AD0`): resolve the id returned by vf9 through the engine object
// and pass the result on to vf73 together with the 16-bit value at this+0x48.
//
//   uint32_t __thiscall FUN_00504ad0(void* this);          // plain RET, no stack argument; EAX = the result of the vf73 call (whatever that leaves)
//
//   zx = *(uint16_t*)(this + 0x48);                        // xor eax,eax ; mov ax,[esi+0x48]  (EAX = zero-extended word: the value in EAX at the vf9 call)
//   vt = [this];                                           // mov edi,[esi]: the vtable pointer is read ONCE, here, and kept in EDI for both calls
//   a  = vt[9](this);                                      // call [edi+0x24]: __thiscall, NO stack argument (target 0x0043EDE0, plain RET)
//   b  = 0x00424310([[0x006A8C64] + 0x98], a);             // ECX = the engine object (g_pSysInterface re-read after the call); one stack argument, RET 4 (tail jump to 0x004283E0)
//   return vt[73](this, b, zx, 0);                         // call [edi+0x124]: __thiscall, THREE stack arguments (RET 0xC, target 0x0043E4F0), pushed 0, zx, b
//
// The three pushes `push 0 ; push eax(zx)` BEFORE the vf9 call belong to the vf73 call (slot 9 pops nothing, vf73 pops all 12 bytes: the stack balance of the original proves it:
// no `add esp` anywhere, and 0x00424310 pops its own argument).
// Callee-EAX: both virtual calls go through naked preload thunks (ECX = this, EAX = what the original had: zx at the vf9 call, b at the vf73 call), because a derived class can
// override the slot and return without writing EAX; the vf9 result is used as an argument, the vf73 result is the function's EAX. 0x00424310 writes all of EAX (`mov ecx,[ecx+4] ;
// jmp 0x004283E0`, which starts `mov eax,[esp+4]`), so the plain call keeps its result.
// Global read: 0x006A8C64 (pointer, unchecked). Verified in the function lab (tests/lab/FUN_00504ad0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,self ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_00504ad0_Call0(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// same with three stack arguments (pushed a3, a2, a1): the callee pops them (RET 0xC)
__declspec(naked) uint32_t __stdcall FUN_00504ad0_Call3(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
uintptr_t slotFn(uint32_t vtable, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), slot * 4));
}
} // namespace

uint32_t __fastcall FUN_00504ad0(void* self, void* /*edx*/) {
    const uint32_t zx = h2::rd<uint16_t>(self, 0x48);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t a = FUN_00504ad0_Call0(slotFn(vt, 9), self, zx);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t b = h2::callThis<uint32_t>(0x00424310, engine, a);
    return FUN_00504ad0_Call3(slotFn(vt, 73), self, b, b, zx, 0u);
}

} // namespace h2::impl
