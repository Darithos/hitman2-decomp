// CConfigReader_ExtractMappingActivation -- 0x00406CB0 -- configreader.cpp: parses the activation word of a key mapping: clears the four activation fields, then compares the word
// (case-insensitively, 0x00619070) against nine keyword strings in .data; the first eight set the dword this+0xB1 (2, 8, 3, 5, 1, 6, 7, 4), the ninth sets the byte this+0xB0 = 1.
//
//   uint32_t __thiscall CConfigReader_ExtractMappingActivation(void* this, const char* word);   // RET 4
//
//   this[0xB0] = 0 (byte); this[0xB1] = 0 (dword, unaligned); this[0xB5] = this[0xB6] = 0 (bytes);
//   for each (str, val) in table: if (0x00619070(word, str) == 0) { this[0xB1] = val; return 0; }   // __cdecl (plain RET, `add esp,8`), two args
//   r = 0x00619070(word, 0x00680EA0); if (r == 0) this[0xB0] = 1; return r;
//
// EAX: 0 on every early return (the compare result that was just tested), the last compare's full result otherwise (0x00619070 returns an int on every path). Plain C++.
// Verified in the function lab (tests/lab/CConfigReader_ExtractMappingActivation.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CConfigReader_ExtractMappingActivation(void* self, void* /*edx*/, const char* word) {
    static const uint32_t kTable[8][2] = {
        {0x00680E94u, 2u}, {0x00680E58u, 8u}, {0x00680E8Cu, 3u}, {0x00681210u, 5u},
        {0x00680E98u, 1u}, {0x00680E6Cu, 6u}, {0x00680E60u, 7u}, {0x00680E84u, 4u},
    };
    h2::wr<uint8_t>(self, 0xB0, 0);
    h2::wr<uint32_t>(self, 0xB1, 0u);
    h2::wr<uint8_t>(self, 0xB5, 0);
    h2::wr<uint8_t>(self, 0xB6, 0);
    for (int i = 0; i < 8; ++i) {
        if (h2::callCdecl<uint32_t>(0x00619070, word, h2::gaddr(kTable[i][0])) == 0) {
            h2::wr<uint32_t>(self, 0xB1, kTable[i][1]);
            return 0u;
        }
    }
    const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, word, h2::gaddr(0x00680EA0));
    if (r == 0) h2::wr<uint8_t>(self, 0xB0, 1);
    return r;
}

} // namespace h2::impl
