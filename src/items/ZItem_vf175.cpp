// ZItem vtable slot 175 -- 0x00474370 -- get this item's "owner" object (vf174); without one return an identity matrix in *m and a zero vector in *v,
// otherwise tail call 0x005BCCA0 on the owner's sub-object.
//
//   uint32_t __thiscall ZItem_vf175(ZItem* this, void* m /*36-byte matrix*/, uint32_t* v /*3 dwords*/);    // RET 8; EAX = v (no owner) or the callee's result
//
// o = this.vf174();                                  // virtual slot 0x2B8/4 = 174, no stack args; the result is tested as a whole dword
// if (o == 0) { callThis(0x005C2BE0, m);             // matrix identity (writes +0x00..+0x20), result dropped
//               v[0] = v[1] = v[2] = 0;  return v; } // EAX = the second argument pointer, in full
// return callThis(0x005BCCA0, *(o + 8), m, v);       // `mov ecx,[eax+8]; jmp 0x005bcca0`, the two stack arguments stay where they are (callee RET 8)
//
// EAX at the second return is the callee's: 0x005BCCA0 ends with `mov eax,[esp+0xc]` (writes all of EAX: = v). The vf174 target (0x00474350, all classes with this slot)
// writes EAX before any use, so no EAX preload is needed anywhere.
// Verified in the function lab (tests/lab/ZItem_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf175(void* self, void* /*edx*/, void* m, void* v) {
    const uint32_t o = h2::vcall<uint32_t>(self, 174);
    if (o == 0) {
        h2::callThis<uint32_t>(0x005C2BE0, m);
        wr<uint32_t>(v, 0x0, 0);
        wr<uint32_t>(v, 0x4, 0);
        wr<uint32_t>(v, 0x8, 0);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v));
    }
    return h2::callThis<uint32_t>(0x005BCCA0, rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(o)), 0x8), m, v);
}

} // namespace h2::impl
