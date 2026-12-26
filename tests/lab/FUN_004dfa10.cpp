// Differential test: FUN_004dfa10 (0x004DFA10, __cdecl(size), plain RET) against the original code. Global g_pAllocator (0x006A8C58, a POINTER, declared with globalPtr) is driven both ways:
//  * non-null: `mov eax,[ecx] ; push size ; call [eax+4]` -> a NAKED pass-through mock in slot 1 of the allocator's mock vtable (thiscall, one stack argument, RET 4) that logs ECX, its entry EAX
//    (must be the vtable pointer) and the size, and returns the entry EAX unchanged / with only AL replaced / random. EAX comes back from the call unchanged.
//  * null: `size & 0x1FFFFFFF` is stored back and the original JMPS (site 0x004DFA32) to 0x005A0D7B, mocked by a NAKED cdecl pass-through that logs the masked argument and its entry EAX
//    (must be the masked size) and likewise returns a mixture. The mock returns to the caller of 0x004DFA10.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004dfa10.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(1u, ecxv, eaxIn, arg);
    return Leak(eaxIn);
}
__declspec(naked) void MV() {                    // thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HV
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HM(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x005A0D7Bu, nullptr, arg, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void MM() {                    // cdecl, one stack argument, plain RET
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HM
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004DFA10, 39, FUN_004dfa10) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x004DFA10;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MM);
    cm.sites({0x004DFA32});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&MV);
    alignas(16) uint8_t alloc[0x20];
    lab::Scene sc;
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        uint32_t size = c.rng.u32();
        switch (c.rng.below(5)) { case 0: size &= 0x1FFFFFFFu; break; case 1: size |= 0xE0000000u; break; case 2: size = 0; break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size); }, [&] { return h2::impl::FUN_004dfa10(size); });
    }
}
