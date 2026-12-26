// Differential test: ZMoveOnSpline_vf176 (0x00592A60) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the pointer at sys+0x189C is the first test (zero some of the time);
// the engine object at +0x98 is only passed on as ECX to the mocked callees. Direct calls mocked (call sites in decomp\lab\00592A60.calls.txt):
//   0x005BCC90 __thiscall(this->8, out) RET 4: writes ALL 0x24 bytes behind `out` (the original's whole local frame, R2) with scripted values;
//   0x00441320 __thiscall(this, out+8, this->8+0x30, a, 0, 0, 0) RET 0x18: logs the 0x1C bytes behind its first argument BY VALUE (the stack address itself differs between the two runs) and the other
//     arguments, then overwrites the whole 0x1C bytes; full random EAX (it is the returned value);
//   0x004242C0 __thiscall(engine, r) RET 4: an object or null; 0x00424310 / 0x004543F0: logged only.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf176.cpp"

namespace {
uint32_t __fastcall M5BCC90(void* self, void*, uint32_t* out) {
    lab::rec(0x005BCC90, self);
    for (int i = 0; i < 9; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M441320(void* self, void*, uint32_t* out, void* q, uint32_t a, uint32_t z1, uint32_t z2, uint32_t z3) {
    lab::rec(0x00441320, self, q, a, z1, z2, z3);
    for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(out[i]);       // what the first mock left in local + 8 .. local + 0x24
    for (int i = 0; i < 7; ++i) out[i] = lab::ret32();                   // the callee may write the whole region
    return lab::ret32();
}
}

LAB_TEST(0x00592A60, 137, ZMoveOnSpline_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                    // RET 4
    const Fn original = (Fn)0x00592A60;
    alignas(16) uint8_t self[0x40], owner[0x80], objD[0x40];
    lab::g_retPtrs.assign({(void*)objD, (void*)nullptr, (void*)objD});
    lab::CallMocks cm;
    cm.mock(0x005BCC90, (void*)&M5BCC90);
    cm.mock(0x00441320, (void*)&M441320);
    cm.mock(0x004242C0, (void*)&lab::MockPtr<0x004242C0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, void*>::fn);
    cm.mock(0x004543F0, (void*)&lab::MockU32<0x004543F0, uint32_t>::fn);
    cm.sites({0x00592A7F, 0x00592A9D, 0x00592AB1, 0x00592AC8, 0x00592AD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(objD, sizeof objD);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, objD, sizeof objD);
        sys.fill(c.rng);
        lab::putp(self, 0x8, owner);
        lab::put32(sys.blk, 0x189C, c.rng.below(5) == 0 ? 0u : c.rng.u32() | 1u);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZMoveOnSpline_vf176(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
