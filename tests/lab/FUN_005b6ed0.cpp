// Differential test: FUN_005b6ed0 (0x005B6ED0, RET 4, ECX not used) against the original code. Callees: 0x005A1A7E (fclose-like, __cdecl, one argument = the first dword of the
// object; mocked at its call site, returns a random full EAX), then the inlined operator_delete: the global pointer 0x006A8C58 (reached through the .rdata cell 0x006643CC) is either an
// allocator object whose vtable slot 3 takes the object pointer (RET 4: mocked in a MockVT), or null, which calls 0x005A0D12 (CRT free, __cdecl, one argument; mocked at its call site).
// EAX = the fclose result, compared in full; the null/non-null allocator is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b6ed0.cpp"

namespace {
void __cdecl MFree(void* p) { lab::rec(0x005A0D12, nullptr, p); }
uint32_t __cdecl MClose(uint32_t f) { lab::rec(0x005A1A7E, nullptr, f); return lab::ret32(); }
} // namespace

LAB_TEST(0x005B6ED0, 59, FUN_005b6ed0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005B6ED0;
    lab::CallMocks cm;
    cm.mock(0x005A1A7E, (void*)&MClose);
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005B6ED9, 0x005B6EFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, void*>::fn);
    alignas(16) uint8_t obj[0x20];
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::FUN_005b6ed0(nullptr, nullptr, obj); });
    }
}
