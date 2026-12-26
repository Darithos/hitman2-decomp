// FUN_005c0260 -- 0x005C0260 -- dblk.cpp: read `count` consecutive typed values from the data block at [this+8] into the BYTE array `out` as booleans (record = tag byte + payload; tag 0xFF stays 0xFF, else
// tag & 0x3F), advancing the cursor [this+8] past each record. Sibling of DBLK_Get (0x005C0070) with the same cursor-advance switch.
//
//   uint32_t __thiscall FUN_005c0260(void* this, uint8_t* out, int count);        // RET 8
//
//   count <= 0 (signed `jle`): return at once with the CALLER's EAX (nothing writes EAX before: `entryEax`).
//   per record i: type 3 (tag != 0xFF and (tag & 0x3F) == 3) -> out[i] = ([rec+1] != 0) ; any other type -> the NULL-HANDLER pattern: `mov eax,[0x006643D4] ; mov eax,[eax] ; test eax,eax ; je int3 ; call eax`
//   ([0x006643D4] holds 0x006A8C88, the handler pointer cell; ECX = rec at the call; the result is ignored).
//   cursor advance: e = t-1 (unsigned) <= 11 ? table[e] : default; table bytes at 0x005C0318 = 0,1,1,2,2,4,3,1,3,1,1,3 -> jump table 0x005C0304: 0 -> 8 bytes, 1 -> 4 bytes, 2 -> strlen + 1 (`repne scasb`,
//   EAX = 0), 3 -> the dword at rec+1, 4 and e > 11 -> 0;  cursor = rec + that + 1;  loop while ++i < count (signed).
// EAX AT THE RET: after the loop EAX = the table index (0..4: `movzx eax,byte [eax+0x5C0318]`; the strlen case clears it to 0) of the last record, or e = t - 1 when e > 11 (jump to the default): full 32 bits; the count <= 0 path returns entryEax. cov_waiver +0x32..+0x34: the INT3 of the null handler and the
// 2-byte `jmp 0x005C02A4` behind it (reached only after the trap; the coverage tracer records nothing after a resumed INT3). Verified in tests/lab/FUN_005c0260.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include <intrin.h>

namespace h2::impl {

namespace {
const uint8_t kFUN_005c0260_Idx[12] = {0, 1, 1, 2, 2, 4, 3, 1, 3, 1, 1, 3};
} // namespace

uint32_t __fastcall FUN_005c0260(void* self, uint32_t entryEax, void* out, int count) {
    if (count <= 0) return entryEax;
    uint8_t* o = static_cast<uint8_t*>(out);
    uint32_t eax = 0;
    for (int i = 0; i < count; ) {
        void* const rec = h2::rdp(self, 8);
        const uint32_t tag = h2::rd<uint8_t>(rec, 0);
        if (tag != 0xFFu && (tag & 0x3Fu) == 3u) {
            o[i] = h2::rd<uint32_t>(rec, 1) != 0 ? 1 : 0;
        } else {
            const uint32_t handler = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
            if (handler != 0) reinterpret_cast<void(__fastcall*)(void*, void*)>(static_cast<uintptr_t>(handler))(rec, nullptr);
            else __debugbreak();                                          // int3 (then `jmp 0x005C02A4`: straight on to the cursor advance)
        }
        void* const rec2 = h2::rdp(self, 8);
        const uint32_t tag2 = h2::rd<uint8_t>(rec2, 0);
        const uint32_t t2 = (tag2 == 0xFFu) ? 0xFFu : (tag2 & 0x3Fu);
        const uint32_t e2 = t2 - 1;
        eax = e2;
        uint32_t adv = 0;
        if (e2 <= 0xB) {
            eax = kFUN_005c0260_Idx[e2];                                  // `movzx eax,byte [eax+0x5C0318]` overwrites EAX with the table index
            switch (kFUN_005c0260_Idx[e2]) {
                case 0: adv = 8; break;
                case 1: adv = 4; break;
                case 2: {
                    uint32_t k = 0;
                    const uint8_t* s = static_cast<const uint8_t*>(rec2) + 1;
                    while (s[k] != 0) ++k;
                    adv = k + 1;
                    eax = 0;
                    break;
                }
                case 3: adv = h2::rd<uint32_t>(rec2, 1); break;
                default: adv = 0; break;
            }
        }
        h2::wr<uint32_t>(self, 8, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec2)) + adv + 1);
        ++i;
    }
    return eax;
}

} // namespace h2::impl
