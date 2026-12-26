// FUN_005b1700 -- 0x005B1700 -- (ccom.cpp, CCom helper) does a named value record exist in the object's record list? (boolean variant of the lookup 0x005B1790)
//
//   uint32_t __thiscall FUN_005b1700(CCom* this, const char* name, int len);       // RET 8; EAX = 1 on success, else (EAX & 0xFFFFFF00) of the last slot-20 result
//
//   if (len == 0) { len = strlen(name) + 1 ; EAX = 0 } ;  list = this + 0x4008 (list member object, vtable 0x0063B438 stored by its constructor 0x005AE590 at 0x005B1291) ;  if (list == 0) goto fail ;
//   list.vt[0x48/4 = 18](&iter) ;  rec = list.vt[0x50/4 = 20](&iter) ;  while (iter[0] != 0) { if (rec[0] == len && 0x00619100(name, rec + 0xC, len) == 0) return 1 ;  rec = list.vt[20](&iter) ; }  fail: AL = 0.
//   (0x00619100: __cdecl, 3 stack arguments, `add esp,0xC`, 0 = equal)
// EAX AT THE RET: success: `mov al,1` with EAX == 0 (the compare result): exactly 1. Failure: `xor al,al` over EAX = the last slot-20 result (the loop exits right after that call, EAX untouched), or, when
// `list == 0` (this == 0xFFFFBFF8), over the CALLER's EAX (`entryEax`; 0 when len was 0: `xor eax,eax` in the strlen path). iter is a 12-byte stack record (`sub esp,0xC`, R2: the local array has the same size).
// CALLEE-EAX RULE: the slot-20 calls are entered with EAX = &iter (`lea eax,[esp+0xC] ; push eax`): the preload thunk does the same; the lab mock is a naked pass-through that logs whether its entry EAX equals
// its argument. Receiver family: the list member object (one vtable 0x0063B438: slots 18 = 0x005AE270 RET 4, 20 = 0x005AE2D0 RET 4, from the asm). `lea ecx,[ecx]` at 0x005B174D is alignment filler
// (pad 005B174D(3 bytes), skipped). Verified in tests/lab/FUN_005b1700.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1700_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall FUN_005b1700(void* self, uint32_t entryEax, const char* name, uint32_t len) {
    uint32_t eax0 = entryEax;
    if (len == 0) {
        len = static_cast<uint32_t>(std::strlen(name)) + 1u;
        eax0 = 0;
    }
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x4008u;
    if (listAddr == 0) return eax0 & 0xFFFFFF00u;
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
    uint32_t iter[3];
    h2::vcall<uint32_t>(list, 18, static_cast<void*>(iter));                       // slot 0x48 / 4: reset the iterator
    const uint32_t ia = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter));
    uint32_t rec = FUN_005b1700_VcallEax(list, 0x50, ia, ia);                     // slot 0x50 / 4 = 20: next
    if (iter[0] == 0) return rec & 0xFFFFFF00u;
    for (;;) {
        if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0) == len) {
            const uint32_t r = h2::callCdecl<uint32_t>(0x00619100, name, reinterpret_cast<const void*>(static_cast<uintptr_t>(rec + 0xC)), len);
            if (r == 0) return 1u;
        }
        rec = FUN_005b1700_VcallEax(list, 0x50, ia, ia);
        if (iter[0] == 0) return rec & 0xFFFFFF00u;
    }
}

} // namespace h2::impl
