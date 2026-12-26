// ZItemWeapon vtable slot 110 -- 0x00475CF0 -- load part of a weapon from a stream: base part, one value into this+0x96, and a default when it is still -1.
//
//   uint32_t __thiscall ZItemWeapon_vf110(ZItemWeapon* this, void* stream);     // RET 4
//
// 0x00473580.thiscall(this, stream);                      // ZItem_vf110 (base part)
// e = stream.0x005C0460(this + 0x96, 1);                  // thiscall RET 8: read one element into this+0x96 (a pointer into this)
// r = stream.0x005BF900();                                // thiscall, no stack args
// if (this->0x96 != -1) return r;                         // (the dword is RE-READ after the two stream calls)
// if (this.vf203() == 0) return 0;                        // slot 0x32C/4;  EAX = 0
// v = this.vf208();  this->0x96 = v;  return v;           // slot 0x340/4
// EAX AT THE RET: the result of the last call made on every path (0x005BF900, or the zero vf203, or vf208): a `void` here would hand callers stale EAX.
//
// 0x005BF900 DOES REACH THE RET (the `!= -1` exit), and it does not always write EAX: when its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only
// write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result e of the 0x005C0460 call (nothing touches EAX between them; the
// callee writes all of EAX before its ret). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first. On the other two paths
// the vcall results overwrite EAX, so the 0x005BF900 value does not matter there.
// Verified in the function lab (tests/lab/ZItemWeapon_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItemWeapon_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00473580, self, stream);
    const uint32_t e = h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0x96, 1u);
    const uint32_t r = ZItemWeapon_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), e);
    if (rd<uint32_t>(self, 0x96) != 0xFFFFFFFFu) return r;
    if (h2::vcall<uint32_t>(self, 203) == 0) return 0u;
    const uint32_t v = h2::vcall<uint32_t>(self, 208);
    wr<uint32_t>(self, 0x96, v);
    return v;
}

} // namespace h2::impl
