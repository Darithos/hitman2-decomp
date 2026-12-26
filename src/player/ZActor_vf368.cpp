// ZActor::vf368 -- 0x00469F40 -- write a vector to `out`: this->0x57C.. when this->0x66F is set, else zeros (and vf34 fills it).
//
//   uint32_t __thiscall ZActor_vf368(ZActor* this, void* out);                                        // RET 4; EAX = out when 0x66F is set, else the result of vf34(out) (callers use it)
//
// uint32_t tmp[3] = {0, 0, 0};  this.vf34(&tmp);                                                      // tmp is a 12-byte local; the call result is not used
// if (this->0x66F) { out[0] = this->0x57C;  out[1] = this->0x580;  out[2] = this->0x584;  return out; }   // interleaved read / write; EAX = out (MOV EAX,[ESP+0x14] before the branch)
// out[0] = out[1] = out[2] = 0;  return this.vf34(out);                                               // CALL [EDX+0x88] directly followed by RET 4: its EAX passes straight through
// (It was `void` until 2026-10-11: the original returns `out` on one path and the vf34 result on the other.)
// For the ZActor family vf34 is 0x00465100 (ZActor); both vtables that hold this method (ZActor 0x6475F0, ZTRACKLNKHM2 0x657910) have exactly that in slot 34, and it writes EAX on every
// path (a pointer, or after its tail `jmp 0x43D0C0 -> 0x5BD700` the 0 its loop ends with), so no entry-EAX dependence: the EAX at the second call (= `out`, `mov eax,[esp+0x14]`) never
// reaches the result through a leaking callee. tools/audit_callee_eax.py flags this call only because it also counts the slot-34 method of ZWINOBJSPRITEHOLDER (0x005AEFC0), a UI class
// that is never a receiver here: false positive, left as a plain vcall (audit 2026-10-11).
// Verified in the function lab (tests/lab/ZActor_vf368.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf368(void* self, void* /*edx*/, void* out) {
    uint32_t tmp[3] = {0, 0, 0};
    h2::vcall<void>(self, 34, &tmp[0]);
    if (rd<uint8_t>(self, 0x66F) != 0) {
        wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0x57C));
        wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0x580));
        wr<uint32_t>(out, 0x8, rd<uint32_t>(self, 0x584));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    }
    wr<uint32_t>(out, 0x0, 0);
    wr<uint32_t>(out, 0x4, 0);
    wr<uint32_t>(out, 0x8, 0);
    return h2::vcall<uint32_t>(self, 34, out);
}

} // namespace h2::impl
