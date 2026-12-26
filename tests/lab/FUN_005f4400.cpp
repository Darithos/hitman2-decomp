// Differential test: FUN_005f4400 (0x005F4400, operator_delete, __cdecl, one argument) against the original code. The allocator global 0x006A8C58 (reached through the .rdata cell 0x006643CC) is
// either an object whose vtable slot 3 takes `p` (RET 4: a NAKED EAX pass-through mock that logs ECX, its entry EAX and the argument and sometimes returns without writing EAX) or null, in which
// case the original tail-jumps to the CRT free 0x005A0D12 (__cdecl, mocked at the jmp site by a naked pass-through logging ECX, entry EAX and the argument). The result is the callee's EAX
// (compared in full): a reimplementation that did not preload EAX/ECX like the original shows up in the call log and in the return value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f4400.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t id, uint32_t eaxIn, void* ecx, uint32_t a) {
    lab::rec(id, ecx, a);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M3() {                    // slot 3: __thiscall, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 3
        call H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void MFree() {                 // CRT free: __cdecl, one argument, plain RET (ECX logged: the original enters with ECX = 0)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0x005A0D12
        call H
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x005F4400, 27, FUN_005f4400) {
    typedef uint32_t(__cdecl * Fn)(void*);
    const Fn original = (Fn)0x005F4400;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005F4416});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, blk, sizeof blk);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(2) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        void* p = (c.rng.below(5) == 0) ? nullptr : (void*)(blk + c.rng.below(0x30));
        if (c.rng.below(6) == 0) p = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_005f4400(p); });
    }
}
