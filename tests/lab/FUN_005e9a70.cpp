// Differential test: FUN_005e9a70 (0x005E9A70, __thiscall(block), RET 4) against the original code: the MD5 block compression of state[4] at this+0x00..+0x0C with one 64-byte block.
// The decode 0x005EA3D0 (stdcall RET 0xC: dst, src, n; the original loads ECX = this, the mock logs it) is mocked at 0x005E9A96 and does what the real one does: copies n (= 0x40) bytes
// src -> dst as little-endian dwords, so every x[k] is the random block content and a wrong message index, constant or shift gives a different state. The block is random each case;
// every 8th case uses an all-zero / all-0xFF block or state. EAX = the new state[3] (full EAX). No branch: one path, every instruction runs in every case.
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e9a70.cpp"

namespace {
uint32_t __fastcall Fn5e9a70_Decode(void* self, void*, uint32_t dst, uint32_t src, uint32_t n) {
    lab::rec(0x005EA3D0, self, src, n);   // dst is the caller's stack buffer (address differs between the two runs): not logged; its use is proven by the state, which depends on every x[k]
    const uint32_t m = (n + 3u) & ~3u;   // the real decode rounds n up to whole dwords (n = 0x40 here)
    std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), m);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E9A70, 2311, FUN_005e9a70) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E9A70;
    lab::CallMocks cm;
    cm.mock(0x005EA3D0, (void*)&Fn5e9a70_Decode);
    cm.sites({0x005E9A96});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t block[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(block, sizeof block);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, block, sizeof block);
        if (i % 8 == 1) std::memset(block, 0, sizeof block);
        if (i % 8 == 3) std::memset(block, 0xFF, sizeof block);
        if (i % 8 == 5) std::memset(self, 0, 0x10);
        if (i % 8 == 7) std::memset(self, 0xFF, 0x10);
        if (i == 0) {   // RFC 1321 initial state and the padded empty message: MD5("") = d41d8cd98f00b204e9800998ecf8427e
            lab::put32(self, 0x0, 0x67452301u); lab::put32(self, 0x4, 0xefcdab89u);
            lab::put32(self, 0x8, 0x98badcfeu); lab::put32(self, 0xC, 0x10325476u);
            std::memset(block, 0, sizeof block);
            block[0] = 0x80;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, (uint32_t)(uintptr_t)block); },
                  [&] { return h2::impl::FUN_005e9a70(self, nullptr, (uint32_t)(uintptr_t)block); });
    }
}
