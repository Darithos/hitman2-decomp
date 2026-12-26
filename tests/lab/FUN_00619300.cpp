// Differential test: FUN_00619300 (0x00619300), __thiscall, one stack argument (RET 4), EAX = this.
//  * RegCloseKey: the IAT dword 0x0063B004 is patched with a __stdcall logging mock (the real API never runs, no registry key is ever closed); restored by the destructor;
//  * 0x005A0D12 (free, __cdecl, site 0x00619335) mocked with a __cdecl logging mock; ECX is not read by the real callee (its `push ecx` only reserves a slot);
//  * the allocator object: global 0x006A8C58 (the pointer held in the .rdata cell 0x006643CC) is a declared pointer global, null in a third of the cases; its vtable slot 3 is a mock popping 4.
//   LIMIT: the receiver class of slot 3 is unknown (the mock pops 4: the original balances only then); the real free / RegCloseKey are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00619300.cpp"

namespace {
uint32_t __stdcall MRegClose(uint32_t k) { lab::rec(0x0063B004u, nullptr, k); return lab::ret32(); }
void __cdecl MFree(uint32_t p) { lab::rec(0x005A0D12u, nullptr, p); }
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00619300, 67, FUN_00619300) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00619300;
    DwordPatch p0(0x0063B004, (void*)&MRegClose);
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.site(0x00619335);
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 5, 0);
        const uint32_t flags = c.rng.below(3) == 0 ? (c.rng.u32() & ~1u) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00619300(self, nullptr, flags); });
    }
}
