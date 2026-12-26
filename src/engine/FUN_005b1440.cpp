// FUN_005b1440 -- 0x005B1440 -- (ccom.cpp, CCom set value) add a named record (name bytes + payload bytes) to the object's pool and record list; an existing record of the same name is removed first.
//
//   uint32_t __thiscall FUN_005b1440(CCom* this, const void* name, uint32_t n1, uint32_t tag, uint32_t n2, const void* data);     // RET 0x14; EAX = the result of the list add call
//
//   this.vt[0xA0/4 = 40](name, 0) (CCom vtable 0x0063B2C0 slot 40 = 0x005B1640, RET 8: remove by name, len 0 = strlen + 1) ;  asz = (n2 + n1 + 0x13) & ~3 ;  off = 0x005B07F0(this + 0x40B4, asz, 1) ;  blk = this[0x4004] + off ;
//   *blk = asz ;  rec = blk + 4 ;  memcpy(rec + 0xC, name, n1) ;  memcpy(rec + 0xC + n1, data, n2) ;  rec[1] = tag ;  rec[2] = n2 ;  rec[0] = n1 ;  return (this + 0x4008).vt[0x4/4 = 1](rec) ;
//   (0x005B07F0: __thiscall, 2 stack arguments, RET 8, ECX = this + 0x40B4, read from the asm; the list member's vtable 0x0063B438 slot 1 = 0x005ADEC0, RET 4)
// EAX AT THE RET: the result of the list add call, entered with EAX = rec (`lea eax,[ecx+4]` ... `push eax`): CALLEE-EAX RULE: preload thunk (EAX = rec); lab mock = naked pass-through. The copies are `rep movsd` then
// `rep movsb` (std::memcpy here: the sources never alias the pool record). Receiver of the slot-40 call: `this` (CCom vtable; the base class's vtable 0x0063B380 has a purecall there and is never constructed).
// Verified in tests/lab/FUN_005b1440.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1440_VcallEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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
// ECX = obj, EDX = [obj][off], EAX = eaxIn, two stack arguments (a1 first); callee RET 8
} // namespace

uint32_t __fastcall FUN_005b1440(void* self, void* /*edx*/, const void* name, uint32_t n1, uint32_t tag, uint32_t n2, const void* data) {
    h2::vcall<uint32_t>(self, 40, name, 0u);                                        // remove an existing record of that name (slot 0xA0 / 4)
    const uint32_t asz = (n2 + n1 + 0x13u) & 0xFFFFFFFCu;
    const uint32_t off = h2::callThis<uint32_t>(0x005B07F0, static_cast<const uint8_t*>(self) + 0x40B4, asz, 1u);
    const uint32_t blk = h2::rd<uint32_t>(self, 0x4004) + off;
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(blk)), 0, asz);
    uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(blk + 4));
    std::memcpy(rec + 0xC, name, n1);
    std::memcpy(rec + 0xC + n1, data, n2);
    h2::wr<uint32_t>(rec, 4, tag);
    h2::wr<uint32_t>(rec, 8, n2);
    h2::wr<uint32_t>(rec, 0, n1);
    const uint32_t ra = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
    return FUN_005b1440_VcallEax1(static_cast<uint8_t*>(self) + 0x4008, 4, ra, ra);   // slot 4 / 4 = 1: add
}

} // namespace h2::impl
