// Differential test: FUN_005dda10 (0x005DDA10, three stack arguments, RET 12, ECX not read: the original is called through a __stdcall type with garbage in ECX/EDX): insert a new 20-byte list node
// holding a string copy BEFORE the node `pos`: node = 0x005C9380(0x14) (__stdcall, RET 4, mocked at 0x005DDA13: returns the node block) ; 0x005D6750(ECX = node+8, EDX = range) (a REGISTER convention,
// no stack argument, plain RET, mocked at 0x005DDA21: logs ECX / EDX and the range's two dwords and writes 12 scripted bytes at node+8) ; [node] = pos ; [node+4] = [pos+4] ; [[pos+4]] = node ;
// [pos+4] = node ; [*pOut] = node ; EAX = pOut. Everything lives in ONE arena block so the aliasing cases happen: pos == node (the second read of [pos+4]), prev == pos / prev == node, pOut == pos or
// pos+4 or node+8. Memory is compared byte for byte; the full EAX (= the first argument) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dda10.cpp"

namespace {
uint8_t* g_node = nullptr;
uint32_t __stdcall MAlloc(uint32_t n) {
    lab::rec(0x005C9380, nullptr, n);
    return (uint32_t)(uintptr_t)g_node;
}
void __fastcall MStrCopy(void* ecx, void* edx) {
    lab::rec(0x005D6750, ecx, edx, lab::get32(edx, 0), lab::get32(edx, 4));
    for (int i = 0; i < 3; ++i) lab::put32(ecx, i * 4, lab::ret32());
}
} // namespace

LAB_TEST(0x005DDA10, 52, FUN_005dda10) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, const void*);
    const Fn original = (Fn)0x005DDA10;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&MAlloc);
    cm.mock(0x005D6750, (void*)&MStrCopy);
    cm.sites({0x005DDA13, 0x005DDA21});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x100];
    g_node = blk;                                   // the allocation: blk+0 .. blk+0x13
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* node = blk;
        uint8_t* pos = (c.rng.below(6) == 0) ? node : blk + 0x20;
        uint8_t* prev;
        switch (c.rng.below(4)) {
            case 0: prev = pos; break;
            case 1: prev = node; break;
            case 2: prev = blk + 0x60; break;
            default: prev = blk + 0x40; break;
        }
        lab::putp(pos, 4, prev);
        void* pOut;
        switch (c.rng.below(5)) {
            case 0: pOut = pos; break;
            case 1: pOut = pos + 4; break;
            case 2: pOut = node + 8; break;
            default: pOut = blk + 0xA0; break;
        }
        const void* range = blk + 0x80;             // {begin, end} of the source string: random bytes
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pOut, pos, range); },
                  [&] { return h2::impl::FUN_005dda10(nullptr, nullptr, pOut, pos, range); });
    }
    g_node = nullptr;
}
