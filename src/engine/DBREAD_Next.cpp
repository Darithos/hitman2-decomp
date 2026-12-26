// DBREAD_Next -- 0x005C1050 -- dbread.cpp: advance the read cursor [this] over ONE record of a byte stream, the record length depending on the type in the low 6 bits of its first byte.
//
//   uint32_t __thiscall DBREAD_Next(void* this);        // plain RET, no stack argument (ECX = this only; EDX is not read)
//
//   p = [this] ; t = (p[0] & 0x3F) - 1 ;                 // `xor eax,eax ; mov al,[edx] ; and eax,0x3f ; dec eax`: EAX = t as a full dword (0xFFFFFFFF for type 0)
//   if (t > 10 (unsigned)) return t ;                    // `ja`: the cursor is not moved
//   switch (table 0x005C10B4 [t] -> targets 0x005C10A0):   t = 0                 -> [this] = p + 9, EAX = t
//                                                          t = 1, 2, 7, 9, 10    -> [this] = p + 5, EAX = t
//                                                          t = 3, 4              -> [this] = p + strlen(p + 1) + 2, EAX = 0   (`repne scasb` with EAX = 0)
//                                                          t = 6, 8              -> EAX = [p + 1] ; [this] = p + 1 + EAX
//                                                          t = 5                 -> nothing moves, EAX = t
//   (the byte table at 0x005C10B4 is 00 01 01 02 02 04 03 01 03 01 01, the dword table at 0x005C10A0 is 5C107B 5C1082 5C1089 5C1070 5C109E: read from the exe, written here as a switch.)
// EAX at the ret: always written in full (see the cases above). ECX / EDX are clobbered, nothing the callers could keep. The only caller-visible effect is [this] and EAX.
// Verified in the function lab (tests/lab/DBREAD_Next.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall DBREAD_Next(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0);
    const uint32_t t = static_cast<uint32_t>(h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0) & 0x3F) - 1u;
    if (t > 10u) return t;
    switch (t) {
        case 0:
            h2::wr<uint32_t>(self, 0, p + 9u);
            return t;
        case 1: case 2: case 7: case 9: case 10:
            h2::wr<uint32_t>(self, 0, p + 5u);
            return t;
        case 3: case 4: {
            uint32_t n = 0;
            while (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p + 1u)), n) != 0) ++n;   // repne scasb over p+1.., EAX = 0
            h2::wr<uint32_t>(self, 0, p + n + 2u);
            return 0u;
        }
        case 6: case 8: {
            const uint32_t len = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 1);
            h2::wr<uint32_t>(self, 0, len + p + 1u);
            return len;
        }
        default:
            return t;       // t == 5
    }
}

} // namespace h2::impl
