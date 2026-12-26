// Differential test: ZBoid_ctor (0x004F5560) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x0047BAD0  __thiscall(this, a1, a2, a3), RET 12     base constructor
//   0x00503C40  __thiscall(this+0x2C9), RET 0            member constructor
//   0x00411740  __stdcall(float bits), RET 4             FLD [esp+4]; FCOS -> ST0. The mock returns a random 80-bit value in ST0 (FLD tbyte) so a reimplementation that
//                                                        rounds through a double before the float store would differ.
// Every mock scribbles over the WHOLE object with random bytes (memset + random dwords), so any store that the original does after a call but mine before it (or the other
// way round) leaves a different value. The mocks' random results (EAX) differ from `this`: the constructor must return this. The SEH frame of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoid_ctor.cpp"

namespace {
constexpr size_t kBlk = 0x300;
uint8_t* g_blk = nullptr;
alignas(16) uint8_t g_st0[16];

void scribbleAll() {
    memset(g_blk, (int)(lab::ret32() & 0xFF), kBlk);
    for (int i = 0; i < 24; ++i) lab::put32(g_blk, (lab::ret32() % (kBlk - 4)), lab::ret32());
}
uint32_t __fastcall M47BAD0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0047BAD0, self, a1, a2, a3);
    scribbleAll();
    return lab::ret32();
}
uint32_t __fastcall M503C40(void* self, void*) {
    lab::rec(0x00503C40, self);
    scribbleAll();
    return lab::ret32();
}
void __cdecl H411740(uint32_t arg) {
    lab::rec(0x00411740, nullptr, arg);
    scribbleAll();
}
__declspec(naked) void M411740() {          // __stdcall, one 4-byte argument; ST0 = scripted 80-bit value
    __asm {
        push dword ptr [esp + 4]
        call H411740
        add  esp, 4
        fld  tbyte ptr g_st0
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F5560, 404, ZBoid_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F5560;
    lab::CallMocks cm;
    cm.mock(0x0047BAD0, (void*)&M47BAD0);
    cm.mock(0x00503C40, (void*)&M503C40);
    cm.mock(0x00411740, (void*)&M411740);
    cm.sites({0x004F5590, 0x004F55A3, 0x004F55D1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[kBlk];
    g_blk = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        // 80-bit value: explicit integer bit set, exponent mostly inside the float range (some overflow / underflow / denormal results)
        uint32_t m0 = c.rng.u32(), m1 = c.rng.u32() | 0x80000000u;
        if (c.rng.below(3) == 0) {          // just above a float rounding tie that a round-to-double would turn into an exact tie: (24 bits)(1)(28 zero bits)(tail 1..0x3FF)
            const uint64_t top24 = (uint64_t)(0x800000u | (c.rng.u32() & 0x7FFFFFu)) & ~(c.rng.below(2) ? 0ull : 1ull);
            const uint64_t m = (top24 << 40) | (1ull << 39) | (uint64_t)(1 + c.rng.below(0x3FF));
            m0 = (uint32_t)m;
            m1 = (uint32_t)(m >> 32);
        }
        uint16_t se = (uint16_t)(((c.rng.u32() & 1) << 15) | (0x3F80 + c.rng.below(0x100)));
        memcpy(g_st0, &m0, 4);
        memcpy(g_st0 + 4, &m1, 4);
        memcpy(g_st0 + 8, &se, 2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZBoid_ctor(self, nullptr, a1, a2, a3); });
    }
}
