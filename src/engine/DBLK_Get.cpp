// DBLK_Get -- 0x005C0070 -- dblk.cpp: read `count` consecutive typed values from the data block at [this+8] into the double array `out` (record = tag byte + payload; tag 0xFF is kept as 0xFF, else tag & 0x3F),
// advancing the cursor [this+8] past each record.
//
//   uint32_t __thiscall DBLK_Get(void* this, double* out, int count);        // RET 8 (do-while: count == 0 would loop 2^32 times; not driven)
//
//   per record (t = type): t == 1 -> out[i] = the 8 raw bytes at rec+1 (two dword copies) ; t == 2 -> out[i] = (double)*(float*)(rec+1) (fld dword / fstp qword) ; t == 3 -> out[i] = (double)*(int*)(rec+1) (fild / fstp) ;
//   any other type -> the NULL-HANDLER pattern: `mov eax,[0x006643D4] ; mov eax,[eax] ; test eax,eax ; je int3 ; call eax` ([0x006643D4] holds 0x006A8C88, the handler pointer cell; ECX = rec at the call).
//   cursor advance (same switch in the other dblk readers): e = t-1 (unsigned) <= 11 ? table[e] : default; table bytes at 0x005C0140 = 0,1,1,2,2,4,3,1,3,1,1,3 -> jump table 0x005C012C:
//   0 -> 8 bytes, 1 -> 4 bytes, 2 -> strlen + 1 (`repne scasb`, EAX = 0), 3 -> the dword at rec+1, 4 and e > 11 -> 0;  cursor = rec + that + 1.
// EAX AT THE RET: written on every path of the last record: EAX = e (t - 1) except the strlen case (EAX = 0): full 32 bits, no entryEax.
// x87 parts are kept as x87 (fld / fild / fstp in __asm helpers). `mov edi,edi` at 0x005C007E is alignment filler (pad 005C007E(2 bytes), skipped). cov_waiver +0x3A..+0x3B: the INT3 (handler null) and the `jmp 0x005C00C6` behind it
// (hidden 2-byte jump, reached only after the trap) are not driven (the coverage tracer records nothing after a resumed INT3). Verified in tests/lab/DBLK_Get.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include <intrin.h>

namespace h2::impl {

namespace {
__declspec(noinline) void DBLK_Get_F2D(const void* src, void* dst) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  dword ptr [eax]
        fstp qword ptr [edx]
    }
}
__declspec(noinline) void DBLK_Get_I2D(const void* src, void* dst) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fild dword ptr [eax]
        fstp qword ptr [edx]
    }
}
const uint8_t kDBLK_Get_Idx[12] = {0, 1, 1, 2, 2, 4, 3, 1, 3, 1, 1, 3};
} // namespace

uint32_t __fastcall DBLK_Get(void* self, void* /*edx*/, void* out, int count) {
    uint32_t n = static_cast<uint32_t>(count);
    uint8_t* o = static_cast<uint8_t*>(out);
    uint32_t eax = 0;
    for (;;) {
        void* const rec = h2::rdp(self, 8);
        const uint32_t tag = h2::rd<uint8_t>(rec, 0);
        const uint32_t t = (tag == 0xFFu) ? 0xFFu : (tag & 0x3Fu);
        const uint32_t e = t - 1;
        if (e == 0) {
            h2::wr<uint32_t>(o, 0, h2::rd<uint32_t>(rec, 1));
            h2::wr<uint32_t>(o, 4, h2::rd<uint32_t>(rec, 5));
        } else if (e == 1) {
            DBLK_Get_F2D(static_cast<uint8_t*>(rec) + 1, o);
        } else if (e == 2) {
            DBLK_Get_I2D(static_cast<uint8_t*>(rec) + 1, o);
        } else {
            const uint32_t handler = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
            if (handler != 0) {
                reinterpret_cast<void(__fastcall*)(void*, void*)>(static_cast<uintptr_t>(handler))(rec, nullptr);
            } else {
                __debugbreak();                                          // int3 (then `jmp 0x005C00C6`: straight on to the cursor advance)
            }
        }
        void* const rec2 = h2::rdp(self, 8);
        const uint32_t tag2 = h2::rd<uint8_t>(rec2, 0);
        const uint32_t t2 = (tag2 == 0xFFu) ? 0xFFu : (tag2 & 0x3Fu);
        const uint32_t e2 = t2 - 1;
        eax = e2;
        uint32_t adv = 0;
        if (e2 <= 0xB) {
            switch (kDBLK_Get_Idx[e2]) {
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
        if (n == 1) break;
        --n;
        o += 8;
    }
    return eax;
}

} // namespace h2::impl
