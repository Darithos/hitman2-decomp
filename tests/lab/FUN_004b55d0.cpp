// Differential test: FUN_004b55d0 (0x004B55D0) against the original code. Register convention: ECX = out, EDX = acc, one stack argument = src (RET 4).
// *acc += *src; *out = *acc << 10; EAX = out. The three pointers are distinct blocks in most cases and alias each other in the others (out == acc, src == acc, src == out,
// all three equal), which shows the order of the reads and writes. Full EAX and every block compared.
#include "lab.h"
#include "../../src/engine/FUN_004b55d0.cpp"

LAB_TEST(0x004B55D0, 26, FUN_004b55d0) {
    typedef void*(__fastcall * Fn)(void*, void*, const void*);       // MSVC __fastcall = ECX, EDX, then the stack (callee pops): exactly the original's convention
    const Fn original = (Fn)0x004B55D0;
    alignas(16) uint8_t blk[3][16];
    lab::Scene sc;
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 5000; ++i) {
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        uint8_t* out = blk[0];
        uint8_t* acc = blk[1];
        uint8_t* src = blk[2];
        switch (i % 8) {
            case 1: out = acc; break;
            case 2: src = acc; break;
            case 3: src = out; break;
            case 4: out = acc; src = acc; break;
            case 5: out = acc; src = blk[2]; lab::put32(src, 0, 0); break;       // *src == 0
            case 6: lab::put32(acc, 0, 0xFFFFFFFFu); lab::put32(src, 0, 1); break; // carry out of the add
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(out, acc, src); }, [&] { return h2::impl::FUN_004b55d0(out, acc, src); });
    }
}
