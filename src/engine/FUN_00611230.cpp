// FUN_00611230 -- 0x00611230 -- zcollisionbox.cpp (engine/drawing): resolve a moving point against the collision planes collected in a contact set, then drop the
// contacts that were consumed. Callers: FUN_00611a20 (two sites), MovingSphereCollision, 0x006118AB.
//
//   uint32_t __thiscall FUN_00611230(void* this, float* pos, uint32_t a, uint32_t b, ContactSet* set);   // RET 0x10; ECX = this (`mov edi,ecx`)
//
//   set: +0 count, then contacts of 0x48 bytes at +0x10 (byte +0x44 = consumed); the flags at set+0x54 / +0x9C / +0xE4 are the byte +0x44 of contacts 0 / 1 / 2.
//   n = set->count;  (kept in the function's own argument slot `set`: writes own arg slot, RET 0x10 callee-pop)
//   for (k = 0; k < n; ++k) 0x0060FF40(this, &contact[k], a, b);                       (RET 0xC)
//   switch (set->count) {                                                                (re-read; jump table 0x0061142C for 0..4: jump table -> switch)
//     case 0: return 0;                                                                  (EAX = the count just read)
//     case 1: return 0x00610690(this, pos, set, 0);                                      (RET 0xC; it writes all of EAX on every path: `mov eax,[esp+0xc]` first)
//     case 2: 0x006109C0(this, pos, set, 0, 1); break;                                   (RET 0x10)
//     case 3: try the three ways of sliding along two of the three planes, each on a local copy L of *pos:
//             L = *pos; 0x006109C0(this, &L, set, 0, 1); if (0x00610980(this, &L, set, 2) & 0xFF) { set[0xE4] = 1; *pos = L; break; }
//             set[0x54] = set[0x9C] = 0; L = *pos; 0x006109C0(this, &L, set, 0, 2); if (0x00610980(this, &L, set, 1)) { set[0x9C] = 1; *pos = L; break; }
//             set[0x54] = set[0xE4] = 0; L = *pos; 0x006109C0(this, &L, set, 1, 2); if (0x00610980(this, &L, set, 0)) { set[0x54] = 1; *pos = L; break; }
//             set[0x9C] = set[0xE4] = 0; *pos = {0, 0, 0}; break;
//     case 4: the script engine's null handler [[0x006643D4]] (= the global 0x006A8C88) is called, or INT3 when it is 0; break;
//     default: break; }
//   compact: keep the contacts whose byte +0x44 is 0 (copied down, 0x48 bytes with `rep movsd`), count-- for each dropped one (over the n saved at entry);
//   return set + 0x10 + n * 0x48;                                                        (EAX = the source pointer after the loop)
// The case-4 handler call / INT3 is a NAKED thunk (FUN_00611230_NullHandler): it enters the handler with ECX = [0x006643D4] and EAX = the handler as the original
// does (the handler takes no arguments); the INT3 sits inside the original's size and the code after it is live.
// Callees (arity from their own RET n; 0x0060FF40 / 0x00610690 / 0x00610980 do not read ECX themselves, the original passes ECX = this anyway, so callThis keeps it):
// 0x0060FF40 RET 0xC, 0x00610690 RET 0xC, 0x006109C0 thiscall RET 0x10, 0x00610980 RET 0xC (AL only: tested with `test al,al`).
// pad 0x0061124B(1, nop) / 0x0061124C(4, lea esp,[esp]) before the first loop and 0x006113FC(4, lea esp,[esp]) before the compaction loop: executed by the original,
// not reproduced (pad 0x0061124B(1, executed), pad 0x0061124C(4, executed), pad 0x006113FC(4, executed)).
// Verified in tests/lab/FUN_00611230.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// the original's `mov ecx,[0x006643D4] ; mov eax,[ecx] ; test eax,eax ; je int3 ; call eax ; jmp on ; int3`: the handler (no arguments) or the trap; execution continues after both.
__declspec(naked) void FUN_00611230_NullHandler() {
    __asm {
        mov  ecx, dword ptr ds:[0x6643d4]
        mov  eax, dword ptr [ecx]
        test eax, eax
        je   trap
        call eax
        ret
    trap:
        int  3
        ret
    }
}

void FUN_00611230_Copy3(void* dst, const void* src) {
    const uint32_t x = h2::rd<uint32_t>(src, 0), y = h2::rd<uint32_t>(src, 4), z = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(dst, 0, x); h2::wr<uint32_t>(dst, 4, y); h2::wr<uint32_t>(dst, 8, z);
}
} // namespace

uint32_t __fastcall FUN_00611230(void* self, void* /*edx*/, void* pos, uint32_t a, uint32_t b, void* set) {
    const uint32_t n = h2::rd<uint32_t>(set, 0);
    uint8_t* const contacts = (uint8_t*)set + 0x10;
    for (uint32_t k = 0; k != n; ++k) h2::callThis<uint32_t>(0x0060FF40, self, (void*)(contacts + k * 0x48), a, b);
    struct { uint32_t v[3]; } L;                       // the original's 12-byte local at [esp+0x10]
    switch (h2::rd<uint32_t>(set, 0)) {
        case 0:
            return 0;
        case 1:
            return h2::callThis<uint32_t>(0x00610690, self, pos, set, 0u);
        case 2:
            h2::callThis<uint32_t>(0x006109C0, self, pos, set, 0u, 1u);
            break;
        case 3:
            FUN_00611230_Copy3(&L, pos);
            h2::callThis<uint32_t>(0x006109C0, self, (void*)&L, set, 0u, 1u);
            if ((h2::callThis<uint32_t>(0x00610980, self, (void*)&L, set, 2u) & 0xFFu) != 0) {
                h2::wr<uint8_t>(set, 0xE4, 1);
                FUN_00611230_Copy3(pos, &L);
                break;
            }
            h2::wr<uint8_t>(set, 0x54, 0);
            h2::wr<uint8_t>(set, 0x9C, 0);
            FUN_00611230_Copy3(&L, pos);
            h2::callThis<uint32_t>(0x006109C0, self, (void*)&L, set, 0u, 2u);
            if ((h2::callThis<uint32_t>(0x00610980, self, (void*)&L, set, 1u) & 0xFFu) != 0) {
                h2::wr<uint8_t>(set, 0x9C, 1);
                FUN_00611230_Copy3(pos, &L);
                break;
            }
            h2::wr<uint8_t>(set, 0x54, 0);
            h2::wr<uint8_t>(set, 0xE4, 0);
            {
                const uint32_t x = h2::rd<uint32_t>(pos, 0), z = h2::rd<uint32_t>(pos, 8), y = h2::rd<uint32_t>(pos, 4);   // the original's read order
                L.v[0] = x; L.v[2] = z; L.v[1] = y;
            }
            h2::callThis<uint32_t>(0x006109C0, self, (void*)&L, set, 1u, 2u);
            if ((h2::callThis<uint32_t>(0x00610980, self, (void*)&L, set, 0u) & 0xFFu) != 0) {
                h2::wr<uint8_t>(set, 0x54, 1);
                FUN_00611230_Copy3(pos, &L);
                break;
            }
            h2::wr<uint8_t>(set, 0x9C, 0);
            h2::wr<uint8_t>(set, 0xE4, 0);
            h2::wr<uint32_t>(pos, 0, 0);
            h2::wr<uint32_t>(pos, 4, 0);
            h2::wr<uint32_t>(pos, 8, 0);
            break;
        case 4:
            FUN_00611230_NullHandler();
            break;
        default:
            break;
    }
    uint8_t* src = contacts;
    uint8_t* dst = contacts;
    for (uint32_t k = n; k != 0; --k) {
        if (h2::rd<uint8_t>(src, 0x44) != 0) {
            h2::wr<uint32_t>(set, 0, h2::rd<uint32_t>(set, 0) - 1u);
        } else {
            for (int d = 0; d < 0x48; d += 4) h2::wr<uint32_t>(dst, d, h2::rd<uint32_t>(src, d));
            dst += 0x48;
        }
        src += 0x48;
    }
    return (uint32_t)(uintptr_t)src;
}

} // namespace h2::impl
