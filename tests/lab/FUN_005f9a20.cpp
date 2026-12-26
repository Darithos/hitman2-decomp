// Differential test: FUN_005f9a20 (0x005F9A20) against the original code (__thiscall, two stack arguments (the first is never read), RET 8): copies a C string into a block returned by 0x005D4FD0
// (__cdecl, one stack argument = strlen+1; mocked at its site 0x005F9A39), stores the block at this+0x802D and calls [this+0x8061]->vf4(str). EAX: the str == 0 path returns the CALLER's EAX (the original
// is called through lab::EaxThunk, entryEax is passed to the reimplementation); the no-object path returns (block & 0xFFFFFF00); otherwise the vf4 result in full (slot 4 is a NAKED pass-through mock:
// logs ECX, EAX and the argument, returns the entry EAX = the vtable pointer / AL-patched / random). The destination block is compared with the scene, so the whole copy (including the NUL) is checked.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f9a20.cpp"

namespace {
alignas(16) uint8_t g_s9a20_dst[0x100];

uint32_t __cdecl S9A20_Alloc(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return (uint32_t)(uintptr_t)(g_s9a20_dst + 1 + (lab::ret32() % 15));
}
uint32_t __cdecl S9A20_H4(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(4, ecxv, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void S9A20_M4() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call S9A20_H4
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F9A20, 79, FUN_005f9a20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*);
    lab::EaxThunk th(0x005F9A20);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&S9A20_Alloc);
    cm.sites({0x005F9A39});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&S9A20_M4);
    alignas(16) uint8_t self[0x8100];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t strb[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(strb, sizeof strb);
    sc.add(g_s9a20_dst, sizeof g_s9a20_dst);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, strb, sizeof strb);
        lab::fill(c.rng, g_s9a20_dst, sizeof g_s9a20_dst);
        for (int j = 0; j < 0x60; ++j) if (strb[j] == 0) strb[j] = 1;
        const uint32_t off = c.rng.below(8);
        const uint32_t len = c.rng.below(5) == 0 ? 0u : c.rng.below(0x40);
        strb[off + len] = 0;
        const char* str = c.rng.below(8) == 0 ? nullptr : (const char*)(strb + off);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x8061, c.rng.below(5) == 0 ? nullptr : obj);
        const uint32_t k = c.rng.u32(), a1 = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, str); }, [&] { return h2::impl::FUN_005f9a20(self, k, a1, str); });
    }
}
