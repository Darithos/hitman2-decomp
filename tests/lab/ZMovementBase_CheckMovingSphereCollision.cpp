// Differential test: ZMovementBase_CheckMovingSphereCollision (0x00458180, __thiscall, 4 stack arguments, RET 0x10) against the original code. The original is entered through lab::EaxThunk with a
// random EAX (the early exit `xor al,al ; ret 0x10` returns entryEax & 0xFFFFFF00). The callee 0x00611600 (__thiscall on the box, FIVE stack arguments, RET 0x14: read at 0x00611A1B; it ends
// in `mov al,[esp+0x74]`, i.e. it writes only AL) is mocked by a NAKED pass-through that logs ECX, the entry EAX (= a1) and the five arguments and returns the entry EAX or a random value
// (so the test fails when the preload thunk is missing or the arguments are split wrongly). this+4 (actor, byte flag at +0xB0F zero a third of the time) and this+8 (box) point at separate blocks.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZMovementBase_CheckMovingSphereCollision.cpp"

namespace {
uint32_t __cdecl H611600(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(0x00611600u, ecxv, eaxIn, a1, a2, a3, a4, a5);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M611600() {        // __thiscall, five stack arguments, RET 0x14
    __asm {
        push dword ptr [esp + 0x14]
        push dword ptr [esp + 0x14]
        push dword ptr [esp + 0x14]
        push dword ptr [esp + 0x14]
        push dword ptr [esp + 0x14]
        push eax
        push ecx
        call H611600
        add  esp, 28
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x00458180, 93, ZMovementBase_CheckMovingSphereCollision) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00458180);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00611600, (void*)&M611600);
    cm.sites({0x004581D4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], actor[0xC00], box[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(actor, sizeof actor);
    sc.add(box, sizeof box);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, actor, sizeof actor);
        lab::fill(c.rng, box, sizeof box);
        lab::putp(self, 4, actor);
        lab::putp(self, 8, box);
        if (c.rng.below(3) == 0) actor[0xB0F] = 0;
        else if (actor[0xB0F] == 0) actor[0xB0F] = 1;
        const uint32_t k = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZMovementBase_CheckMovingSphereCollision(self, k, a1, a2, a3, a4); });
    }
}
