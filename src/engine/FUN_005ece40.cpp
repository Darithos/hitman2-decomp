// FUN_005ece40 -- 0x005ECE40 -- sound.cpp: debug dump of the sound groups (its output was compiled out): for each group i (count this+0x8065, re-read every pass) it builds a text line in a
// 512-byte stack buffer: buf[0] = the byte global 0x006A537C, the rest zeroed, sprintf(buf, 0x0069CDC8, i), then appends one type name per entry of the group record
// this+0x8071+0x110*i (entry count [rec], entry types at rec+0xC+8*j): type 1 -> 6 bytes of 0x0069CD9C, 2 -> 8 bytes of 0x0069CDA4, 3 -> 16 bytes of 0x0069CDB8 (read once per group, before
// the entries), other -> 9 bytes of 0x0069CDAC; the buffer is then dropped.
//
//   uint32_t __thiscall FUN_005ece40(void* this);   // plain RET, no stack args; EAX = this+0x8065 as last read (the loop bound)
//
// 0x005A1407 = sprintf (__cdecl, variadic: buf, format, i; `add esp,0xC`). Plain C++ (loops as loops). The appends reproduce the original's `repne scasb` strlen + raw dword / word / byte stores
// into the 512-byte buffer (R2: same room). pad 005ECE6E(2 bytes `mov edi,edi`, executed once) / 005ECEC9(7 bytes `lea esp,[esp]`, executed once per non-empty group): not reproduced.
// Verified in the function lab (tests/lab/FUN_005ece40.cpp).
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ece40(void* self, void* /*edx*/) {
    uint8_t* const t = (uint8_t*)self;
    volatile char buf[0x200];
    uint32_t count = h2::rd<uint32_t>(t, 0x8065);
    for (int32_t i = 0; i < (int32_t)count; ++i, count = h2::rd<uint32_t>(t, 0x8065)) {
        buf[0] = (char)h2::g<uint8_t>(0x006A537C);
        for (int k = 1; k < 0x200; ++k) buf[k] = 0;
        h2::callCdecl<uint32_t>(0x005A1407, (char*)buf, h2::gaddr(0x0069CDC8), (uint32_t)i);
        const uint8_t* const rec = t + 0x8071 + 0x110 * i;
        const int32_t n = h2::rd<int32_t>(rec, 0);
        if (n > 0) {
            const uint32_t d3 = h2::g<uint32_t>(0x0069CDC4);
            const uint32_t d2 = h2::g<uint32_t>(0x0069CDC0);
            const uint32_t d1 = h2::g<uint32_t>(0x0069CDBC);
            const uint32_t d0 = h2::g<uint32_t>(0x0069CDB8);
            for (int32_t j = 0; j < n; ++j) {
                const uint32_t type = h2::rd<uint32_t>(rec, 0xC + 8 * j);
                size_t len = 0;
                while (buf[len] != 0) ++len;
                volatile char* p = buf + len;
                auto put32 = [&](int o, uint32_t v) { for (int b = 0; b < 4; ++b) p[o + b] = (char)(v >> (8 * b)); };
                if (type == 1) {
                    put32(0, h2::g<uint32_t>(0x0069CD9C));
                    const uint16_t w = h2::g<uint16_t>(0x0069CDA0);
                    p[4] = (char)w; p[5] = (char)(w >> 8);
                } else if (type == 2) {
                    const uint32_t a = h2::g<uint32_t>(0x0069CDA4), b = h2::g<uint32_t>(0x0069CDA8);
                    put32(0, a); put32(4, b);
                } else if (type == 3) {
                    put32(0, d0); put32(4, d1); put32(8, d2); put32(12, d3);
                } else {
                    const uint32_t a = h2::g<uint32_t>(0x0069CDAC), b = h2::g<uint32_t>(0x0069CDB0);
                    put32(0, a); put32(4, b);
                    p[8] = (char)h2::g<uint8_t>(0x0069CDB4);
                }
            }
        }
    }
    return count;
}

} // namespace h2::impl
