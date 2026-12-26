// Differential test: FUN_005561b0 (0x005561B0, __thiscall, RET 8) against the original code. 0x0054BD70 (__thiscall, RET 8, two arguments) and 0x005C1430 (__thiscall on ECX = the cursor
// pointer a2, no stack argument, plain RET) are mocked and log their arguments/ECX; the result of 0x005C1430 is random and is stored at this+0x9C (post-state) and is the EAX the
// virtual call is entered with. Slot 48 (byte offset 0xC0, RET 4, one argument = 1) of the child object at this+0x6E (unaligned dword) is a NAKED EAX pass-through mock: it logs the
// receiver, its argument and whether its entry EAX equals the stored value, and returns the entry EAX unchanged / only AL replaced / a random EAX. Full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005561b0.cpp"

namespace {
uint32_t __cdecl V48_H(uint32_t eaxIn, void* obj, uint32_t arg) {
    lab::rec(48, obj, arg);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void V48() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm call V48_H __asm add esp, 12 __asm ret 4 }
} // namespace

LAB_TEST(0x005561B0, 50, FUN_005561b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005561B0;
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);   // __thiscall, RET 8
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);                       // __thiscall, plain RET; its result is stored and reaches the virtual call's EAX
    cm.sites({0x005561BE, 0x005561C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(48, (void*)&V48);
    alignas(16) uint8_t self[0xB0], child[0x20], cursor[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    sc.add(cursor, sizeof cursor);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, cursor, sizeof cursor);
        lab::putp(child, 0, vt.slot);
        lab::putp(self, 0x6E, child);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, cursor); }, [&] { return h2::impl::FUN_005561b0(self, nullptr, a1, cursor); });
    }
}
