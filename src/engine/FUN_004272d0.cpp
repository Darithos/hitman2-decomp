// FUN_004272d0 -- 0x004272D0 -- geombuffer.cpp: read a stream of 32-bit ids from an object and, for every id, call virtual slot 16 of the entry with that id in the engine's entry list.
//
//   uint32_t __stdcall FUN_004272d0(void* stream);   // RET 4, ECX NOT an input (stdcall free function: `mov esi,[esp+8]` ... `mov ecx,esi` before each call); EAX = 0xFFFFFFFF always (the terminating id)
//
//   stream->vf3(0xF);                                    // slot 3 (vtable of `stream`, offset 0x0C), one argument
//   stream->vf6(&id, 4);                                 // slot 6 (offset 0x18), two arguments: reads 4 bytes into `id` (the original's `id` IS its own argument slot [esp+8])
//   while (id != -1) {
//       n = [[[g_pSysInterface 0x006A8C64] + 0x98] + 0x5D13];                    // list head, re-read through the global every round (unaligned dword)
//       for (; n; n = [n+0x56]) if ([n+0x4E] == id) { n->vf16(0); break; }       // slot 16 (offset 0x40), one argument 0
//       stream->vf6(&id, 4);
//   }
//   return -1;                                           // the exit test `cmp eax,-1 ; jz` leaves EAX = -1 on both exits
//
// The original has `nop ; lea esp,[esp]` as alignment filler inside the loop (pad 0042730B(1 byte, skipped) and 0042730C(4 bytes, skipped)).
// receiver unknown slot 3 / slot 6 / slot 16 (a stream-like object passed in, entries of the engine list): the pushed arguments (1, 2, 1) are all popped by the slots' own RETs in the original's
// shape; mixed-pop sets in the wide list: slot 3 [0..7], slot 6 [0..5]. The callees are mocked with those arities.
// Verified in the function lab (tests/lab/FUN_004272d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004272d0(void* /*ecx*/, void* /*edx*/, void* stream) {
    volatile uint32_t id = 0;
    h2::vcall<uint32_t>(stream, 3, 0xFu);
    h2::vcall<uint32_t>(stream, 6, const_cast<uint32_t*>(&id), 4u);
    while (id != 0xFFFFFFFFu) {
        void* const sys = h2::gp(0x006A8C64);
        void* n = h2::rdp(h2::rdp(sys, 0x98), 0x5D13);
        while (n != nullptr) {
            if (h2::rd<uint32_t>(n, 0x4E) == id) {
                h2::vcall<uint32_t>(n, 16, 0u);
                break;
            }
            n = h2::rdp(n, 0x56);
        }
        h2::vcall<uint32_t>(stream, 6, const_cast<uint32_t*>(&id), 4u);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
