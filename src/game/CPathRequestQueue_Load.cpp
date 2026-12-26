// CPathRequestQueue_Load -- 0x005996B0 -- zpathfinder3.cpp: load the request table from a stream: three counters, then count*0x2C bytes into the table at this+0, then clear
// three fields of every record.
//
//   uint32_t __thiscall CPathRequestQueue_Load(void* this, void* stream);     // RET 4; EAX = (EAX at the exit & 0xFFFFFF00) | 1, see below
//
//   0x0042BDE0(stream, this+4); 0x0042BDE0(stream, this+8); 0x0042BDE0(stream, this+0xC);     // __thiscall, 1 arg (destination pointer), RET 4 (= stream->Read(ptr, 4))
//   stream->vf6(ptr = [this], size = [this+4] * 0x2C);                                         // `call [edx+0x18]`; vtable = the stream object's own (not stored here); slot = 0x18/4 = 6;
//                                                                                                 // 0x0042BDE0 reaches the same slot with (ptr, 4) and no cleanup of its own, so it pops 2 args
//   n = [this+4];  tbl = [this] (both RE-READ after the call);
//   for (i = 0; n > 0 && i < n; ++i) { rec = tbl + i*0x2C; [rec+0x20] = 0; [rec+0x24] = 0; [rec+0x28] = 0; n = [this+4] (re-read every iteration); }   // signed compares (jle / jl)
//   return 1 in AL;
//
// EAX: `mov al,1` follows the loop, so EAX bits 8..31 are what EAX held: the count loaded at 0x005996EA when the loop is skipped (n <= 0), otherwise the advanced record pointer
// (tbl + 0x28 + 0x2C * iterations). Reproduced in full; no callee result reaches EAX. pad 005996F9(7 bytes `lea esp,[esp]` before the loop top, skipped).
// Verified in the function lab (tests/lab/CPathRequestQueue_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CPathRequestQueue_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 4);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 8);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xC);
    h2::vcall<uint32_t>(stream, 6, h2::rd<uint32_t>(self, 0), h2::rd<uint32_t>(self, 4) * 0x2Cu);   // vtable of the stream object, slot 0x18/4
    uint32_t eax = h2::rd<uint32_t>(self, 4);
    const uint32_t tbl = h2::rd<uint32_t>(self, 0);
    if (static_cast<int32_t>(eax) > 0) {
        void* const t = reinterpret_cast<void*>(static_cast<uintptr_t>(tbl));
        eax = tbl + 0x28u;
        int32_t i = 0;
        int32_t n;
        do {
            h2::wr<uint32_t>(t, (eax - tbl) - 4u, 0);
            h2::wr<uint32_t>(t, (eax - tbl), 0);
            h2::wr<uint32_t>(t, (eax - tbl) - 8u, 0);
            n = h2::rd<int32_t>(self, 4);
            eax += 0x2Cu;
            ++i;
        } while (i < n);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
