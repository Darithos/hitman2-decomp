// Differential test: ZOMNILIGHT_vf141 (0x00443850) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object, vtable slots
// 0x58 and 0x70 = indices 22 and 28, both RET 8). The mock of slot 0x58 fills the callee's whole 0x2C-byte frame with random dwords and, depending on a random draw, REWRITES the
// pointers the function reads again afterwards (this+8, g_pSysInterface+0x18A0, P+0x18, O's vtable pointer): an implementation that reads one of them only once logs a different
// receiver / value / vtable. The mock of slot 0x70 logs the frame contents (proves frame+0x24 = the argument) and either returns its entry EAX unchanged, writes only AL, or a full
// random EAX: the full-EAX compare proves the naked thunk preloads EAX (= the vtable pointer) like the original. Slot 0x22C of `this` is a plain mock (result ignored).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZOMNILIGHT_vf141.cpp"

namespace {
struct Rewire {
    uint8_t* self = nullptr;
    uint8_t* X2 = nullptr;
    uint8_t* sys = nullptr;
    uint8_t* P = nullptr;
    uint8_t* P2 = nullptr;
    uint8_t* O = nullptr;
    uint8_t* O2 = nullptr;
    lab::MockVT* vtB = nullptr;
} g_rw;

uint32_t Result(uint32_t eaxIn, uint32_t r) {
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
uint32_t __cdecl H58(void* self, uint32_t eaxIn, uint32_t value, uint32_t frame) {
    lab::rec(0x58, self, value, eaxIn);                                        // the frame pointer is a stack address: not logged
    uint32_t* f = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(frame));
    for (int i = 0; i < 11; ++i) f[i] = lab::ret32();                          // all 0x2C bytes of the callee's frame room
    const uint32_t r = lab::ret32();
    if (r & 4) lab::putp(g_rw.self, 8, g_rw.X2);
    if (r & 8) lab::putp(g_rw.sys, 0x18A0, g_rw.P2);
    if (r & 16) lab::putp(g_rw.O, 0, g_rw.vtB->slot);
    if (r & 32) lab::putp(g_rw.P, 0x18, g_rw.O2);
    return Result(eaxIn, r >> 8);
}
uint32_t __cdecl H70(void* self, uint32_t eaxIn, uint32_t value, uint32_t frame) {
    lab::rec(0x70, self, value, eaxIn);
    uint32_t* f = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(frame));
    for (int i = 0; i < 11; ++i) lab::rec(0xF0 + i, nullptr, f[i]);            // the frame contents the function handed over (frame+0x24 = the argument)
    for (int i = 0; i < 11; ++i) f[i] = lab::ret32();
    return Result(eaxIn, lab::ret32());
}
__declspec(naked) void M58() {                                                 // __thiscall(ecx), 2 stack args (value, frame), RET 8: H58(ecx, eax, value, frame)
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
__declspec(naked) void M70() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H70
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00443850, 93, ZOMNILIGHT_vf141) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                        // EAX = the slot-0x70 result (or the vtable pointer when it writes nothing); RET 4
    const Fn original = (Fn)0x00443850;
    lab::MockVT svt, ovtA, ovtB;
    svt.set(0x22C / 4, (void*)&lab::MockU32<0x22C / 4>::fn);
    ovtA.set(0x58 / 4, (void*)&M58);
    ovtA.set(0x70 / 4, (void*)&M70);
    ovtB.set(0x58 / 4, (void*)&M58);
    ovtB.set(0x70 / 4, (void*)&M70);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];                   // this->+8
    alignas(16) uint8_t X2[0x80];                  // the alternative this->+8
    alignas(16) uint8_t P[0x40];                   // g_pSysInterface->+0x18A0
    alignas(16) uint8_t P2[0x40];                  // the alternative
    alignas(16) uint8_t O[0x80];                   // P->+0x18: the object of the virtual calls
    alignas(16) uint8_t O2[0x80];                  // the alternative object
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(X2, sizeof X2);
    sc.add(P, sizeof P);
    sc.add(P2, sizeof P2);
    sc.add(O, sizeof O);
    sc.add(O2, sizeof O2);
    sys.declare(sc);
    g_rw.self = self; g_rw.X2 = X2; g_rw.sys = sys.blk; g_rw.P = P; g_rw.P2 = P2; g_rw.O = O; g_rw.O2 = O2; g_rw.vtB = &ovtB;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, X2, sizeof X2);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, P2, sizeof P2);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, O2, sizeof O2);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(P2, 0x18, O2);
        lab::putp(O, 0, ovtA.slot);
        lab::putp(O2, 0, ovtB.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZOMNILIGHT_vf141(self, nullptr, arg); });
    }
}
