// DBLK_Goto -- 0x005BFDD0 -- dblk.cpp: DBLK::Goto(int lCount) (PS2 twin name). Moves the block cursor [this+8] over a stream of DATABLOCK records (byte type:
// 0xFF = end, else bits 0..5 = type, bit 6 = "sub-record"; then the payload) by lCount top-level records. A record's type comes from
// DATABLOCK::GetType 0x005C0060 (thiscall on the record, RET; only AL is used) and its payload size from the type (jump tables -> switch):
// 1 -> 8, 2 / 3 / 8 / 10 / 11 -> 4, 4 / 5 -> a zero-terminated string (length + 1), 7 / 9 / 12 -> the dword at +1, 6 and others -> 0; the cursor steps by
// size + 1. lCount < 0: walks forward from the cursor to the end of the level (type 6 or 0xFF), remembering up to 64 record starts in a frame array
// (the original's 0x100-byte local), and sets the cursor back to start[count + lCount] (AL = 1) or returns AL = 0 when fewer than -lCount records exist.
// lCount > 0: steps over lCount records (sub-records with bit 6 are skipped with an inlined GetType); AL = 0 when the level ends first, else AL = 1.
//
//   uint32_t __thiscall DBLK_Goto(void* this, int lCount);   // RET 4
//
// EAX AT THE RET: a bool in AL (`mov al,1` / `xor al,al`); bits 8..31 are the caller's EAX (`entryEax`) when the function returns before its first
// GetType call (lCount == 0, or the cursor already at the end of the level), else 0 (the loops leave 0x000000FF or 0 / 1 in EAX before the AL write).
// Plain C++; jump tables -> switch (DBLK_Goto_Size); the inlined `repne scasb` string length is a byte loop.
// pad 0x005BFDED(3 bytes, executed: `lea ecx,[ecx]`) and 0x005BFF3F(1 byte, executed: `nop`) are not reproduced.
// Verified in the function lab (tests/lab/DBLK_Goto.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Payload size of a record of type `type` (GetType's AL) starting at p (the four jump tables of the original are the same table).
uint32_t DBLK_Goto_Size(uint8_t type, const uint8_t* p) {
    switch (type) {
        case 1: return 8;
        case 2: case 3: case 8: case 10: case 11: return 4;
        case 4: case 5: {
            uint32_t n = 0;
            while (p[1 + n] != 0) ++n;
            return n + 1;
        }
        case 7: case 9: case 12: return h2::rd<uint32_t>(p, 1);
        default: return 0;
    }
}
}

uint32_t __fastcall DBLK_Goto(void* self, uint32_t entryEax, int32_t lCount) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint32_t hi = entryEax & 0xFFFFFF00u;
    if (lCount < 0) {
        uint8_t* list[64];
        int32_t n = 0;
        for (;;) {
            uint8_t* p = static_cast<uint8_t*>(h2::rdp(t, 8));
            uint8_t b = p[0];
            if (b != 0xFF && (b & 0x3F) == 6) break;
            if (p[0] == 0xFF) break;
            list[n++] = p;
            hi = 0;
            uint8_t ty = (uint8_t)h2::callThis<uint32_t>(0x005C0060, p);
            uint32_t sz = DBLK_Goto_Size(ty, static_cast<uint8_t*>(h2::rdp(t, 8)));
            for (;;) {
                uint8_t* q = static_cast<uint8_t*>(h2::rdp(t, 8)) + sz + 1;
                h2::wr<uint32_t>(t, 8, (uint32_t)(uintptr_t)q);
                b = q[0];
                if (b == 0xFF || ((b >> 6) & 1) == 0) break;
                ty = (uint8_t)h2::callThis<uint32_t>(0x005C0060, q);
                sz = DBLK_Goto_Size(ty, static_cast<uint8_t*>(h2::rdp(t, 8)));
            }
        }
        if (n < -lCount) return hi;
        h2::wr<uint32_t>(t, 8, (uint32_t)(uintptr_t)list[n + lCount]);
        return hi | 1u;
    }
    for (int32_t left = lCount; left != 0;) {
        uint8_t* p = static_cast<uint8_t*>(h2::rdp(t, 8));
        --left;
        if (p[0] != 0xFF && (p[0] & 0x3F) == 6) return hi;
        if (p[0] == 0xFF) return hi;
        hi = 0;
        const uint8_t ty = (uint8_t)h2::callThis<uint32_t>(0x005C0060, p);
        const uint32_t sz = DBLK_Goto_Size(ty, static_cast<uint8_t*>(h2::rdp(t, 8)));
        h2::wr<uint32_t>(t, 8, (uint32_t)(uintptr_t)(static_cast<uint8_t*>(h2::rdp(t, 8)) + sz + 1));
        for (;;) {
            uint8_t* q = static_cast<uint8_t*>(h2::rdp(t, 8));
            const uint8_t b = q[0];
            if (b == 0xFF || ((b >> 6) & 1) == 0) break;
            const uint8_t ty2 = (b == 0xFF) ? b : (uint8_t)(b & 0x3F);      // the inlined GetType (b == 0xFF cannot happen here: tested above)
            h2::wr<uint32_t>(t, 8, (uint32_t)(uintptr_t)(q + DBLK_Goto_Size(ty2, q) + 1));
        }
        if (left == 0) break;
    }
    return hi | 1u;
}

} // namespace h2::impl
