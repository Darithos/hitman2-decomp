// Differential test: FUN_005b63b0 (0x005B63B0, __thiscall, no stack argument, plain RET) against the original code. Three owned buffers (pointers at +0x4E / +0x5A / +0x66, each with two
// fields before them cleared too) are released through the allocator pointer global 0x006A8C58 (via the .rdata cell 0x006643CC): slot 3 of a mock allocator or, when null, the CRT free
// 0x005A0D12 (cdecl mocks at 0x005B63D1 / 0x005B63FD / 0x005B6429). Then slot 1 of the owner object (this[0x15], argument this[0x11]) and, when this[0x6A] is non-null, the destructor (slot 0,
// argument 1) of the sub-object. The function's EAX is the result of the last of those two virtual calls: both slots are NAKED pass-through mocks that log their entry EAX (the vtable
// pointer) and return it unchanged / with only AL replaced / random, so a missing EAX preload fails. EAX compared in full; the flag byte [8] and all cleared fields compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b63b0.cpp"

namespace {
uint32_t sth_63b0_Res(uint32_t eaxIn) {
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sth_63b0_H1(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(1, self, a); return sth_63b0_Res(eaxIn); }
uint32_t __cdecl sth_63b0_H0(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(0, self, a); return sth_63b0_Res(eaxIn); }
__declspec(naked) void sth_63b0_M1() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sth_63b0_H1
                                               add  esp, 12
                                               ret  4 } }
__declspec(naked) void sth_63b0_M0() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sth_63b0_H0
                                               add  esp, 12
                                               ret  4 } }
uint32_t __cdecl sth_63b0_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B63B0, 172, FUN_005b63b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B63B0;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&sth_63b0_Free);
    cm.sites({0x005B63D1, 0x005B63FD, 0x005B6429});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ownvt, subvt, avt;
    ownvt.set(1, (void*)&sth_63b0_M1);
    subvt.set(0, (void*)&sth_63b0_M0);
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t owner[0x20];
    alignas(16) uint8_t sub[0x20];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t bufs[3][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(sub, sizeof sub);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(owner, 0, ownvt.slot);
        lab::putp(sub, 0, subvt.slot);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t offs[3] = {0x4E, 0x5A, 0x66};
        for (uint32_t k = 0; k < 3; ++k) lab::put32(self, offs[k], c.rng.coin() ? 0u : (uint32_t)(uintptr_t)&bufs[k][0]);
        lab::putp(self, 0x15, owner);
        lab::put32(self, 0x6A, c.rng.coin() ? 0u : (uint32_t)(uintptr_t)sub);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b63b0(self, nullptr); });
    }
}
