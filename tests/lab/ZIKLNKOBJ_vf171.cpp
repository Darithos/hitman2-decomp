// Differential test: ZIKLNKOBJ_vf171 (0x00471800) against the original code. Lab v2: the direct call 0x0047E9C0 is mocked (tests/lab/callmock.h).
//   0x0047E9C0  __thiscall(this, a1), RET 4: random full EAX (that value is the EAX the original enters the slot-193 call with)
//   slot 193    naked pass-through mock of the real method (0x0047E340, a bare `ret 4`): sometimes returns WITHOUT writing EAX (entry EAX unchanged), sometimes writes only AL, sometimes
//               a full random EAX. The full EAX is compared, so the reimplementation fails if it does not preload EAX with the 0x0047E9C0 result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf171.cpp"

namespace {
// slot 193: args = {1}
uint32_t __cdecl H193(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(193, self, a[0]);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M193() {             // __thiscall with 1 stack argument (RET 4): calls H193(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H193
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00471800, 29, ZIKLNKOBJ_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00471800;
    lab::CallMocks cm;
    cm.mock(0x0047E9C0, (void*)&lab::MockU32<0x0047E9C0, void*>::fn);
    cm.sites({0x00471808});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(193, (void*)&M193);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 0, vt.slot);
        void* const a1 = (c.rng.below(4) == 0) ? reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32())) : static_cast<void*>(arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZIKLNKOBJ_vf171(self, nullptr, a1); });
    }
}
