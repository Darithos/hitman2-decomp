// Differential test: ZLIGHT_vf010 (0x00442A40), RET 4, two paths ending in a (tail) call of slot 5 of the engine's light manager.
//   * g_pSysInterface (0x006A8C64) = a hand-made pair of blocks: the system interface (dword at +0x98 = the engine block) and a 0x6100-byte engine block whose UNALIGNED dword at +0x5D1F is the
//     manager pointer (null / manager A / manager B); the SysIf fixture's engine block is too small for that offset;
//   * direct calls mocked: 0x0043B930 (RET 4), 0x005BBFA0 (RET 8, ECX = the node object at this+8), 0x005BF750 (RET 4);
//   * the manager's slot 5 (+0x14) is a NAKED pass-through mock (__thiscall RET 4): logs ECX and the argument and returns its ENTRY EAX unchanged half of the time. The original's EAX at the
//     tail jump is this->0x08 and at the plain call it is the manager's vtable pointer, so a reimplementation without the preload (or with the wrong value) fails;
//   * `on` covers: low byte nonzero, low byte zero (incl. 0x100 / 0xFFFFFF00: only the low byte is tested), random; node->0x6C zero/nonzero.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIGHT_vf010.cpp"

namespace {
uint32_t __cdecl H5(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(5u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H5
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00442A40, 145, ZLIGHT_vf010) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00442A40;
    lab::CallMocks cm;
    cm.mock(0x0043B930, (void*)&lab::MockU32<0x0043B930, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x005BF750, (void*)&lab::MockU32<0x005BF750, uint32_t>::fn);
    cm.sites({0x00442A4A, 0x00442A6B, 0x00442A9B, 0x00442ABB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtMgr[2];
    vtMgr[0].set(5, (void*)&M5);
    vtMgr[1].set(5, (void*)&M5);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t node[0x100];
    alignas(16) uint8_t sysblk[0x2000];
    alignas(16) uint8_t engine[0x6100];
    alignas(16) uint8_t mgr[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(engine, sizeof engine);
    sc.add(mgr[0], sizeof mgr[0]);
    sc.add(mgr[1], sizeof mgr[1]);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, engine, sizeof engine);
        lab::fill(c.rng, mgr[0], sizeof mgr[0]);
        lab::fill(c.rng, mgr[1], sizeof mgr[1]);
        lab::putp(mgr[0], 0, vtMgr[0].slot);
        lab::putp(mgr[1], 0, vtMgr[1].slot);
        lab::putp(self, 0x08, node);
        lab::putp(sysblk, 0x98, engine);
        switch (c.rng.below(5)) {                                           // manager: null (1/5), A, B
            case 0: lab::put32(engine, 0x5D1F, 0); break;
            case 1: case 2: lab::putp(engine, 0x5D1F, mgr[0]); break;
            default: lab::putp(engine, 0x5D1F, mgr[1]); break;
        }
        if (c.rng.below(6) == 0) lab::put32(node, 0x6C, 0);                 // node->0x6C == 0: early return 0
        uint32_t on;
        switch (c.rng.below(6)) {
            case 0: on = 0; break;
            case 1: on = 1; break;
            case 2: on = 0x100u * (1 + c.rng.below(0xFFFFFF)); break;       // low byte zero, upper bytes set
            case 3: on = 0xFFFFFFFFu; break;
            default: on = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, on); }, [&] { return h2::impl::ZLIGHT_vf010(self, nullptr, on); });
    }
}
