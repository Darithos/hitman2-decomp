// FUN_005b1640 -- 0x005B1640 -- (ccom.cpp, CCom helper) remove the named value record from the object's record list and release its storage. Returns AL = 1 when the record existed.
//
//   uint32_t __thiscall FUN_005b1640(CCom* this, const char* name, int len);       // RET 8; EAX = (result of the removal call & 0xFFFFFF00) | 1, or 0 / (entry EAX & 0xFFFFFF00) on failure
//
//   if (len == 0) { len = strlen(name) + 1 ; EAX = 0 } ;  list = this + 0x4008 (list member object, vtable 0x0063B438 stored by its constructor 0x005AE590 at 0x005B1291) ;  if (list == 0) goto fail ;
//   list.vt[0x48/4 = 18](&iter) ;  rec = list.vt[0x50/4 = 20](&iter) ;
//   while (iter[0] != 0) { if (rec[0] == len && 0x00619100(name, rec + 0xC, len) == 0) { size = rec[-1] ; base = this[0x4004] ; 0x005B06D0(this + 0x40B4, (rec - 4) - base, size) ; r = list.vt[0x44/4 = 17](&iter) ; return (r & ~0xFF) | 1 } ;
//                          rec = list.vt[20](&iter) ; }
//   fail: AL = 0.   (0x00619100: __cdecl, 3 stack arguments, `add esp,0xC`, 0 = equal; 0x005B06D0: __thiscall, 2 stack arguments, RET 8, ECX = this + 0x40B4)
// EAX AT THE RET: success: `mov al,1` over the result of the slot-17 call (entered with EAX = the list's vtable pointer: `mov eax,[esi]`) -> preload thunk, lab mock = naked pass-through. Failure: the loop exits with
// EAX = iter[0] = 0 (`mov eax,[esp+0x10] ; test eax,eax`) -> 0; only the `list == 0` path (this == 0xFFFFBFF8) leaves the caller's EAX (`entryEax`; 0 after the strlen path): returned with AL cleared.
// The slot-20 calls are entered with EAX = &iter (first) and EAX = the vtable pointer (inside the loop, `mov eax,[esi]`): same in the thunk calls. iter is a 12-byte stack record (`sub esp,0xC`; R2).
// Receiver family: the list member object (one vtable 0x0063B438: slots 17 = 0x005AE3B0, 18 = 0x005AE270, 20 = 0x005AE2D0, all RET 4, read from the asm). `mov edi,edi` at 0x005B168E is alignment filler
// (pad 005B168E(2 bytes), skipped). Verified in tests/lab/FUN_005b1640.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1640_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall FUN_005b1640(void* self, uint32_t entryEax, const char* name, uint32_t len) {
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
    uint32_t rec = FUN_005b1640_VcallEax(list, 0x50, ia, ia);                     // slot 0x50 / 4 = 20: next (EAX = &iter)
    if (iter[0] == 0) return 0;
    for (;;) {
        if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0) == len) {
            const uint32_t r = h2::callCdecl<uint32_t>(0x00619100, name, reinterpret_cast<const void*>(static_cast<uintptr_t>(rec + 0xC)), len);
            if (r == 0) break;
        }
        const uint32_t vtp = h2::rd<uint32_t>(list, 0);
        rec = FUN_005b1640_VcallEax(list, 0x50, vtp, ia);                          // EAX = the vtable pointer
        if (iter[0] == 0) return 0;
    }
    const uint32_t size = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), static_cast<uintptr_t>(-4));
    const uint32_t base = h2::rd<uint32_t>(self, 0x4004);
    h2::callThis<uint32_t>(0x005B06D0, reinterpret_cast<const uint8_t*>(self) + 0x40B4, (rec - 4) - base, size);
    const uint32_t vtp2 = h2::rd<uint32_t>(list, 0);
    const uint32_t r2 = FUN_005b1640_VcallEax(list, 0x44, vtp2, ia);               // slot 0x44 / 4 = 17: remove (EAX = the vtable pointer)
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
