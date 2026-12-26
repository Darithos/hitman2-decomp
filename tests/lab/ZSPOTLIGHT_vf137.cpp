// Differential test: ZSPOTLIGHT_vf137 (0x004430D0) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object).
// this: block with a vtable (slot 139 = 0x22C plain mock, slot 131 = 0x20C naked EAX pass-through, RET 4) and this+8 -> X (X+0x68 = value). O's slot 23 (0x5C, RET 8) fills the whole
// 0x40-byte frame with scripted random dwords; O's slot 30 (0x78, RET 8) logs (value, the 16 frame dwords: offset 0x1C must hold the argument). The slot-131 mock sometimes returns
// its entry EAX (= this' vtable pointer) or only AL, so the full EAX proves the preload of ECX/EAX like the original. The slot-23 mock re-wires P+0x18 to O2 on some iterations:
// the second read of the global chain must see the new object.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSPOTLIGHT_vf137.cpp"

namespace {
uint8_t* g_P = nullptr;
uint8_t* g_O2 = nullptr;
bool g_swap = false;

uint32_t __fastcall M23(void* self, void*, uint32_t value, uint32_t frame) {          // __thiscall(value, frame), RET 8
    lab::rec(23, self, value);
    for (int i = 0; i < 16; ++i) reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(frame))[i] = lab::ret32();
    if (g_swap) lab::putp(g_P, 0x18, g_O2);
    return lab::ret32();
}
uint32_t __fastcall M30(void* self, void*, uint32_t value, uint32_t frame) {          // __thiscall(value, frame), RET 8; result ignored by the original
    lab::rec(30, self, value);
    for (int i = 0; i < 16; ++i) lab::g_env.log.push_back(reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(frame))[i]);
    return lab::ret32();
}
uint32_t __cdecl H131(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(131, self, arg);                                                           // EDX is not logged: the original leaves whatever the previous callee left in it
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                           // EAX untouched: the original returns this' vtable pointer
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // only AL written
        default: return lab::ret32();                                                   // full EAX
    }
}
__declspec(naked) void M131() {                                                         // __thiscall(arg), RET 4: H131(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H131
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004430D0, 105, ZSPOTLIGHT_vf137) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                                 // RET 4; EAX = result of this->vf131(1) (or the entry EAX)
    const Fn original = (Fn)0x004430D0;
    lab::MockVT tvt, ovt;
    tvt.set(0x22C / 4, (void*)&lab::MockU32<0x22C / 4>::fn);
    tvt.set(0x20C / 4, (void*)&M131);
    ovt.set(0x5C / 4, (void*)&M23);
    ovt.set(0x78 / 4, (void*)&M30);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];
    alignas(16) uint8_t P[0x40];
    alignas(16) uint8_t O[0x80];
    alignas(16) uint8_t O2[0x80];
    g_P = P;
    g_O2 = O2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sc.add(O2, sizeof O2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, O2, sizeof O2);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(O, 0, ovt.slot);
        lab::putp(O2, 0, ovt.slot);
        g_swap = (i % 4) == 3;
        const uint32_t arg = (i % 5 == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZSPOTLIGHT_vf137(self, nullptr, arg); });
    }
}
