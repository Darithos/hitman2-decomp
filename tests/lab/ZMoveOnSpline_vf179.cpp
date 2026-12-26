// Differential test: ZMoveOnSpline_vf179 (0x00592BB0) against the original code, with a mock vtable on the object at this->0x5C.
// EAX is compared in full. The original calls vf0 with EAX = the object's vtable pointer (`mov eax,[ecx]` right before `call [eax]`) and a real slot-0 method can return without
// writing EAX (0x00403FE0), then `xor al,al` leaves (vtable pointer & 0xFFFFFF00). The slot-0 mock is a naked pass-through that sees the entry EAX and, per call, either returns it
// unchanged (no write), writes only AL, or writes a full scripted EAX; so the compare also checks that the reimplementation enters vf0 with EAX = the vtable pointer (preload thunk).
#include "lab.h"
#include "../../src/player/ZMoveOnSpline_vf179.cpp"

namespace {
uint32_t __cdecl H0(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0, self, a[0], a[1]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);     // writes AL only
    return lab::ret32();                                                     // full write
}
__declspec(naked) void M0() {                // __thiscall, two stack arguments (RET 8): calls H0(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H0
        add  esp, 12
        ret  8
    }
}
} // namespace

LAB_TEST(0x00592BB0, 38, ZMoveOnSpline_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = (EAX after the vf0 call) & 0xFFFFFF00
    const Fn original = (Fn)0x00592BB0;
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x100], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x5C, obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZMoveOnSpline_vf179(self, nullptr, a, b); });
    }
}
