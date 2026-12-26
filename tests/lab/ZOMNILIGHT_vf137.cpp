// Differential test: ZOMNILIGHT_vf137 (0x00443720) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) read TWICE by the original; blk+0x18A0 -> X -> (+0x18) Y, a mock
// object with vtable slots 22 and 28 (each 2 stack args: the dword at this->0x8->0x68, and the address of the local frame). Slot 22 writes ALL 0x2C bytes of the frame (scripted) and logs the
// key; half of the time it also re-points the global at a second system block (`sys2` with its own X2 / Y2) and re-points this->0x8 at a second block, so the re-reads in the original (global,
// this->0x8, its +0x68) are checked in position. Slot 28 logs the key and the 11 dwords of the frame BY VALUE (it is a stack buffer): the dword at frame offset 0x1C must hold the argument `a`.
// `this` has a mock vtable with slot 139 (no args) and slot 131 (1 stack arg, must be 1; full random EAX = the original's EAX).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZOMNILIGHT_vf137.cpp"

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
uint32_t __fastcall Slot28(void* self, void*, uint32_t key, const uint32_t* buf) {
    lab::rec(28, self, key);
    for (int i = 0; i < 11; ++i) lab::g_env.log.push_back(buf[i]);
    return lab::ret32();
}
}

LAB_TEST(0x00443720, 105, ZOMNILIGHT_vf137) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00443720;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t t1[0x100], t2[0x100];
    alignas(16) uint8_t x1[0x40], x2[0x40], y1[0x40], y2[0x40];
    lab::MockVT selfVt, yVt1, yVt2;
    selfVt.set(139, (void*)&lab::MockU32<139>::fn);
    selfVt.set(131, (void*)&lab::MockU32<131, uint32_t>::fn);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZOMNILIGHT_vf137(self, nullptr, a); });
    }
    g_sc = nullptr;
}
