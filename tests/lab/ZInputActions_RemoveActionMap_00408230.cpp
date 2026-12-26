// Differential test: ZInputActions_RemoveActionMap_00408230 (0x00408230) against the original code. The reference counter [map+0x21] (an odd offset) is driven to 1 (drops to zero: the
// removal path), 0 (wraps to 0xFFFFFFFF), 2 and random values; the map list [this+0x121C] is a mock object whose slot 15 (the real Remove, __thiscall RET 4) is a NAKED EAX pass-through.
// Direct callees mocked at their sites: 0x00409C70 (~ZActionMap, thiscall RET 0, writes EAX on every path: plain mock, at 0x00408248) and 0x004029D0 (operator delete, __cdecl, one
// argument, at 0x0040824E: a NAKED cdecl EAX pass-through that often returns the EAX it was called with, like the real allocator thunk). The original is entered with a chosen EAX
// (lab::EaxThunk): the no-removal path returns it. Full EAX and the counter are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputActions_RemoveActionMap_00408230.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    return Leak(eaxIn);
}
uint32_t __cdecl HDel(uint32_t id, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, (void*)nullptr, a);
    return Leak(eaxIn);
}
__declspec(naked) void M15() {          // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 15
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void MDelete() {      // __cdecl, one stack argument, plain RET
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push 0x004029D0
        call HDel
        add  esp, 12
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00408230, 42, ZInputActions_RemoveActionMap_00408230) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00408230);
    const Fn original = th.as<Fn>();
    lab::MockVT listVt;
    listVt.set(15, (void*)&M15);
    lab::CallMocks cm;
    cm.mock(0x00409C70, (void*)&lab::MockU32<0x00409C70>::fn);
    cm.mock(0x004029D0, (void*)&MDelete);
    cm.sites({0x00408248, 0x0040824E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1240];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t map[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(map, sizeof map);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, map, sizeof map);
        lab::putp(self, 0x121C, list);
        lab::putp(list, 0, listVt.slot);
        static const uint32_t kRef[] = {1u, 1u, 1u, 0u, 2u, 0xFFFFFFFFu, 0x80000000u};
        lab::put32(map, 0x21, c.rng.below(5) == 0 ? c.rng.u32() : kRef[c.rng.below(sizeof kRef / sizeof kRef[0])]);
        uint32_t k = c.rng.u32();
        if (c.rng.below(3) == 0) k &= 0xFFFFFF00u;
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, map); }, [&] { return h2::impl::ZInputActions_RemoveActionMap_00408230(self, k, map); });
    }
}
