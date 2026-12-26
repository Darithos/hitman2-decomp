// Differential test: ZTimeUpdateList_Remove (0x0041BC00) against the original code. The receiver's own vtable slot 1 (+4) is a NAKED mock (one stack argument, RET 4) that logs ECX, its entry
// EAX (= the vtable pointer) and the argument and returns 0 (not found), a pointer to a mock slot block, or its ENTRY EAX unchanged (like a slot that never writes EAX: the original then clears the
// first dword of the vtable it was handed, so the vtable's first dword is a Scene region). The cleared dword through the returned pointer and the full EAX are compared.
#include "lab.h"
#include "../../src/engine/ZTimeUpdateList_Remove.cpp"

namespace {
uint8_t* g_slotBlk[2] = {nullptr, nullptr};
uint32_t __cdecl H1(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(1, self, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)g_slotBlk[0];
        case 2: return (uint32_t)(uintptr_t)g_slotBlk[1];
        default: return eaxIn;                                                    // returns without writing EAX: the vtable pointer
    }
}
__declspec(naked) void M1() {                    // __thiscall slot 1, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0041BC00, 23, ZTimeUpdateList_Remove) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041BC00;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0x40], s0[0x20], s1[0x20];
    g_slotBlk[0] = s0;
    g_slotBlk[1] = s1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(s0, sizeof s0);
    sc.add(s1, sizeof s1);
    sc.add((void*)vt.slot, 16);                                  // the first dword of the vtable (cleared when the slot returns the vtable pointer)
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, s0, sizeof s0);
        lab::fill(c.rng, s1, sizeof s1);
        lab::putp(self, 0, vt.slot);
        vt.slot[0] = (void*)&lab::TrapSlot;
        const uint32_t entry = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, entry); }, [&] { return h2::impl::ZTimeUpdateList_Remove(self, nullptr, entry); });
    }
    g_slotBlk[0] = g_slotBlk[1] = nullptr;
}
