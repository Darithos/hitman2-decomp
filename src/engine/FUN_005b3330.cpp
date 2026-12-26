// FUN_005b3330 -- 0x005B3330 -- forwarder: run 0x005FCFA0 on the sub-object pointer stored at this+4 (a direct tail jump).
//
//   uint32_t __thiscall FUN_005b3330(void* this);                    // plain RET, no stack argument (callers 0x00405D50 in Read and 0x00406C40 in FUN_00406c30: `mov ecx,esi ; call`, EAX unused there)
//
//   jmp 0x005FCFA0 (ECX = [this+4])                     // tail jump: EAX = the target's EAX
//
// 0x005FCFA0 ends with `mov eax,[esi+0x220] ; inc eax ; pop esi ; ret` on every path (plain RET, no stack argument): it always writes all of EAX, so the entry EAX never survives and no
// `entryEax` is needed; its result is returned.
// Verified in the function lab (tests/lab/FUN_005b3330.cpp; the target is mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3330(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005FCFA0, h2::rdp(self, 4));
}

} // namespace h2::impl
