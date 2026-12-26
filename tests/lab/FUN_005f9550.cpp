// Differential test: FUN_005f9550 (0x005F9550) against the original code (__thiscall, no argument, plain RET). this[0] is an object pointer (mock object with a MockVT whose slot 0 takes the one
// stack argument `push 1`, scalar deleting destructor) or null; the delete 0x005F4400 is a mocked __cdecl callee (one argument, the call log shows this[1] as re-read after the virtual call).
// The null path never writes EAX: the original is entered through lab::EaxThunk with a random EAX, the same value is passed as `entryEax`, and all 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f9550.cpp"

namespace {
uint32_t __cdecl MDelete(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
// slot 0 mock that also rewrites this[1] of the owner, so a stale (not re-read) this[1] shows up as a different delete argument
uint8_t* g_owner = nullptr;
uint32_t __fastcall MSlot0(void* self, void*, uint32_t flag) {
    lab::rec(0, self, flag);
    if (g_owner) lab::put32(g_owner, 4, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F9550, 42, FUN_005f9550) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005F9550);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&MSlot0);
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);
    cm.sites({0x005F9563});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_owner = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0, 0); else lab::putp(self, 0, obj);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9550(self, k); });
    }
    g_owner = nullptr;
}
