// FUN_005b1390 -- 0x005B1390 -- (ccom.cpp, CCom helper) copy every record of another CCom's record list into this CCom's pool and list.
//
//   uint32_t __thiscall FUN_005b1390(CCom* this, CCom* other);       // RET 4; EAX = `other` when other + 0x4008 == 0 (other == 0xFFFFBFF8), else 0
//
//   lo = other + 0x4008 (a list member object, vtable 0x0063B438 stored by its constructor 0x005AE590 at 0x005B1291) ;  if (lo == 0) return other ;
//   lo.vt[0x48/4 = 18](&iter) ;  rec = lo.vt[0x50/4 = 20](&iter) ;
//   while (iter[0] != 0) { sz = rec[0] + rec[2] + 0xC (dwords at +0 and +8) ;  asz = (sz + 7) & ~3 ;  off = 0x005B07F0(this + 0x40B4, asz, 1) ;  dest = this[0x4004] + off ;  *dest = asz ;
//                          memcpy(dest + 4, rec, sz) (rep movsd then rep movsb) ;  (this + 0x4008).vt[0x4/4 = 1](dest + 4) ;  rec = lo.vt[20](&iter) ; }
//   return 0 (EAX = iter[0] == 0).
// 0x005B07F0: __thiscall, 2 stack arguments, RET 8, ECX = this + 0x40B4 (read from the asm). iter is a 12-byte stack record (`sub esp,0x10` frame; R2: the local array has the same size).
// CALLEE-EAX RULE: the slot-20 calls are entered with EAX = &iter (first) and EAX = the other list's vtable pointer (`mov eax,[ebp]`, in the loop): preload thunk, naked pass-through lab mock. The rec value is
// not returned, EAX at the RET is `a1` or iter[0] = 0, both written in full. Receiver family: list member objects (one vtable 0x0063B438: slots 1 = 0x005ADEC0, 18 = 0x005AE270, 20 = 0x005AE2D0, all RET 4).
// Verified in tests/lab/FUN_005b1390.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1390_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall FUN_005b1390(void* self, void* /*edx*/, void* other) {
    const uint32_t loAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(other)) + 0x4008u;
    if (loAddr == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(other));
    void* const lo = reinterpret_cast<void*>(static_cast<uintptr_t>(loAddr));
    uint32_t iter[3];
    h2::vcall<uint32_t>(lo, 18, static_cast<void*>(iter));                         // slot 0x48 / 4: reset the iterator
    const uint32_t ia = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter));
    uint32_t rec = FUN_005b1390_VcallEax(lo, 0x50, ia, ia);                       // slot 0x50 / 4 = 20: next (EAX = &iter)
    if (iter[0] == 0) return 0;
    do {
        const uint8_t* const r = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(rec));
        const uint32_t sz = h2::rd<uint32_t>(r, 8) + h2::rd<uint32_t>(r, 0) + 0xCu;
        const uint32_t asz = (sz + 7u) & 0xFFFFFFFCu;
        const uint32_t off = h2::callThis<uint32_t>(0x005B07F0, static_cast<const uint8_t*>(self) + 0x40B4, asz, 1u);
        const uint32_t base = h2::rd<uint32_t>(self, 0x4004);
        uint8_t* const dest = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base + off));
        h2::wr<uint32_t>(dest, 0, asz);
        std::memcpy(dest + 4, r, sz);
        h2::vcall<uint32_t>(static_cast<uint8_t*>(self) + 0x4008, 1, static_cast<void*>(dest + 4));
        const uint32_t vtp = h2::rd<uint32_t>(lo, 0);
        rec = FUN_005b1390_VcallEax(lo, 0x50, vtp, ia);                           // EAX = the other list's vtable pointer
    } while (iter[0] != 0);
    return 0;
}

} // namespace h2::impl
