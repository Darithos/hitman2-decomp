// FUN_005e1b20 -- 0x005E1B20 -- opaquetype_usertype.cpp: serialise an object and its held values into a stream object `stream` (argument): first the header, then for every 8-byte entry of type 4
// (array base at this+0xC, count at this+0x14, entry = {dword value, byte type at +4}) its own header, its payload and a trailer.
//
//   uint32_t __thiscall FUN_005e1b20(void* this, void* stream);   // RET 4; EAX = the last value of [this+0x14] read by the loop test (the count; 0 when the count was 0): full dword
//
//   svt = [stream];                                        // the stream's vtable pointer is read ONCE, first (`mov ebx,[edi]`), and reused for the header call
//   stream.vt[svt slot 0](stream, this.vf14());            // this.vf14() = call [vt+0x38], no argument; then `call [ebx]` (slot 0), ECX = stream, one argument
//   for (i = 0; i < [this+0x14]; ++i) {                    // unsigned `jc`; count re-read at the end of every iteration
//       e = [this+0xC] + i*8;
//       if (byte[e+4] == 4) {
//           svt = [stream];  v = [e];
//           r = v.vf14();                                  // call [vt+0x38]
//           svt[0](stream, r);                             // `call [ebx]`, the stream vtable read BEFORE the vf14 call
//           [[this+0xC] + i*8].vf15(stream);               // call [vt+0x3C], one argument = stream (value re-read)
//           0x005DEC70(stream, [[this+0xC] + i*8]);        // thiscall on the stream, one argument = the value (value re-read), RET 4
//       }
//   }
//   return [this+0x14];
//
// Slots: stream slot 0 (arg = a vf14 result), value slots 14 (0x38) and 15 (0x3C) and this slot 14: receiver classes unknown (opaque-type value objects / a stream), wide sets slot14
// [0,1,2,3,4,7], slot15 [0,1,2,3,4,5], slot0 [0,1,2,3,4,5,7]: each push is popped by its own call here. The streamed object's own vf14 results are passed as arguments, never returned, so no
// EAX preload is needed. Padding: 005E1B3F nop (1, skipped: pad 005E1B20(1 byte at 005E1B3F, skipped)). No global. Size 99.
// Convention from the asm: ECX read first (`mov esi,ecx`), one stack argument, `ret 4`; no direct caller checked.
// Verified in the function lab (tests/lab/FUN_005e1b20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_005e1b20(void* self, void* /*edx*/, void* stream) {
    struct VtHolder { uint32_t vt; } head;
    head.vt = h2::rd<uint32_t>(stream, 0);
    h2::vcallOn<void>(&head, 0, stream, h2::vcall<uint32_t>(self, 14));
    uint32_t count = h2::rd<uint32_t>(self, 0x14);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t e = h2::rd<uint32_t>(self, 0xC) + i * 8u;
        if (h2::rd<uint8_t>(P(e), 4) == 4) {
            void* const v = h2::rdp(P(e), 0);
            VtHolder s2;
            s2.vt = h2::rd<uint32_t>(stream, 0);
            const uint32_t r = h2::vcall<uint32_t>(v, 14);
            h2::vcallOn<void>(&s2, 0, stream, r);
            h2::vcall<void>(h2::rdp(P(h2::rd<uint32_t>(self, 0xC) + i * 8u), 0), 15, stream);
            h2::callThis<uint32_t>(0x005DEC70, stream, h2::rd<uint32_t>(P(h2::rd<uint32_t>(self, 0xC) + i * 8u), 0));
        }
        count = h2::rd<uint32_t>(self, 0x14);
    }
    return count;
}

} // namespace h2::impl
