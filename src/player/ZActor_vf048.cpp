// ZActor vtable slot 48 -- 0x004654A0 -- forward a boolean to the base method 0x0043D200; when it is false and this+0x557 is set, also call vf338.
//
//   uint32_t __thiscall ZActor_vf048(ZActor* this, uint8_t flag);                  // RET 4; EAX = the result of the LAST call (see below)
//
// if ((uint8_t)flag != 0) return callThis(0x0043D200, this, 1);                  // only the low byte of the argument dword is tested; the callee is a thunk `mov ecx,[ecx+8]; jmp 0x005BC210`
// callThis(0x0043D200, this, 0);                                                 // result overwritten below
// if (this->0x557 == 0) return 0;                                                // EAX = the zero that `test eax,eax` just saw
// return this.vf338();                                                           // EAX = its result
//
// EAX AT THE vf338 CALL (partial-EAX audit 2026-10-11: NO CHANGE NEEDED, the audit hit is a false positive): the original calls vf338 with EAX = the vtable pointer (`mov eax,[esi]`).
// Only two vtables in the exe hold this function (ZActor 0x006475F0 and ZTRACKLNKHM2 0x00657910) and both have 0x00464900 in slot 338, which loads EAX (`mov eax,[esi]`) before it ever
// reads it and writes EAX on every path to its `ret` (`mov eax,[esi+0x574]` / `mov eax,edx`), so the result never depends on the EAX at the call and a plain vcall is exact. (The audit
// looked at the same slot of every class: ZPlayer's 0x0045C2D0 only writes AL / AX on some paths, but ZPlayer / ZHITMAN2 have 0x0043D200 in slot 48, not this function.) The two 0x0043D200 calls are
// not flagged: it starts with `mov eax,[esp+4]`.
// Verified in the function lab (tests/lab/ZActor_vf048.cpp), direct call 0x0043D200 mocked (both call sites). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf048(void* self, void* /*edx*/, uint32_t flag) {
    if (static_cast<uint8_t>(flag) != 0) return h2::callThis<uint32_t>(0x0043D200, self, 1u);
    h2::callThis<uint32_t>(0x0043D200, self, 0u);
    if (rd<uint32_t>(self, 0x557) == 0) return 0u;
    return h2::vcall<uint32_t>(self, 338);
}

} // namespace h2::impl
