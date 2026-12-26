// FUN_005fa150 -- 0x005FA150 -- enginedatabase.cpp: walk the item list (count at this+0x805D, signed; array of item pointers at this+0x803D): for every ACTIVE item (byte +0x69 != 0) call
// virtual slot 15, then, when the item is not flagged (+0x66 == 0) and is ready (+0x68 != 0), call virtual slot 4 and, when its dword at +0x61 is 3, bump the counter this+0x8014.
//
//   uint32_t __thiscall FUN_005fa150(void* this);   // plain RET, no stack argument; ECX read; EAX = the list count re-read at the loop's end ([this+0x805D]), or the count itself when it is <= 0
//
//   for (i = 0; i < count; ++i) {                                   // `jl` signed; list pointer and count re-read each round
//       it = [[this+0x803D] + i*4];
//       if (it.b[0x69]) { vcall slot15(it); if (!it.b[0x66] && it.b[0x68]) { vcall slot4(it); if ([it+0x61] == 3) ++[this+0x8014]; } }
//   }
// The original also loads ecx = [this+0x8014] and edx = [it+0x4D] right before the increment (dead values; the loads cannot fault differently than ours since [it+0x4D] is inside the item) and
// has FOUR `nop`s in the middle of that stretch (alignment filler inside the size: pad 005FA19C(4 bytes, skipped)). The two dead loads are not reproduced either.
// Receiver of the virtual calls: an item object of the list (class not determinable from the code: `receiver unknown slot 15 / slot 4`); neither call pushes an argument, so a callee that pops
// stack arguments would corrupt the original as well.
// Verified in the function lab (tests/lab/FUN_005fa150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa150(void* self, void* /*edx*/) {
    int32_t count = h2::rd<int32_t>(self, 0x805D);
    if (count <= 0) return static_cast<uint32_t>(count);
    int32_t i = 0;
    do {
        void* it = h2::rdp(h2::rdp(self, 0x803D), static_cast<uintptr_t>(i) * 4u);
        if (h2::rd<uint8_t>(it, 0x69) != 0) {
            h2::vcall<uint32_t>(it, 15);   // slot from the item's own vtable (0x3C / 4)
            if (h2::rd<uint8_t>(it, 0x66) == 0 && h2::rd<uint8_t>(it, 0x68) != 0) {
                h2::vcall<uint32_t>(it, 4);   // 0x10 / 4
                if (h2::rd<uint32_t>(it, 0x61) == 3u) h2::wr<uint32_t>(self, 0x8014, h2::rd<uint32_t>(self, 0x8014) + 1u);
            }
        }
        count = h2::rd<int32_t>(self, 0x805D);
        ++i;
    } while (i < count);
    return static_cast<uint32_t>(count);
}

} // namespace h2::impl
