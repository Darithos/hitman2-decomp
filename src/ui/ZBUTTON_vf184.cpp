// ZBUTTON vtable slot 184 -- 0x004BEC10 -- (unless this->0x70 == 0x20) select the button in its owner and post a 16-byte message {1, this, 10.0f, 1} with code 0x10 through the owner's vf204.
//
//   uint32_t __thiscall ZBUTTON_vf184(ZBUTTON* this, uint32_t unused);        // RET 4: the function pops ONE stack dword that its body never reads (Ghidra's prototype is wrong)
//
// if (this->0x70 == 0x20) return <caller's EAX>;                             // EAX is never written on this exit -> `entryEax`
// if (this->0xA4 != 1) this.vf180(2);                                        // call [vt+0x2D0]
// o1 = this.vf170();                  o1.vf180(this);                        // call [vt+0x2A8] ; call [o1.vt+0x2D0] with this as the single argument
// o2 = this.vf170();                                                         // second call [vt+0x2A8]; o2's vtable pointer is read NOW (EBX = [o2]) and kept across the next call
// uint32_t msg[4] = { <junk from ECX, overwritten by the next call>, this, 0x41200000 (10.0f), 1 };      // four pushes, lowest address first: ecx, esi, 0x41200000, 1
// callThis(0x004BE970, msg, 1);                                              // 16-byte message constructor, RET 4: it writes ONLY msg[0] = 1 (and returns its `this`)
// return vtable_of_o2_read_before_the_call[204](o2, 0x10, msg[0], msg[1], msg[2], msg[3]);   // call [ebx+0x330]; the callee pops 5 dwords (no `add esp` in the original)
//
// EAX AT THE RET: the result of the last virtual call (o2.vf204); the early exit returns the caller's EAX. The second parameter is `entryEax`.
// (In the exe o2 = the root window object: vf170 of ZBUTTON/ZCONTROL is 0x004B9180; its vf204 is ZWINDOWS' 0x004BE1D0 = RET 0x14 (5 stack dwords) and ends with a pointer result in
// EAX, so it never hands the caller's EAX back. A ZCONTROL-family vf204 would be the 0x005D6090 stub (RET 8), which is never the owner here.)
// The local message block is 16 bytes, exactly the four dwords the original pushes (0x004BE970 writes just the first). The vtable of o2 is NOT re-read after the
// 0x004BE970 call (the original kept it in EBX). Verified in the function lab (tests/lab/ZBUTTON_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBUTTON_vf184(void* self, uint32_t entryEax, uint32_t /*unused stack argument popped by RET 4*/) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    if (rd<uint32_t>(self, 0xA4) != 1u) h2::vcall<uint32_t>(self, 180, 2u);
    void* const o1 = h2::vcall<void*>(self, 170);
    h2::vcall<uint32_t>(o1, 180, self);
    void* const o2 = h2::vcall<void*>(self, 170);
    typedef uint32_t(__thiscall * Vf204)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Vf204 vf204 = reinterpret_cast<Vf204>(reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(o2, 0)))[204]);   // EBX = [EDI]: read before the next call
    uint32_t msg[4] = {0u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0x41200000u, 1u};
    h2::callThis<uint32_t>(0x004BE970, msg, 1u);
    return vf204(o2, 0x10u, msg[0], msg[1], msg[2], msg[3]);
}

} // namespace h2::impl
