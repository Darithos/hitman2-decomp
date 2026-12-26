// Differential test: FUN_004267b0 (0x004267B0, __thiscall, one stack argument = the walker object a, RET 4, EAX = the result of the last virtual call) against the original code.
// Global g_pSysInterface (0x006A8C64, read once) through the sysif fixture: [engine+0xAD8] -> X, [X+8] = the value handed to 0x004268C0 (mocked at 0x004267D7 and 0x00426845: __thiscall,
// 2 stack arguments, RET 8; it logs and sometimes clears / sets bits of the bitmap so the re-read of the byte after the call matters). 0x00472240 (`mov eax,[ecx+4]`) runs for real.
// a = {+0 stream object (vtable slot 2: one argument, slot 4 (+0x10): pointer + byte count, RET 8: a naked pass-through mock that logs the 4 bytes behind the pointer and the kind of entry EAX,
// and sometimes returns its entry EAX), +8 bitmap pointer, +0xC byte count 0..4}. Blocks are 0x70 bytes (flag word at +0x3C random, chain pointer at +0x50 zero or into a chain of nodes).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004267b0.cpp"

namespace {
static uint32_t __fastcall M_4268C0(void* self, void*, void* a, void* p) {
    lab::rec(0x004268C0, self, a, p);
    uint8_t* bits = (uint8_t*)(uintptr_t)lab::get32(a, 8);
    for (int k = 0; k < 4; ++k) {
        const uint32_t r = lab::ret32();
        if ((r & 7) == 0) bits[k] = 0;
        else if ((r & 7) == 1) bits[k] = (uint8_t)(r >> 8);
        else if ((r & 7) == 2) bits[k] &= (uint8_t)(r >> 8);
    }
    return lab::ret32();
}
static uint32_t __cdecl M_Slot4_body(uint32_t entryEax, void* self, const uint8_t* p, uint32_t n) {
    const uint32_t vtp = *(const uint32_t*)self;
    const uint32_t cls = entryEax == vtp ? 1u : 2u;                          // the call must enter with EAX = the vtable pointer
    lab::rec(4, self, cls, n);
    for (uint32_t k = 0; k < n && k < 8; ++k) lab::g_env.log.push_back(p[k]);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? entryEax : r;
}
__declspec(naked) void __fastcall M_Slot4(void* /*self*/, void* /*edx*/, void* /*p*/, uint32_t /*n*/) {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call M_Slot4_body
        add  esp, 16
        ret  8
    }
}
}

LAB_TEST(0x004267B0, 257, FUN_004267b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004267B0;
    lab::CallMocks cm;
    cm.mock(0x004268C0, (void*)&M_4268C0);
    cm.sites({0x004267D7, 0x00426845});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t poolObj[0x10];
    alignas(16) static uint8_t blocks[0x1000];
    alignas(16) static uint8_t chain[6][0x60];
    alignas(16) uint8_t a[0x20];
    alignas(16) uint8_t stream[0x10];
    alignas(16) uint8_t bitmap[8];
    alignas(16) uint8_t X[0x10];
    lab::SysIf sys;
    lab::MockVT streamVt;
    streamVt.set(2, (void*)&lab::MockU32<2, uint32_t>::fn);
    streamVt.set(4, (void*)&M_Slot4);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(poolObj, sizeof poolObj);
    sc.add(blocks, sizeof blocks);
    sc.add(chain, sizeof chain);
    sc.add(a, sizeof a);
    sc.add(stream, sizeof stream);
    sc.add(bitmap, sizeof bitmap);
    sc.add(X, sizeof X);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, poolObj, sizeof poolObj);
        lab::fill(c.rng, blocks, sizeof blocks);
        lab::fill(c.rng, chain, sizeof chain);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, bitmap, sizeof bitmap);
        lab::fill(c.rng, X, sizeof X);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAD8, X);
        lab::putp(self, 0x14, poolObj);
        lab::putp(poolObj, 4, blocks);
        lab::putp(a, 0, stream);
        lab::putp(a, 8, bitmap);
        lab::put32(a, 0xC, c.rng.below(6) == 0 ? 0u : 1 + c.rng.below(4));
        lab::putp(stream, 0, streamVt.slot);
        for (int n = 0; n < 6; ++n) {                                           // chain nodes: next pointer at +0x50
            const bool end = n == 5 || c.rng.below(3) == 0;
            lab::putp(chain[n], 0x50, end ? nullptr : (void*)chain[n + 1]);
        }
        for (int b = 0; b < 32; ++b) {                                          // block chain heads: none (most) or into the chain nodes
            const uint32_t r = c.rng.below(10);
            lab::putp(blocks + b * 0x70, 0x50, r < 5 ? nullptr : (void*)chain[r - 5]);
            if (c.rng.below(4) == 0) lab::put32(blocks + b * 0x70, 0x3C, 0);    // flag clear: the block is processed
        }
        for (int k = 0; k < 8; ++k) if (c.rng.below(4) == 0) bitmap[k] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004267b0(self, nullptr, a); });
    }
}
