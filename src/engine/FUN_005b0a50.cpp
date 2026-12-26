// FUN_005b0a50 -- 0x005B0A50 -- (ccom.cpp, CCom send) collect the elements of a list-like object into a stack array {size, e0, e1, ...} and pass it to 0x005B0F80 together with three caller arguments.
//
//   uint32_t __thiscall FUN_005b0a50(CCom* this, uint32_t a1, ListObj* src, uint32_t a3);       // RET 0xC (three stack arguments: a1, src, a3)
//
//   count = src.vt[0x14/4 = 5]() ;  size = count * 4 + 4 ;  buf = alloca((size * 4 + 3) & ~3) (`call 0x005A1750`, ESP = buf afterwards) ;  buf[0] = size ;
//   src.vt[0x48/4 = 18](&iter) ;  r = src.vt[0x50/4 = 20](&iter) ;  p = buf + 4 ;  while (iter[0] != 0) { *p++ = r ;  r = src.vt[20](&iter) ; }
//   return 0x005B0F80(this, a1, 4, a3, buf, 0)       (__thiscall, 5 stack arguments, RET 20, ECX = this, entered with EAX = r)
// iter is a 12-byte record at ebp-0x10..ebp-0x5 next to the saved `this` at ebp-4 (R2: the local array has the same size). The callees of the source object (slots 5, 18, 20: RET 0 / 4 / 4, read from
// the list class 0x0063B438 slots 5 / 18 / 20 and the call shapes; the source object's class is the argument's, `receiver unknown`) take their pops from the pushes shown here.
// EAX AT THE RET: the result of 0x005B0F80, which is entered with EAX = the LAST slot-20 result (`r`; nothing writes EAX after that call): CALLEE-EAX RULE: preload thunk (EAX = r), the lab mock is a naked
// pass-through; the slot-20 calls are entered with EAX = &iter (preload thunk). `lea` with a 4-byte pad `lea ecx,[ecx]` does not occur here. Verified in tests/lab/FUN_005b0a50.cpp.
#include <cstdint>
#include <malloc.h>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b0a50_VcallEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// ECX = ecxv, EAX = eaxIn, five stack arguments (a1 first); callee RET 20: mov edx,fn ; call edx
__declspec(naked) uint32_t __stdcall FUN_005b0a50_Call5Eax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        call edx
        ret  32
    }
}
} // namespace

uint32_t __fastcall FUN_005b0a50(void* self, void* /*edx*/, uint32_t a1, void* src, uint32_t a3) {
    uint32_t iter[3];
    const uint32_t count = h2::vcall<uint32_t>(src, 5);                             // slot 0x14 / 4
    const uint32_t size = count * 4u + 4u;
    uint32_t* const buf = static_cast<uint32_t*>(_alloca((size * 4u + 3u) & 0xFFFFFFFCu));
    buf[0] = size;
    h2::vcall<uint32_t>(src, 18, static_cast<void*>(iter));                         // slot 0x48 / 4: reset the iterator
    const uint32_t ia = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter));
    uint32_t r = FUN_005b0a50_VcallEax1(src, 0x50, ia, ia);                         // slot 0x50 / 4 = 20: next (EAX = &iter)
    if (iter[0] != 0) {
        uint32_t* p = buf + 1;
        for (;;) {
            *p = r;
            ++p;
            r = FUN_005b0a50_VcallEax1(src, 0x50, ia, ia);
            if (iter[0] == 0) break;
        }
    }
    return FUN_005b0a50_Call5Eax(h2::resolveCall(0x005B0F80), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r, a1, 4u, a3,
                                 static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)), 0u);
}

} // namespace h2::impl
