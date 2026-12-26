// Differential test: CNewDialogCamera_Command (0x004C98D0): __thiscall (this, cmd, data), RET 8, EAX = 0 on every path (compared in full).
// Fixtures: this (0x120 bytes, mock vtable at dword 0: slot 11), g = this[0x6E] (ZGEOM-like: slots 71 / 115), geomA / geomB (the GeomRefToPtr results: slot 115),
// s (the scene object returned by GetSceneCom: slot 34 writes a scripted dword, zero about half of the time, through its out pointer and logs the dword it found there),
// inp (the object at [g_pSysInterface+0x1704]: slots 26 / 27), data (8 bytes), g_pSysInterface (lab::SysIf).
// Direct mocks: 0x00424330 GeomRefToPtr (__thiscall RET 4: logs ECX and the ref, returns geomA / geomB / null), 0x00424310 GeomPtrToRef (__thiscall RET 4),
// 0x00422270 GetSceneCom (__thiscall plain RET: returns s), 0x004C9DB0 CalcCameraPoses (__thiscall plain RET), 0x004206E0 (__thiscall RET 16).
// cmd is one of the six command words of this (or random); the command words are made distinct so every branch is reached.
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/game/CNewDialogCamera_Command.cpp"

namespace {
uint8_t* ndcCmd_a = nullptr;
uint8_t* ndcCmd_b = nullptr;
uint8_t* ndcCmd_s = nullptr;
void* __fastcall ndcCmd_RefToPtr(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return nullptr;
    return (r & 4) ? ndcCmd_a : ndcCmd_b;
}
void* __fastcall ndcCmd_Scene(void* self, void*) { lab::rec(0x00422270, self); return ndcCmd_s; }
uint32_t __fastcall ndcCmd_V34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C98D0, 777, CNewDialogCamera_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004C98D0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&ndcCmd_RefToPtr);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&ndcCmd_Scene);
    cm.mock(0x004C9DB0, (void*)&lab::MockU32<0x004C9DB0>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004C9932, 0x004C994B, 0x004C99AA, 0x004C99DA, 0x004C99F9, 0x004C9A4F, 0x004C9A7F, 0x004C9ACC, 0x004C9B14, 0x004C9B64,
              0x004C9BAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::MockVT vtSelf, vtG, vtA, vtS, vtInp;
    vtSelf.set(11, (void*)&lab::MockU32<11>::fn);
    vtG.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    vtG.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtA.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtS.set(34, (void*)&ndcCmd_V34);
    vtInp.set(26, (void*)&lab::MockU32<26, uint32_t>::fn);
    vtInp.set(27, (void*)&lab::MockU32<27, uint32_t>::fn);
    alignas(16) static uint8_t self[0x120];
    alignas(16) static uint8_t g[0x20];
    alignas(16) static uint8_t a[0x20];
    alignas(16) static uint8_t b[0x20];
    alignas(16) static uint8_t s[0x20];
    alignas(16) static uint8_t inp[0x20];
    alignas(16) static uint8_t data[8];
    ndcCmd_a = a;
    ndcCmd_b = b;
    ndcCmd_s = s;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g, sizeof g);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    sc.add(s, sizeof s);
    sc.add(inp, sizeof inp);
    sc.add(data, sizeof data);
    sys.declare(sc);
    static const uint32_t offs[6] = {0x77, 0x7B, 0x7F, 0x7D, 0x81, 0x83};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g, sizeof g);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, s, sizeof s);
        lab::fill(c.rng, inp, sizeof inp);
        lab::fill(c.rng, data, sizeof data);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6E, g);
        lab::putp(g, 0, vtG.slot);
        lab::putp(a, 0, vtA.slot);
        lab::putp(b, 0, vtA.slot);
        lab::putp(s, 0, vtS.slot);
        lab::putp(sys.blk, 0x1704, inp);
        lab::putp(inp, 0, vtInp.slot);
        // six distinct command words
        const uint32_t base = c.rng.u32() & 0xFFF0u;
        for (int k = 0; k < 6; ++k) { const uint16_t w = (uint16_t)(base + k); memcpy(self + offs[k], &w, 2); }
        const uint32_t r = c.rng.u32();
        if (r & 0x100) self[0x91] = 0;
        uint32_t cmd = c.rng.u32();
        const uint32_t pick = r % 8;
        if (pick < 6) cmd = (cmd & 0xFFFF0000u) | (uint32_t)(uint16_t)(base + pick);
        else cmd = (cmd & 0xFFFF0000u) | (uint32_t)(uint16_t)(base + 6 + (r >> 16) % 8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, data); },
                  [&] { return h2::impl::CNewDialogCamera_Command(self, nullptr, cmd, data); });
    }
}
