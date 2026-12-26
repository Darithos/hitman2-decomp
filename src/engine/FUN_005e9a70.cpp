// FUN_005e9a70 -- 0x005E9A70 -- vm_image_info.cpp: the MD5 block compression (RFC 1321 MD5Transform): state[4] at this+0x00..+0x0C, one 64-byte block `block`.
//
//   uint32_t __thiscall FUN_005e9a70(uint32_t* this /*state*/, const uint8_t* block);   // ECX = this (`mov esi,ecx`), RET 4
//
//   a,b,c,d = state[0..3];                 // read BEFORE the decode call, kept in registers / the local at [esp+0x10]
//   0x005EA3D0(x, block, 0x40);            // decode 64 bytes into the 16 little-endian dwords x[16] (stdcall RET 0xC; the original also loads ECX = this)
//   64 steps a = b + rotl(a + f(b,c,d) + x[k] + T[i], s)  (rounds F, G, H, I; constants T[i] = floor(|sin(i+1)| * 2^32), shifts and indices of RFC 1321)
//   state[0] += a; state[1] += b; state[2] += c; state[3] += d;   // state re-read from memory after the rounds (`mov ebp,[esi]` ...), written in this order
//
// EAX at the RET: the new state[3] (`add eax,edi ; mov [esi+0xc],eax`), all 32 bits.
// The original spills temporaries into its own argument slot [esp+0x58] (the `block` dword; writes own arg slot, callee-pop thiscall RET 4, so no caller sees it) and into the local
// copy of a at [esp+0x10]; no x[] wipe after the rounds (the RFC's memset is absent in this build). Equivalent boolean forms of F / G (the compiler's `~b&d | b&c` etc.) give identical bits.
// The 64 constants and shifts were checked against the listing; the message indices are proven by the lab (every x[k] random).
// No branch, no loop in the original. Verified in the function lab (tests/lab/FUN_005e9a70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Md5Rotl(uint32_t v, unsigned s) { return (v << s) | (v >> (32u - s)); }
inline uint32_t Md5F(uint32_t b, uint32_t c, uint32_t d) { return (b & c) | (~b & d); }
inline uint32_t Md5G(uint32_t b, uint32_t c, uint32_t d) { return (b & d) | (c & ~d); }
inline uint32_t Md5H(uint32_t b, uint32_t c, uint32_t d) { return b ^ c ^ d; }
inline uint32_t Md5I(uint32_t b, uint32_t c, uint32_t d) { return c ^ (b | ~d); }
} // namespace

#define MD5_STEP(f, a, b, c, d, k, s, t) a = b + Md5Rotl(a + f(b, c, d) + x[k] + (uint32_t)(t), s)

uint32_t __fastcall FUN_005e9a70(void* self, void* /*edx*/, uint32_t block) {
    uint32_t a = h2::rd<uint32_t>(self, 0x0);
    uint32_t c = h2::rd<uint32_t>(self, 0x8);
    uint32_t d = h2::rd<uint32_t>(self, 0xC);
    uint32_t b = h2::rd<uint32_t>(self, 0x4);
    uint32_t x[16];   // the original's 64-byte local at [esp+0x14] (frame 0x44 = a + x[16]); the decode writes all 64 bytes
    h2::callThis<uint32_t>(0x005EA3D0, self, (uint32_t)(uintptr_t)x, block, 0x40u);

    // Round 1
    MD5_STEP(Md5F, a, b, c, d,  0,  7, 0xd76aa478); MD5_STEP(Md5F, d, a, b, c,  1, 12, 0xe8c7b756);
    MD5_STEP(Md5F, c, d, a, b,  2, 17, 0x242070db); MD5_STEP(Md5F, b, c, d, a,  3, 22, 0xc1bdceee);
    MD5_STEP(Md5F, a, b, c, d,  4,  7, 0xf57c0faf); MD5_STEP(Md5F, d, a, b, c,  5, 12, 0x4787c62a);
    MD5_STEP(Md5F, c, d, a, b,  6, 17, 0xa8304613); MD5_STEP(Md5F, b, c, d, a,  7, 22, 0xfd469501);
    MD5_STEP(Md5F, a, b, c, d,  8,  7, 0x698098d8); MD5_STEP(Md5F, d, a, b, c,  9, 12, 0x8b44f7af);
    MD5_STEP(Md5F, c, d, a, b, 10, 17, 0xffff5bb1); MD5_STEP(Md5F, b, c, d, a, 11, 22, 0x895cd7be);
    MD5_STEP(Md5F, a, b, c, d, 12,  7, 0x6b901122); MD5_STEP(Md5F, d, a, b, c, 13, 12, 0xfd987193);
    MD5_STEP(Md5F, c, d, a, b, 14, 17, 0xa679438e); MD5_STEP(Md5F, b, c, d, a, 15, 22, 0x49b40821);
    // Round 2
    MD5_STEP(Md5G, a, b, c, d,  1,  5, 0xf61e2562); MD5_STEP(Md5G, d, a, b, c,  6,  9, 0xc040b340);
    MD5_STEP(Md5G, c, d, a, b, 11, 14, 0x265e5a51); MD5_STEP(Md5G, b, c, d, a,  0, 20, 0xe9b6c7aa);
    MD5_STEP(Md5G, a, b, c, d,  5,  5, 0xd62f105d); MD5_STEP(Md5G, d, a, b, c, 10,  9, 0x02441453);
    MD5_STEP(Md5G, c, d, a, b, 15, 14, 0xd8a1e681); MD5_STEP(Md5G, b, c, d, a,  4, 20, 0xe7d3fbc8);
    MD5_STEP(Md5G, a, b, c, d,  9,  5, 0x21e1cde6); MD5_STEP(Md5G, d, a, b, c, 14,  9, 0xc33707d6);
    MD5_STEP(Md5G, c, d, a, b,  3, 14, 0xf4d50d87); MD5_STEP(Md5G, b, c, d, a,  8, 20, 0x455a14ed);
    MD5_STEP(Md5G, a, b, c, d, 13,  5, 0xa9e3e905); MD5_STEP(Md5G, d, a, b, c,  2,  9, 0xfcefa3f8);
    MD5_STEP(Md5G, c, d, a, b,  7, 14, 0x676f02d9); MD5_STEP(Md5G, b, c, d, a, 12, 20, 0x8d2a4c8a);
    // Round 3
    MD5_STEP(Md5H, a, b, c, d,  5,  4, 0xfffa3942); MD5_STEP(Md5H, d, a, b, c,  8, 11, 0x8771f681);
    MD5_STEP(Md5H, c, d, a, b, 11, 16, 0x6d9d6122); MD5_STEP(Md5H, b, c, d, a, 14, 23, 0xfde5380c);
    MD5_STEP(Md5H, a, b, c, d,  1,  4, 0xa4beea44); MD5_STEP(Md5H, d, a, b, c,  4, 11, 0x4bdecfa9);
    MD5_STEP(Md5H, c, d, a, b,  7, 16, 0xf6bb4b60); MD5_STEP(Md5H, b, c, d, a, 10, 23, 0xbebfbc70);
    MD5_STEP(Md5H, a, b, c, d, 13,  4, 0x289b7ec6); MD5_STEP(Md5H, d, a, b, c,  0, 11, 0xeaa127fa);
    MD5_STEP(Md5H, c, d, a, b,  3, 16, 0xd4ef3085); MD5_STEP(Md5H, b, c, d, a,  6, 23, 0x04881d05);
    MD5_STEP(Md5H, a, b, c, d,  9,  4, 0xd9d4d039); MD5_STEP(Md5H, d, a, b, c, 12, 11, 0xe6db99e5);
    MD5_STEP(Md5H, c, d, a, b, 15, 16, 0x1fa27cf8); MD5_STEP(Md5H, b, c, d, a,  2, 23, 0xc4ac5665);
    // Round 4
    MD5_STEP(Md5I, a, b, c, d,  0,  6, 0xf4292244); MD5_STEP(Md5I, d, a, b, c,  7, 10, 0x432aff97);
    MD5_STEP(Md5I, c, d, a, b, 14, 15, 0xab9423a7); MD5_STEP(Md5I, b, c, d, a,  5, 21, 0xfc93a039);
    MD5_STEP(Md5I, a, b, c, d, 12,  6, 0x655b59c3); MD5_STEP(Md5I, d, a, b, c,  3, 10, 0x8f0ccc92);
    MD5_STEP(Md5I, c, d, a, b, 10, 15, 0xffeff47d); MD5_STEP(Md5I, b, c, d, a,  1, 21, 0x85845dd1);
    MD5_STEP(Md5I, a, b, c, d,  8,  6, 0x6fa87e4f); MD5_STEP(Md5I, d, a, b, c, 15, 10, 0xfe2ce6e0);
    MD5_STEP(Md5I, c, d, a, b,  6, 15, 0xa3014314); MD5_STEP(Md5I, b, c, d, a, 13, 21, 0x4e0811a1);
    MD5_STEP(Md5I, a, b, c, d,  4,  6, 0xf7537e82); MD5_STEP(Md5I, d, a, b, c, 11, 10, 0xbd3af235);
    MD5_STEP(Md5I, c, d, a, b,  2, 15, 0x2ad7d2bb); MD5_STEP(Md5I, b, c, d, a,  9, 21, 0xeb86d391);

    h2::wr<uint32_t>(self, 0x0, h2::rd<uint32_t>(self, 0x0) + a);
    h2::wr<uint32_t>(self, 0x4, h2::rd<uint32_t>(self, 0x4) + b);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) + c);
    const uint32_t d2 = h2::rd<uint32_t>(self, 0xC) + d;
    h2::wr<uint32_t>(self, 0xC, d2);
    return d2;
}

#undef MD5_STEP

} // namespace h2::impl
