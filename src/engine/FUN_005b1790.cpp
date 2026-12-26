// FUN_005b1790 -- 0x005B1790 -- (ccom.cpp, CCom vtable 0x0063B2C0 slot 44 = CSharedCom::GetpVal, called as `call [edx+0xB0]` by 0x005B0C60) look a named value record up in the object's record list.
//
//   void* __thiscall FUN_005b1790(CCom* this, const char* name, int len);       // RET 8; EAX = the record pointer, or 0
//
//   if (len == 0) len = strlen(name) + 1 ;  list = this + 0x4008 (the list member object, vtable 0x0063B438 stored by its constructor 0x005AE590 at 0x005B1291) ;  if (list == 0) return 0 ;
//   list.vt[0x48/4 = 18](&iter) ;  rec = list.vt[0x50/4 = 20](&iter) ;  while (iter[0] != 0) { if (rec[0] == len && 0x00619100(name, rec + 0xC, len) == 0) return rec ;  rec = list.vt[20](&iter) ; }  return 0 ;
//   (0x00619100 = a memcmp-like compare: __cdecl, 3 stack arguments, caller `add esp,0xC`, 0 = equal)
// iter is a 12-byte stack record (`sub esp,0xC`): the callees may write all three dwords, the local array has the same size (R2). EAX: `mov eax,edi` (the slot-20 result) or `xor eax,eax`: full 32 bits;
// CALLEE-EAX RULE: the slot-20 call is entered with EAX = &iter (the original `lea eax,[esp+0x10] ; push eax`): the preload thunk below does the same; the lab mock is a naked pass-through that logs whether it
// was entered with EAX = its argument. Receiver family: the list member object (one vtable 0x0063B438: slots 18 = 0x005AE270 RET 4, 20 = 0x005AE2D0 RET 4: read from the asm). `this + 0x4008 == 0` (this ==
// 0xFFFFBFF8) is the original's `jz` path and is driven. Verified in tests/lab/FUN_005b1790.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1790_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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
} // namespace

uint32_t __fastcall FUN_005b1790(void* self, void* /*edx*/, const char* name, uint32_t len) {
    if (len == 0) len = static_cast<uint32_t>(std::strlen(name)) + 1u;
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x4008u;
    if (listAddr == 0) return 0;
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    uint32_t iter[3];
    h2::vcall<uint32_t>(list, 18, static_cast<void*>(iter));                       // slot 0x48 / 4: reset the iterator
    const uint32_t ia = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter));
    uint32_t rec = FUN_005b1790_VcallEax(list, 0x50, ia, ia);                     // slot 0x50 / 4 = 20: next
    if (iter[0] == 0) return 0;
    for (;;) {
        if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0) == len) {
            const uint32_t r = h2::callCdecl<uint32_t>(0x00619100, name, reinterpret_cast<const void*>(static_cast<uintptr_t>(rec + 0xC)), len);
            if (r == 0) return rec;
        }
        rec = FUN_005b1790_VcallEax(list, 0x50, ia, ia);
        if (iter[0] == 0) return 0;
    }
}

} // namespace h2::impl
