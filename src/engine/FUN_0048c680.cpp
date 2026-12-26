// FUN_0048c680 -- 0x0048C680 -- checkinside.cpp method (no name known): look up the object this refers to (0x004FDD40), ask it a yes/no question (virtual call, argument 0x0800001A) and
// run one of two handlers (0x0048C6D0 when the answer is non-zero, 0x004FDE50 otherwise) on it, then clear the byte this+0x89.
//
//   uint32_t __thiscall FUN_0048c680(void* this);          // plain RET, no stack argument; EAX = see below
//
//   p = 0x004FDD40(this);                                  // __thiscall, plain RET: returns a pointer (writes EAX on every path: its last act on each path is a call whose result it returns)
//   if (p == 0) return 0;                                  // EAX = p = 0
//   a = p->vtable[0x1CC / 4](0x0800001A);                  // 1 stack argument, RET 4 (stack balance: the push is popped by nobody else); only AL is tested
//   r = (a & 0xFF) ? 0x0048C6D0(this, p) : 0x004FDE50(this, p);        // __thiscall, ONE stack argument each (RET 4)
//   this->0x89 = 0;                                        // byte store after the call
//   return r;
//
// EAX AT THE RET: the result of the handler call, and EAX at the handler's entry is the virtual call's result (`test al,al` and the register moves leave it untouched): a handler or the virtual
// method that returns without writing EAX would hand back its entry EAX, so BOTH calls go through the naked preload thunk and the lab mocks are naked pass-throughs. The first entry EAX is
// `mov eax,[esi]` = the vtable pointer of p. 0x004FDD40 is called with the CALLER's EAX in the original, but writes EAX itself on every path before its result is read (read in its asm).
// The vtable address of p's class is not known (p comes from a lookup): slot 115 (0x1CC) is relative to p's own vtable. The `jz` after `test esi,esi` returns EAX = 0 (a mock result of 0 is driven).
// Verified in the function lab (tests/lab/FUN_0048c680.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0048c680_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t FUN_0048c680_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_0048c680(void* self, void* /*edx*/) {
    const uint32_t p = h2::callThis<uint32_t>(0x004FDD40, self);
    if (p == 0u) return p;
    const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(p));
    const uint32_t vtable = h2::rd<uint32_t>(obj, 0);                                                           // mov eax,[esi]
    const uint32_t slot = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x1CC);   // call [eax+0x1CC]
    const uint32_t a = FUN_0048c680_CallEax1(slot, p, vtable, 0x0800001Au);
    uint32_t r;
    if ((a & 0xFFu) != 0u) r = FUN_0048c680_CallEax1(h2::resolveCall(0x0048C6D0), FUN_0048c680_Bits(self), a, p);
    else                   r = FUN_0048c680_CallEax1(h2::resolveCall(0x004FDE50), FUN_0048c680_Bits(self), a, p);
    h2::wr<uint8_t>(self, 0x89, 0);
    return r;
}

} // namespace h2::impl
