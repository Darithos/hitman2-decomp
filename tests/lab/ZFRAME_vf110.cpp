// Differential test: ZFRAME_vf110 (0x004C0E90) against the original code. All 11 direct call sites are mocked. The function has an MSVC frame (SEH record, `sub esp,0xB8`) with two
// locals handed to the callees by address: A (list object, 0xAC bytes of room) and B (12-byte iterator, directly below A). The stack addresses differ between the original and ours,
// so the mocks never log them: the A constructor mock remembers its ECX (= &A) and every later mock logs (pointer - &A), which also proves that B really sits 0xC below A.
// The mocks write the WHOLE room of the frame (R2: A ctor mock fills B and A, the reader mock fills A). The iterator is scripted: the 0x5AE2D0 mock leaves B[0] != 0 (patterns whose
// low byte / low word are zero too: the original compares a DWORD) for the first N calls and 0 afterwards, N = 0..13 (n >= 9 writes beyond the 9 slots, n < 9 drives the overlapping
// `rep movsd` for every count 1..9; self+0x94 is random so the replicated dword is visible). The stream-kind mock returns AL = 3 half of the time (else another AL) with random upper bits.
// The destructor mock returns a random full EAX: it is the function's return value (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf110.cpp"

namespace {
uint8_t* g_A = nullptr;
uint32_t g_N = 0, g_m = 0;
inline uint32_t rel(const void* p) { return (uint32_t)((const uint8_t*)p - g_A); }
inline uint32_t relU(uint32_t p) { return p - (uint32_t)(uintptr_t)g_A; }

uint32_t __fastcall M_Base(void* self, void*, uint32_t in) {                // 0x004B9410
    lab::rec(0x004B9410u, self, in);
    for (int i = 0; i < 0x98; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M_ACtor(void* self, void*) {                            // 0x005AE590
    g_A = (uint8_t*)self;
    lab::rec(0x005AE590u, nullptr);
    for (int i = -0xC; i < 0xAC; i += 4) lab::put32((uint8_t*)self + i, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M_Read(void* self, void*, uint32_t p) {                 // 0x005C08F0
    lab::rec(0x005C08F0u, self, relU(p));
    for (int i = 0; i < 0xAC; i += 4) lab::put32(g_A + i, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M_Begin(void* self, void*, uint32_t p) {                // 0x005AE270
    lab::rec(0x005AE270u, nullptr, rel(self), relU(p));
    g_m = 0;
    uint8_t* B = (uint8_t*)(uintptr_t)p;
    lab::put32(B, 0, lab::ret32()); lab::put32(B, 4, 0); lab::put32(B, 8, 1);
    return lab::ret32();
}
uint32_t __fastcall M_Next(void* self, void*, uint32_t p) {                 // 0x005AE2D0
    lab::rec(0x005AE2D0u, nullptr, rel(self), relU(p));
    const uint32_t r = lab::ret32();
    uint8_t* B = (uint8_t*)(uintptr_t)p;
    static const uint32_t pat[] = {1u, 0x100u, 0x10000u, 0x01000000u, 0x80000000u, 0xFFFFFFFFu};
    const uint32_t x = lab::ret32();
    lab::put32(B, 0, g_m < g_N ? ((x & 1) ? pat[(x >> 4) % 6] : ((x >> 8) | 1u)) : 0u);
    lab::put32(B, 4, lab::ret32()); lab::put32(B, 8, lab::ret32());
    ++g_m;
    return r;
}
uint32_t __fastcall M_Kind(void* self, void*) {                             // 0x005BF8E0
    lab::rec(0x005BF8E0u, self);
    const uint32_t r = lab::ret32();
    uint32_t al = (r & 1) ? 3u : (uint32_t)((r >> 8) & 0xFF);
    if (!(r & 1) && al == 3) al = 4;
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M_Int(void* self, void*, uint32_t p, uint32_t k) {      // 0x005C0460
    lab::rec(0x005C0460u, self, p, k);
    lab::put32((void*)(uintptr_t)p, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M_Skip(void* self, void*) { lab::rec(0x005BF900u, self); return lab::ret32(); }
uint32_t __fastcall M_Dtor(void* self, void*) { lab::rec(0x005AE5C0u, nullptr, rel(self)); return lab::ret32(); }
}

LAB_TEST(0x004C0E90, 295, ZFRAME_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C0E90;
    lab::CallMocks cm;
    cm.mock(0x004B9410, (void*)&M_Base);
    cm.mock(0x005AE590, (void*)&M_ACtor);
    cm.mock(0x005C08F0, (void*)&M_Read);
    cm.mock(0x005AE270, (void*)&M_Begin);
    cm.mock(0x005AE2D0, (void*)&M_Next);
    cm.mock(0x005BF8E0, (void*)&M_Kind);
    cm.mock(0x005C0460, (void*)&M_Int);
    cm.mock(0x005BF900, (void*)&M_Skip);
    cm.mock(0x005AE5C0, (void*)&M_Dtor);
    cm.sites({0x004C0EB9, 0x004C0EC2, 0x004C0ED7, 0x004C0EE5, 0x004C0EF3, 0x004C0F13, 0x004C0F45, 0x004C0F59, 0x004C0F69, 0x004C0F83, 0x004C0F97});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t in[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(in, sizeof in);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, in, sizeof in);
        g_N = (uint32_t)(i % 14);                                       // 0..13, every count many times
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, in); }, [&] { return h2::impl::ZFRAME_vf110(self, nullptr, in); });
    }
}
