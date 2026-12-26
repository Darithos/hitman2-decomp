// FUN_004273a0 -- 0x004273A0 -- geombuffer.cpp: read a stream of 32-bit record indices and process each record of the buffer (stride 0x70) that is not flagged 0x04000000.
//
//   uint32_t __thiscall FUN_004273a0(void* this, void* stream);   // RET 4; ECX read (`mov edi,ecx`); EAX = 0xFFFFFFFF always (the terminating index; both exits come from `cmp eax,-1`)
//
//   stream->vf3(5);                                       // slot 3 (offset 0x0C), one argument
//   base = 0x00472240([this+0x14]);                       // __thiscall, plain RET, returns the buffer base
//   stream->vf6(&id, 4);                                  // slot 6 (offset 0x18), two arguments; the original's `id` is its own argument slot [esp+0x10]
//   while (id != -1) {
//       rec = base + id * 0x70;
//       if (!([rec+0x3C] & 0x04000000)) { 0x005BA620(rec) [__thiscall, plain RET]; 0x005BDA30(rec) [__cdecl, 1 arg, `add esp,4`]; }
//       stream->vf6(&id, 4);
//   }
//   return -1;
//
// receiver unknown slot 3 / slot 6 (stream-like object passed in): arguments pushed 1 and 2, mocked with those arities (mixed-pop sets of the wide list: slot 3 [0..7], slot 6 [0..5]).
// Verified in the function lab (tests/lab/FUN_004273a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004273a0(void* self, void* /*edx*/, void* stream) {
    volatile uint32_t id = 0;
    h2::vcall<uint32_t>(stream, 3, 5u);
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    h2::vcall<uint32_t>(stream, 6, const_cast<uint32_t*>(&id), 4u);
    while (id != 0xFFFFFFFFu) {
        void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(id * 0x70u + base));
        if ((h2::rd<uint32_t>(rec, 0x3C) & 0x04000000u) == 0u) {
            h2::callThis<uint32_t>(0x005BA620, rec);
            h2::callCdecl<uint32_t>(0x005BDA30, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)));
        }
        h2::vcall<uint32_t>(stream, 6, const_cast<uint32_t*>(&id), 4u);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
