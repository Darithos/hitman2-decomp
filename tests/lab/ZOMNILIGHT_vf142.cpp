// Differential test: ZOMNILIGHT_vf142 (0x004438B0) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object,
// vtable slot 0x58 = index 22). The callee is a naked mock: it logs (this, value), fills the callee's whole 0x2C-byte frame room with random dwords and returns either a
// random full EAX or the EAX it was entered with. The float result (ST0) and EAX are compared in two passes: the float pass, and a pass that calls both sides as
// uint32_t-returning functions (EAX in full, ST0 popped afterwards).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZOMNILIGHT_vf142.cpp"

namespace {
uint32_t VtOmni58(void* self, uint32_t eaxIn, uint32_t value, uint8_t* frame) {
    lab::rec(0x58, self, value);                                       // the frame pointer is not logged: it is a stack address
    for (int i = 0; i < 11; ++i) reinterpret_cast<uint32_t*>(frame)[i] = lab::ret32();     // all 0x2C bytes of the callee's frame room
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                           // EAX untouched by the callee
    return lab::ret32();
}
uint32_t __cdecl H58(void* self, uint32_t eaxIn, uint32_t value, uint32_t frame) { return VtOmni58(self, eaxIn, value, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(frame))); }
__declspec(naked) void M58() {                                         // __thiscall, two stack arguments (value, frame), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H58
        add  esp, 16
        ret  8
    }
}
__declspec(noinline) void x87Pop() { __asm { fstp st(0) } }        // discard the ST0 a float-returning call leaves when the caller reads EAX
} // namespace

LAB_TEST(0x004438B0, 46, ZOMNILIGHT_vf142) {
    typedef float(__thiscall * Fn)(void*);
    typedef uint32_t(__thiscall * FnE)(void*);
    const Fn original = (Fn)0x004438B0;
    const FnE originalE = (FnE)0x004438B0;
    lab::MockVT ovt;
    ovt.set(0x58 / 4, (void*)&M58);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];                   // this->+8
    alignas(16) uint8_t P[0x40];                   // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                   // P->+0x18: the object of the virtual call
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        sys.fill(c.rng);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(O, 0, ovt.slot);
        // pass 1: the float result (ST0)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZOMNILIGHT_vf142(self, nullptr); });
        // pass 2: EAX in full, as a uint32_t-returning call of both sides (the ST0 they leave is popped)
        lab::Both(c, sc, c.rng.u32(), [&] { const uint32_t r = originalE(self); x87Pop(); return r; },
                  [&] { const uint32_t r = reinterpret_cast<uint32_t(__fastcall *)(void*, void*)>(&h2::impl::ZOMNILIGHT_vf142)(self, nullptr); x87Pop(); return r; });
    }
}
