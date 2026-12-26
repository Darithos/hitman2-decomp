// Differential test: ZOMNILIGHT_vf138 (0x00443790) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) read TWICE by the original; blk+0x18A0 -> X -> (+0x18) Y, a mock
// object with vtable slots 22 and 28 (each 2 stack args: the dword at this->0x8->0x68, and the address of the local frame). Slot 22 writes ALL 0x2C bytes of the frame (scripted) and logs the
// key; half of the time it also re-points the global at a second system block (`sys2` with its own X2 / Y2) and re-points this->0x8 at a second block, so the re-reads in the original (global,
// this->0x8, its +0x68) are checked in position. Slot 28 logs the key and the 11 dwords of the frame BY VALUE (it is a stack buffer): the dword at frame offset 0x18 must hold the argument `a`.
// Slot 28 (RET 8) is a NAKED EAX pass-through that sometimes returns without writing EAX / writes only AL: the original returns the vtable pointer of Y' ([ecx]) then, so the full EAX proves the thunk's
// preload of ECX / EAX. `this` has a mock vtable with slot 139 (no args).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZOMNILIGHT_vf138.cpp"

namespace {
lab::Scene* g_sc = nullptr;
uint8_t* g_sys2 = nullptr;
uint8_t* g_self = nullptr;
uint8_t* g_t2 = nullptr;
uint32_t __fastcall Slot22(void* self, void*, uint32_t key, uint32_t* buf) {
    lab::rec(22, self, key);
    const uint32_t k = lab::ret32();
    for (int i = 0; i < 11; ++i) buf[i] = lab::ret32();
    if (k & 1) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2)));
    if (k & 2) lab::putp(g_self, 0x8, g_t2);
    return lab::ret32();
}
uint32_t __cdecl HV28(void* ecxv, uint32_t eaxIn, uint32_t key, const uint32_t* buf) {
    lab::rec(28, ecxv, key);
    for (int i = 0; i < 11; ++i) lab::g_env.log.push_back(buf[i]);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original's EAX = Y's vtable pointer
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void Slot28() {                                               // __thiscall(ecx, 2 stack args), RET 8: HV28(ecx, eax, key, buf)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HV28
        add  esp, 16
        ret  8
    }
}
}

LAB_TEST(0x00443790, 93, ZOMNILIGHT_vf138) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00443790;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t t1[0x100], t2[0x100];
    alignas(16) uint8_t x1[0x40], x2[0x40], y1[0x40], y2[0x40];
    lab::MockVT selfVt, yVt1, yVt2;
    selfVt.set(139, (void*)&lab::MockU32<139>::fn);
    yVt1.set(22, (void*)&Slot22);
    yVt1.set(28, (void*)&Slot28);
    yVt2.set(22, (void*)&Slot22);
    yVt2.set(28, (void*)&Slot28);
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = sys2.blk;
    g_self = self;
    g_t2 = t2;
    sc.add(self, sizeof self);
    sc.add(t1, sizeof t1);
    sc.add(t2, sizeof t2);
    sc.add(x1, sizeof x1);
    sc.add(x2, sizeof x2);
    sc.add(y1, sizeof y1);
    sc.add(y2, sizeof y2);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t1, sizeof t1);
        lab::fill(c.rng, t2, sizeof t2);
        lab::fill(c.rng, x1, sizeof x1);
        lab::fill(c.rng, x2, sizeof x2);
        lab::fill(c.rng, y1, sizeof y1);
        lab::fill(c.rng, y2, sizeof y2);
        sys.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                       // the mock of the call re-points the global: put it back for every case
        sys2.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 0x8, t1);
        lab::putp(y1, 0, yVt1.slot);
        lab::putp(y2, 0, yVt2.slot);
        lab::putp(x1, 0x18, y1);
        lab::putp(x2, 0x18, y2);
        lab::putp(sys.blk, 0x18A0, x1);
        lab::putp(sys2.blk, 0x18A0, x2);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZOMNILIGHT_vf138(self, nullptr, a); });
    }
    g_sc = nullptr;
}
