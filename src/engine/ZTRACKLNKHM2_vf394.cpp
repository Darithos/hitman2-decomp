// ZTRACKLNKHM2 vtable slot 394 -- 0x0050C430 -- create the 0x3F9 track record for a1/a2/a3 (unless the object refuses with vf239) and register it with vf240.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf394(ZTRACKLNKHM2* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = the vf239 result or the vf240 result
//
// e = this.vf206(a1);                                 // vtable +0x338, 1 stack arg; the result is kept (EDI) and later passed to the constructor
// r = this.vf239(-1);                                 // vtable +0x3BC, 1 stack arg; EAX is TESTED only in AL ...
// if (AL(r) != 0) return r;                           // ... but the whole EAX is the return value on this path
// p = cdecl 0x004DFA10(0x18);                         // allocator
// obj = p ? __thiscall 0x00526B20(p, 0x3F9, this, e, a2, a3) : 0;        // RET 20; ends in MOV EAX,ESI (returns p)
// return this.vf240(obj);                             // vtable +0x3C0, 1 stack arg; its result is the return value
//
// EAX AT THE RET (callee-EAX rule): vf239 of ZTRACKLNKHM2 is 0x004709E0, a KNOWN partial-EAX callee (it can return after writing only AL): the original then returns the EAX it had when it
// called it, which is the vf206 result (`mov edi,eax` sits between them), in bits 8..31. So that call goes through a naked thunk that loads ECX, EAX (= the vf206 result) and the argument
// like the original (ZTRACKLNKHM2_vf394_CallEax1). vf206 (0x00471680), vf240 (0x00470790) write EAX on every path (tools/audit_callee_eax.py: not leaky; the class has no derived class),
// so those two are plain calls; 0x00526B20 ends in MOV EAX,ESI.
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates. (The original also parks the
// allocation result in its own argument slot a1, which nothing reads afterwards.)
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf394.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf394_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf394(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t e = h2::vcall<uint32_t>(self, 206, a1);
    const uint32_t r = ZTRACKLNKHM2_vf394_CallEax1(slotFn(self, 239), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), e, 0xFFFFFFFFu);
    if ((r & 0xFFu) != 0u) return r;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x18u);
    uint32_t obj = 0u;
    if (p != 0u)
        obj = h2::callThis<uint32_t>(0x00526B20, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x3F9u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), e, a2, a3);
    return h2::vcall<uint32_t>(self, 240, obj);
}

} // namespace h2::impl
