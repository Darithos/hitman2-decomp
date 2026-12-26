// Differential test: SerialInfo_t_dtor_SerialInfo_t (0x005DE610, __thiscall, no argument, plain RET) against the original code. EAX is only partly written on the early exits (`mov al,[ecx+0x14]`),
// so the original is called through lab::EaxThunk with a random entry EAX (the same value is passed as `entryEax`) and all 32 bits are compared. 0x005F4400 (the free: __cdecl, one stack
// argument, plain RET, ignores ECX) is mocked at its call site by a NAKED pass-through that logs its argument and its ENTRY EAX and returns that EAX unchanged / with AL replaced / random,
// like the real callee that can return without writing EAX: a reimplementation without the preload thunk fails. [this+0x14] is driven to 0 and non-zero, [this+4] to null and non-null.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/SerialInfo_t_dtor_SerialInfo_t.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H5F4400(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x005F4400, nullptr, p, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M5F4400() {              // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H5F4400
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005DE610, 28, SerialInfo_t_dtor_SerialInfo_t) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005DE610);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005DE625});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (i & 7) {
            case 0: self[0x14] = 0; lab::put32(self, 4, 0u); break;           // flag clear, pointer null: no free
            case 1: self[0x14] = 1; break;                                     // flag set: no free
            case 2: self[0x14] = 0x80; break;
            case 3: case 4: case 5: self[0x14] = 0; if (lab::get32(self, 4) == 0) lab::put32(self, 4, 0x1234u); break;   // free path
            default: if (c.rng.below(3) == 0) self[0x14] = 0; break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::SerialInfo_t_dtor_SerialInfo_t(self, k); });
    }
}
