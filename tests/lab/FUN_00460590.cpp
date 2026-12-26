// Differential test: FUN_00460590 (0x00460590, __thiscall, one stack argument, RET 4, x87) against the original code. Three direct callees, all __thiscall with ECX = the stream argument and no stack
// argument, all mocked:
//  * 0x005C1240 (reads a typed value, result in ST0): a NAKED mock that logs ECX and loads ST0 with a float (FLD m32, incl. NaN / inf / denormal patterns), a double (FLD m64) or a 64-bit integer
//    (FILD m64: needs the full 64-bit mantissa of the x87 register, so a reimplementation that detours through `double` rounds twice and stores a different float).
//  * 0x005C1530 (result in AX): a plain mock returning a random EAX (the original keeps only AX: `mov [esi+0x76],ax`).
//  * 0x005C1430 (result in EAX, written in full): a plain mock returning a random EAX; it is the function's EAX and is stored at this+0x78.
// The post-state (the three stored fields; the 16-bit store must leave +0x78 to the third store), the call log and the full EAX are compared. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00460590.cpp"

namespace {
uint8_t g_kind = 0;
uint32_t g_v[2] = {0, 0};
uint32_t __cdecl H1240(void* self) {
    lab::rec(0x005C1240, self);
    g_kind = (uint8_t)(lab::ret32() % 3);
    g_v[0] = lab::ret32();
    g_v[1] = lab::ret32();
    if (g_kind == 0 && (g_v[1] & 1)) g_v[0] = lab::specialF32(lab::g_env.ret);
    if (g_kind == 1 && (g_v[1] & 1)) { g_v[0] = 0; g_v[1] = 0x7FF00000u | (g_v[1] & 0x000FFFFFu); }       // a double NaN / inf pattern
    if (g_kind == 2 && (g_v[1] & 6)) {
        // an integer just ABOVE a float rounding midpoint whose excess is below half a double ulp: one rounding (extended -> float) rounds UP, two roundings (extended -> double -> float) land
        // exactly on the midpoint and round to even, DOWN. 2^k + 2^(k-24) + low, k in 56..62 (float ulp 2^(k-23), double ulp 2^(k-52)).
        const uint32_t k = 56u + (g_v[0] % 7u);
        const uint64_t low = 1u + (g_v[1] >> 8) % ((1u << (k - 54u)) - 1u);
        uint64_t v = (1ull << k) | (1ull << (k - 24u)) | low;
        if (g_v[0] & 0x100u) v = (uint64_t)(-(int64_t)v);
        g_v[0] = (uint32_t)v;
        g_v[1] = (uint32_t)(v >> 32);
    }
    return 0;
}
__declspec(naked) void M1240() {
    __asm {
        push ecx
        call H1240
        add  esp, 4
        cmp  byte ptr [g_kind], 0
        je   isf32
        cmp  byte ptr [g_kind], 1
        je   isf64
        fild qword ptr [g_v]
        ret
    isf32:
        fld  dword ptr [g_v]
        ret
    isf64:
        fld  qword ptr [g_v]
        ret
    }
}
} // namespace

LAB_TEST(0x00460590, 44, FUN_00460590) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00460590;
    lab::CallMocks cm;
    cm.mock(0x005C1240, (void*)&M1240);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x0046059A, 0x004605A4, 0x004605AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00460590(self, nullptr, stream); });
    }
}
