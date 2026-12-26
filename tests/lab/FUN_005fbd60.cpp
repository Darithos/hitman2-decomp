// Differential test: FUN_005fbd60 (0x005FBD60) against the original code. this+4 null: only AL is written (`xor al,al`), the caller's EAX comes back in bits 8..31: the original is called
// through lab::EaxThunk with a random entry EAX (also passed as `entryEax`). Otherwise two direct calls are mocked: 0x005FBC40 (__thiscall, no stack argument, ECX = the object; result
// dead) and 0x005FBCD0 (true register convention, ECX = the object re-read from this+4, EDX = 1, plain RET; the mock returns RANDOM full 32-bit values so the `test eax,eax ; setnz al`
// formula (upper bits kept) is checked; the real callee returns 0 or 1). The mock of 0x005FBC40 rewrites this+4 half of the time, so the re-read is checked too.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fbd60.cpp"

namespace {
alignas(16) uint8_t g_objB[0x20];
void* g_self = nullptr;
uint32_t __fastcall M5BC40(void* ecx, void* /*edx*/) {
    lab::rec(0x005FBC40, ecx);
    if (lab::ret32() & 1) lab::putp(g_self, 4, g_objB);          // the original re-reads [this+4] after this call
    return lab::ret32();
}
uint32_t __fastcall M5CD0(void* ecx, uint32_t edx) {
    lab::rec(0x005FBCD0, ecx, edx);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return 1u;
        case 2: return r & 0xFFFFFF00u;                           // non-zero upper bytes, AL = 0 -> setnz gives AL=1 when upper != 0
        default: return r;
    }
}
} // namespace

LAB_TEST(0x005FBD60, 39, FUN_005fbd60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005FBD60);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005FBC40, (void*)&M5BC40);
    cm.mock(0x005FBCD0, (void*)&M5CD0);
    cm.sites({0x005FBD6E, 0x005FBD7B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(g_objB, sizeof g_objB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::putp(self, 4, (i % 4 == 0) ? nullptr : (void*)objA);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fbd60(self, k); });
    }
}
