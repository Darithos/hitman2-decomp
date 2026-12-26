// Differential test: CLevelControl63_HitmanHoldingOperationWeapon (0x00501930, thiscall, no stack argument, plain RET) against the original code. The player object (this+0x293) has a mock
// vtable whose slot 309 is a NAKED pass-through mock (no stack argument; returns 0, the item object, or its entry EAX = its own vtable pointer, which the code then uses as an "object" whose
// vtable is a second mock vtable: the player's mock vtable dword 0 points at it, so a missing preload thunk makes the call land elsewhere and the test fails). The item's slot 177 is a NAKED
// pass-through mock too (returns the info object, or its entry EAX = the item). The name pointer in the info object is null half of the time ("<NONAME>" is then passed). 0x00619070 (__cdecl,
// two arguments, plain RET) is a mock that logs both pointers and returns zero about a third of the time. The full EAX (negated compare result in bits 8..31) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/CLevelControl63_HitmanHoldingOperationWeapon.cpp"

namespace {
uint32_t __cdecl H309(uint32_t eaxIn, void* self, void* item) {
    lab::rec(309, self, eaxIn);
    switch (lab::ret32() % 3u) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)item;
        default: return eaxIn;                                                // a callee that leaves EAX alone: the vtable pointer of the player
    }
}
uint32_t g_item = 0;
__declspec(naked) void M309() {                                               // __thiscall, no stack argument, plain RET
    __asm {
        push g_item
        push ecx
        push eax
        call H309
        add  esp, 12
        ret
    }
}
uint32_t g_info = 0;
uint32_t __cdecl H177(uint32_t eaxIn, void* self, void* info) {
    lab::rec(177, self, eaxIn);
    return (lab::ret32() & 1u) ? (uint32_t)(uintptr_t)info : eaxIn;
}
__declspec(naked) void M177() {                                               // __thiscall, no stack argument, plain RET
    __asm {
        push g_info
        push ecx
        push eax
        call H177
        add  esp, 12
        ret
    }
}
uint32_t __cdecl M9070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? 0u : lab::ret32();
}
} // namespace

LAB_TEST(0x00501930, 64, CLevelControl63_HitmanHoldingOperationWeapon) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00501930;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M9070);
    cm.sites({0x00501961});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtPlayer, vtItem;
    vtPlayer.set(309, (void*)&M309);
    vtPlayer.set(0, (void*)vtItem.slot);                                      // when the player pointer itself comes back as the "item": its vtable is vtItem
    vtItem.set(177, (void*)&M177);
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t player[0x40];
    alignas(16) uint8_t item[0x40];
    alignas(16) uint8_t info[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(player, sizeof player);
    sc.add(item, sizeof item);
    sc.add(info, sizeof info);
    g_item = (uint32_t)(uintptr_t)item;
    g_info = (uint32_t)(uintptr_t)info;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, player, sizeof player);
        lab::fill(c.rng, item, sizeof item);
        lab::fill(c.rng, info, sizeof info);
        lab::putp(self, 0x293, player);
        lab::putp(player, 0, vtPlayer.slot);
        lab::putp(item, 0, vtItem.slot);
        // The item may come back as the vtable pointer of the player (entry EAX of slot 309): the vtable block then acts as the "item", with the item vtable as its dword 0 and a name field.
        lab::putp(info, 4, (c.rng.below(2) == 0) ? nullptr : (void*)(info + 8));
        vtPlayer.slot[1] = (c.rng.below(2) == 0) ? nullptr : (void*)(info + 8);   // the name field when vtPlayer.slot is taken as the info object (item = vtPlayer.slot)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl63_HitmanHoldingOperationWeapon(self, nullptr); });
    }
}
