// Differential test: FUN_00425d60 (0x00425D60, thiscall, 1 stack argument, RET 4; C++ with a naked EAX-preload thunk for the two frees). Full EAX compared.
// Mocks: the stream's slot 2 (one argument) and slot 4 (pointer, size: logs the bytes behind the pointer, not the pointer: several are stack locals), 0x00428DA0 / 0x00425F90 /
// 0x004261F0 / 0x00426040 (thiscall RET 4), 0x005AE000 (thiscall getter: returns the count n: 0, multiples of 112, values up to 200000 so that the bit-set stays <= 0x100 bytes),
// 0x004DFA10 (cdecl alloc: returns one of three 0x100-byte buffers, the first two distinct), 0x00426300 / 0x004267B0 (thiscall RET 4 on the 7-dword struct: log its first four
// dwords; 0x00426300 sometimes rewrites the struct's b1 pointer (to the third buffer) and the byte count (smaller), which the original re-reads), 0x004029D0 (naked cdecl free:
// logs its argument; returns its ENTRY EAX one time in 3 (pass-through), else a random value). g_pSysInterface: lab::SysIf (engine+0xC is written to the stream).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00425d60.cpp"

namespace {
alignas(16) uint8_t g_buf_425d60[3][0x100];
uint32_t __fastcall MS2_425d60(void* self, void*, uint32_t tag) { lab::rec(2, self, tag); return lab::ret32(); }
uint32_t __fastcall MS4_425d60(void* self, void*, const uint8_t* p, uint32_t n) {
    lab::rec(4, self, n);
    for (uint32_t i = 0; i < n && i < 16; ++i) lab::g_env.log.push_back(p[i]);
    return lab::ret32();
}
uint32_t __fastcall MCount_425d60(void* self, void*) {
    lab::rec(0x005AE000, self);
    const uint32_t r = lab::ret32();
    switch (r % 4u) {
        case 0: return 0u;
        case 1: return 112u * ((r >> 4) % 1800u);
        default: return (r >> 4) % 200000u;
    }
}
uint32_t __cdecl MAlloc_425d60(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    static int k = 0;
    k ^= 1;
    return (uint32_t)(uintptr_t)g_buf_425d60[k];
}
uint32_t __fastcall MW_426300_425d60(void* self, void*, uint32_t* w) {
    lab::rec(0x00426300, self, w[0], w[1], w[2], w[3]);
    const uint32_t r = lab::ret32();
    if (r % 3u == 0) { w[2] = (uint32_t)(uintptr_t)g_buf_425d60[2]; w[3] = w[3] / 2u; }
    w[4] = lab::ret32(); w[5] = lab::ret32(); w[6] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MW_4267B0_425d60(void* self, void*, const uint32_t* w) { lab::rec(0x004267B0, self, w[0], w[1], w[2], w[3]); return lab::ret32(); }
uint32_t __cdecl HFree_425d60(uint32_t p, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, p);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFree_425d60() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HFree_425d60
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00425D60, 556, FUN_00425d60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00425D60;
    alignas(16) static uint8_t self[0x80], stream[0x10];
    lab::MockVT svt;
    svt.set(2, (void*)&MS2_425d60);
    svt.set(4, (void*)&MS4_425d60);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (auto& b : g_buf_425d60) sc.add(b, sizeof b);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00428DA0, (void*)&lab::MockU32<0x00428DA0, uint32_t>::fn);
    cm.mock(0x00425F90, (void*)&lab::MockU32<0x00425F90, uint32_t>::fn);
    cm.mock(0x005AE000, (void*)&MCount_425d60);
    cm.mock(0x004DFA10, (void*)&MAlloc_425d60);
    cm.mock(0x004261F0, (void*)&lab::MockU32<0x004261F0, uint32_t>::fn);
    cm.mock(0x00426300, (void*)&MW_426300_425d60);
    cm.mock(0x004267B0, (void*)&MW_4267B0_425d60);
    cm.mock(0x00426040, (void*)&lab::MockU32<0x00426040, uint32_t>::fn);
    cm.mock(0x004029D0, (void*)&MFree_425d60);
    cm.sites({0x00425D78, 0x00425DA2, 0x00425E29, 0x00425E4C, 0x00425E86, 0x00425E94, 0x00425F03, 0x00425F0F, 0x00425F5F, 0x00425F67, 0x00425F71, 0x00425F7B});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        for (auto& b : g_buf_425d60) lab::fill(c.rng, b, sizeof b);
        sys.fill(c.rng);
        lab::putp(stream, 0, svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00425d60(self, nullptr, stream); });
    }
}
