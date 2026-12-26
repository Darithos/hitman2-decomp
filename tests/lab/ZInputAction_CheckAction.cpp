// Differential test: ZInputAction_CheckAction (0x0040B8B0, __thiscall, no stack arguments, plain RET, EAX = a bool in AL over whatever upper bits the path holds) against the original code,
// entered through lab::EaxThunk with a random caller EAX (passed as entryEax to ours); the full 32-bit EAX is compared on every path.
// Global g_pSysInterface (0x006A8C64) through the sysif fixture ([sys+0x193A] byte, [[sys+0x98]+0xBAB] byte). Mocked: 0x0040B9F0 (__thiscall, no args, result unused) at 0x0040B921;
// 0x0040B5D0 (__thiscall, no args, RET 0) at the call sites 0x0040B94F / 0x0040B9C3 and the four TAIL JMP sites 0x0040B980 / 0x0040B993 / 0x0040B9A6 / 0x0040B9BA: a naked pass-through mock that
// logs its entry EAX and sometimes returns it unchanged (the callee-EAX rule); and the slot 5 (+0x14) of the object at [this+0x25] (the same kind of pass-through mock, entered with EAX = the vtable pointer).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputAction_CheckAction.cpp"

namespace {
uint32_t __cdecl MT_body(uint32_t slot, uint32_t entryEax, void* self) {
    lab::rec(slot, self, entryEax);
    const uint32_t r = lab::ret32();
    if (slot == 5 && ((r >> 16) & 3) == 0) return 0u;                            // slot 5 returns 0: the `jz` to the tail jump
    switch (r & 3) {
        case 0: return entryEax;                                                // does not write EAX
        case 1: return (entryEax & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);          // AL only
        default: return r;
    }
}
__declspec(naked) void __fastcall MT5D0(void* /*self*/, void* /*edx*/) { __asm { push ecx
                                                                          push eax
                                                                          push 0x0040B5D0
                                                                          call MT_body
                                                                          add  esp, 12
                                                                          ret } }
__declspec(naked) void __fastcall MSlot5(void* /*self*/, void* /*edx*/) { __asm { push ecx
                                                                          push eax
                                                                          push 5
                                                                          call MT_body
                                                                          add  esp, 12
                                                                          ret } }
}

LAB_TEST(0x0040B8B0, 309, ZInputAction_CheckAction) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040B8B0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040B9F0, (void*)&lab::MockU32<0x0040B9F0>::fn);
    cm.mock(0x0040B5D0, (void*)&MT5D0);
    cm.sites({0x0040B921, 0x0040B94F, 0x0040B980, 0x0040B993, 0x0040B9A6, 0x0040B9BA, 0x0040B9C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x10];
    lab::SysIf sys;
    lab::MockVT objVt;
    objVt.set(5, (void*)&MSlot5);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, objVt.slot);
        lab::putp(self, 0x25, obj);
        // gating bytes: mostly the "pass" values so the deeper paths are reached, with every early exit still driven
        sys.blk[0x193A] = c.rng.below(3) == 0 ? (uint8_t)(1 + c.rng.below(255)) : 0;
        sys.engine[0xBAB] = c.rng.below(4) == 0 ? (uint8_t)(1 + c.rng.below(255)) : 0;
        self[0x4D] = c.rng.below(3) == 0 ? (uint8_t)(1 + c.rng.below(255)) : 0;
        self[0x19] = c.rng.below(6) == 0 ? 1 : (uint8_t)(c.rng.u32() & 0xFE);
        self[0x14] = c.rng.below(8) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
        uint8_t b42 = (uint8_t)c.rng.u32();
        if (c.rng.below(5) != 0) b42 &= (uint8_t)~4;
        if (c.rng.below(2)) b42 |= 8;
        self[0x42] = b42;
        static const uint32_t kK[] = {1, 2, 3, 4, 5, 6, 7, 8, 0, 9};
        lab::put32(self, 0x45, c.rng.below(10) == 0 ? c.rng.u32() : kK[c.rng.below(10)]);
        self[0x43] = c.rng.below(5) == 0 ? 0 : (uint8_t)c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZInputAction_CheckAction(self, k); });
    }
}
