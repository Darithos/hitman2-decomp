// Differential test: FUN_0041a8c0 (0x0041A8C0) against the original code. this+4 holds a sub-object; this+0x28 a buffer pointer.
//   - sub-object vtable slot 3 (call [vt+0xC], no stack args): a mock that sometimes CLEARS this+4 (the original re-reads it and skips the slot-0 call);
//   - sub-object vtable slot 0 (call [vt], one stack arg = 1): a mock;
//   - 0x004029D0 (__cdecl, one argument) at the call site 0x0041A8E0: NAKED pass-through returning its entry EAX half of the time. The original enters it with EAX = this[0x28],
//     so only a reimplementation that preloads EAX matches;
//   - this+4 == 0: the original never writes EAX: entry EAX through lab::EaxThunk, compared in full.
// Post-state: this+4 / +0x24 / +0x28 zeroed (all blocks compared).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041a8c0.cpp"

namespace {
uint8_t* g_self = nullptr;                         // the object under test (the slot-3 mock may clear its +4 field)
uint32_t g_clear = 0;                              // 1 -> the slot-3 mock clears this+4

void __fastcall MSlot3(void* self, void*) {
    lab::rec(3, self);
    if (g_clear && (lab::ret32() & 1)) lab::put32(g_self, 4, 0u);
}
void __fastcall MSlot0(void* self, void*, uint32_t a) { lab::rec(0, self, a); }

uint32_t __cdecl HFree(uint32_t p, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, p);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MFree() {                   // __cdecl, one stack argument; returns its entry EAX or a random value
    __asm {
        push eax
        push dword ptr [esp + 8]
        call HFree
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0041A8C0, 63, FUN_0041a8c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041A8C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x0041A8E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(3, (void*)&MSlot3);
    vt.set(0, (void*)&MSlot0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_self = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, (i % 5 == 0) ? nullptr : (void*)obj);
        g_clear = (uint32_t)(i & 1);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041a8c0(self, k); });
    }
}
