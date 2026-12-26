// Differential test: FUN_005addb0 (0x005ADDB0, thiscall, RET 8, `repne scasb` + byte copy loop, global) against the original code. Global fixture: 0x006643CC holds a pointer V to a one-dword
// variable whose content is the ZSysMem object (or 0: the cdecl fallbacks 0x005A0D12 free / 0x005A0D7B malloc are then called; both mocked at their call sites 0x005ADDCE / 0x005ADE05, 1 argument
// each, plain RET: read from their asm). The object's vtable (MockVT) has slot 3 (free, 1 stack argument, MockU32) and slot 1 (alloc, 1 argument; a custom mock that returns the address of the
// test's destination block: a pointer the original dereferences at once, so the "entry EAX" pass-through is not usable here). The old string pointer at this+4 is 0 / non-zero; the source string has
// a random length 0..40 (terminator forced), the destination block is compared byte for byte; EAX = a0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005addb0.cpp"

namespace {
alignas(16) uint8_t g_dst_5addb0[96];
uint32_t __fastcall M_alloc_5addb0(void* self, void*, uint32_t n) {
    lab::rec(1, self, n);
    return (uint32_t)(uintptr_t)g_dst_5addb0;
}
uint32_t __cdecl M_free_5addb0(void* p) { lab::rec(0x005A0D12, nullptr, p); return lab::ret32(); }
uint32_t __cdecl M_malloc_5addb0(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return (uint32_t)(uintptr_t)g_dst_5addb0; }
} // namespace

LAB_TEST(0x005ADDB0, 125, FUN_005addb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*);
    const Fn original = (Fn)0x005ADDB0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&M_free_5addb0);
    cm.mock(0x005A0D7B, (void*)&M_malloc_5addb0);
    cm.sites({0x005ADDCE, 0x005ADE05});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, void*>::fn);
    vt.set(1, (void*)&M_alloc_5addb0);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t slotv[8];
    alignas(16) uint8_t sysmem[0x20];
    alignas(16) uint8_t str[64];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sysmem, sizeof sysmem);
    sc.add(str, sizeof str);
    sc.add(g_dst_5addb0, sizeof g_dst_5addb0);
    sc.globalPtr(0x006643CC, slotv, sizeof slotv);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysmem, sizeof sysmem);
        lab::fill(c.rng, slotv, sizeof slotv);
        lab::fill(c.rng, str, sizeof str);
        lab::fill(c.rng, g_dst_5addb0, sizeof g_dst_5addb0);
        lab::putp(sysmem, 0, vt.slot);
        lab::putp(slotv, 0, c.rng.below(4) == 0 ? nullptr : (void*)sysmem);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);
        str[c.rng.below(41)] = 0;
        const uint32_t a0 = c.rng.u32();
        const char* s = (const char*)str;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, s); }, [&] { return h2::impl::FUN_005addb0(self, nullptr, a0, s); });
    }
}
