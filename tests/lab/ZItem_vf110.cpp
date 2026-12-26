// Differential test: ZItem_vf110 (0x00473580) against the original code. The three direct calls are mocked (0x0043F860 thiscall 1 arg, 0x005C0240 thiscall 2 args,
// 0x005BF900 thiscall no args); the pointer passed to 0x005C0240 is logged relative to this (it must be this+0x60). EAX is compared in full:
//  * 0x005C0240 returns a random full EAX (the value that is in EAX when the original calls 0x005BF900);
//  * 0x005BF900 is a naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), and otherwise a full random
//    EAX. In the partial case the result is only right if the entry EAX was the 0x005C0240 result (the preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
// 0x005C0240 (jmp thunk to 0x005C0460): thiscall (ECX = obj), (pointer into this, 1)
uint32_t __fastcall Thunk5C0240(void* obj, void*, uint8_t* p, uint32_t one) {
    lab::rec(0x005C0240, obj, (uint32_t)(p - g_self), one);
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00473580, 39, ZItem_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00473580;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, void*>::fn);
    cm.mock(0x005C0240, (void*)&Thunk5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00473589, 0x00473596, 0x0047359D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_self = self;
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZItem_vf110(self, nullptr, obj); });
    }
}
