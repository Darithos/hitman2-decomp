// FUN_005e8550 -- 0x005E8550 -- SDL engine: size a segment's buffer from the whole chain, run the loader and count one more segment.
//
//   uint32_t __thiscall FUN_005e8550(void* this, void* obj, uint32_t b);     // RET 8; caller 0x005E7074 (FUN_005E6E70)
//
//   total = 0x005E8590(this) ;                       // __thiscall, no stack argument: sum of the chain's lengths, returns EAX in full
//   0x005E7AA0(obj + 0x88, total) ;                  // __thiscall RET 4 (FUN_005e7aa0: allocate total+1 bytes for the pair at obj+0x88), result unused
//   local = 0 ;                                      // the original's frame has ONE dword for it (`push ecx`): R2, the callee gets exactly 4 bytes
//   0x005E86C0(this, obj, &local, b) ;               // __thiscall RET 12 (three stack arguments, pushed b, &local, obj), result unused
//   n = [this] + 1 ; [this] = n ; return n ;         // `mov eax,[esi] ; inc eax ; mov [esi],eax`: [this] is RE-READ after the calls; EAX = n (all of EAX)
// Verified in the function lab (tests/lab/FUN_005e8550.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e8550(void* self, void* /*edx*/, void* obj, uint32_t b) {
    const uint32_t total = h2::callThis<uint32_t>(0x005E8590, self);
    h2::callThis<uint32_t>(0x005E7AA0, static_cast<uint8_t*>(obj) + 0x88, total);
    uint32_t local = 0;
    h2::callThis<uint32_t>(0x005E86C0, self, obj, &local, b);
    const uint32_t n = h2::rd<uint32_t>(self, 0) + 1u;
    h2::wr<uint32_t>(self, 0, n);
    return n;
}

} // namespace h2::impl
