// Differential test: CActionController_Remove (0x00488DE0, __thiscall, one stack argument, RET 4). Global 0x006A8C58 = the handle-manager object g (pointer fixture, mock vtable 0x0063C158-like):
// slot 7 (RET 4) is a NAKED pass-through returning its entry EAX (= the vtable pointer) / 0 / random, so a missing EAX preload shows; slot 41 (RET 4) scribbles the dword before the object; the function
// pointer [g+8] is a NAKED mock entered with EAX = its own address (ECX = the object) that returns its entry EAX or a random value. The range [g+0xC, g+0x10) is placed around the action pointer with
// boundary cases (== lo, == hi, lo > h, above hi) and [g+8] is null sometimes. Direct callees 0x00488590 (find, RET 4: -1 about half of the time) and 0x004884F0 (remove(index), RET 4: called only when find != -1). The action is null or a
// pointer into an arena. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CActionController_Remove.cpp"

namespace {
uint8_t* crm_act = nullptr;
uint32_t __cdecl crm_H7(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(7, self, eaxIn, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((r & 2) ? 0u : lab::ret32());
}
__declspec(naked) void crm_M7() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call crm_H7
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall crm_V41(void* self, void*, uint32_t a) {
    lab::rec(41, self, a);
    const uint32_t r = lab::ret32();
    lab::put32(crm_act, (uint32_t)-4, (r & 1) ? lab::ret32() : 0u);
    return lab::ret32();
}
uint32_t __cdecl crm_HFn(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(0xF0F0F0F0u, (const void*)(uintptr_t)ecx, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void crm_MFn() {
    __asm {
        push eax
        push ecx
        call crm_HFn
        add  esp, 8
        ret
    }
}
uint32_t __fastcall crm_M590(void* self, void*, uint32_t a) {
    lab::rec(0x00488590, self, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0xFFFFFFFFu : lab::ret32() & 0x7FFFFFFFu;
}
} // namespace

LAB_TEST(0x00488DE0, 113, CActionController_Remove) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00488DE0;
    lab::MockVT vtG;
    vtG.set(7, (void*)&crm_M7);
    vtG.set(41, (void*)&crm_V41);
    lab::CallMocks cm;
    cm.mock(0x00488590, (void*)&crm_M590);
    cm.mock(0x004884F0, (void*)&lab::MockU32<0x004884F0, uint32_t>::fn);
    cm.sites({0x00488E3A, 0x00488E47});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t g58[0x40];
    alignas(16) uint8_t arena[0x80];
    crm_act = arena + 0x20;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, arena, sizeof arena);
        if (c.rng.coin()) lab::put32(arena, 0x1C, 0);
        lab::putp(g58, 0, vtG.slot);
        const uint32_t h = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(crm_act));
        lab::put32(g58, 0x8, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)&crm_MFn);
        switch (c.rng.below(5)) {
            case 0: lab::put32(g58, 0xC, h); lab::put32(g58, 0x10, h + 1); break;              // h == lo, h < hi
            case 1: lab::put32(g58, 0xC, h - 4); lab::put32(g58, 0x10, h); break;              // h == hi (excluded)
            case 2: lab::put32(g58, 0xC, h + 1); lab::put32(g58, 0x10, h + 100); break;        // lo > h
            case 3: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h + 100); break;      // inside
            default: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h - 50); break;      // above hi
        }
        const uint32_t action = c.rng.below(6) == 0 ? 0u : h;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, action); }, [&] { return h2::impl::CActionController_Remove(self, nullptr, action); });
    }
}
