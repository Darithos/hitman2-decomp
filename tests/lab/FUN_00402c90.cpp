// Differential test: FUN_00402c90 (0x00402C90, ECX = EXCEPTION_RECORD*, plain RET, no stack arguments) against the original code.
// Every known exception code (including all 11 entries of the jump table 0xC000008C..0xC0000096, the codes one above / below each case and random codes for the default)
// is driven. The IAT slot of USER32!wsprintfA (0x0063B270) is patched with a __cdecl mock for the test and restored; the mock logs the buffer, the format and the
// arguments the format consumes (3 or 4 dwords: the 4th stack dword is only read for the access-violation format) and never writes the buffer (the real API never runs).
// EAX compared in full. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "../../src/engine/FUN_00402c90.cpp"

namespace {
int __cdecl uif2c90_Wsp(uint32_t buf, uint32_t fmt, uint32_t a, uint32_t b) {
    if (fmt == 0x00680A50u) lab::rec(0x0063B270u, nullptr, buf, fmt, a, b);
    else lab::rec(0x0063B270u, nullptr, buf, fmt, a);
    return (int)lab::ret32();
}
struct uif2c90_IatPatch {
    uintptr_t slot; uint32_t old;
    uif2c90_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~uif2c90_IatPatch() { memcpy((void*)slot, &old, 4); }
};
const uint32_t uif2c90_codes[] = {
    0x00000000u, 0x00000080u, 0x000000C0u, 0x00000102u, 0x00000103u, 0x40000005u, 0x80000001u, 0x80000002u, 0x80000003u, 0x80000004u,
    0xC0000005u, 0xC0000006u, 0xC0000008u, 0xC0000017u, 0xC000001Du, 0xC0000025u, 0xC0000026u,
    0xC000008Cu, 0xC000008Du, 0xC000008Eu, 0xC000008Fu, 0xC0000090u, 0xC0000091u, 0xC0000092u, 0xC0000093u, 0xC0000094u, 0xC0000095u, 0xC0000096u,
    0xC00000FDu, 0xC000013Au, 0xC00002B4u, 0xC00002B5u};
} // namespace

LAB_TEST(0x00402C90, 464, FUN_00402c90) {
    typedef uint32_t(__fastcall * Fn)(const void*, uint32_t);
    const Fn original = (Fn)0x00402C90;
    uif2c90_IatPatch patch(0x0063B270, (void*)&uif2c90_Wsp);
    alignas(16) uint8_t rec[0x50];
    lab::Scene sc;
    sc.add(rec, sizeof rec);
    const int n = (int)(sizeof uif2c90_codes / sizeof uif2c90_codes[0]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, rec, sizeof rec);
        uint32_t code;
        const uint32_t k = c.rng.below(8);
        if (k < 5) code = uif2c90_codes[c.rng.below(n)];
        else if (k == 5) code = uif2c90_codes[c.rng.below(n)] + 1u;
        else if (k == 6) code = uif2c90_codes[c.rng.below(n)] - 1u;
        else code = c.rng.u32();
        lab::put32(rec, 0, code);
        if (c.rng.below(2)) lab::put32(rec, 0x14, 0);
        const uint32_t edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(rec, edxv); }, [&] { return h2::impl::FUN_00402c90(rec, nullptr); });
    }
}
