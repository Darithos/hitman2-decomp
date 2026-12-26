// Differential test: FUN_00531550 (0x00531550, __thiscall(stream), RET 4) against the original code. Global g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf). Calls (all __thiscall,
// one stack argument): 0x0042C0B0 on the stream with [this+8] (mocked at 0x0053155F), then four rounds of 0x00424310 on [sys+0x98] with the dword at this+0xC+4k (mocked at 0x0053157F; its
// result is the argument of the next call) and 0x0042BDC0 on the stream (a NAKED pass-through mock at 0x00531587: it returns its entry EAX (= the 0x00424310 result) / AL-patched / random).
// EAX = the last 0x0042BDC0 result in full. The system interface is re-read each round: the 0x00424310 mock rewrites the global's block field [sys+0x98] sometimes so a single read is caught.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00531550.cpp"

namespace {
lab::SysIf* g_k1550_sys = nullptr;
alignas(16) uint8_t g_k1550_alt[0x20];
uint32_t __fastcall k1550_Conv(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424310, ecx, a);
    if (g_k1550_sys && (lab::ret32() & 3) == 0) lab::putp(g_k1550_sys->blk, 0x98, g_k1550_alt);       // the next round reads a different engine pointer
    return lab::ret32();
}
uint32_t k1550_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl k1550_H(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0x0042BDC0, ecxIn, eaxIn, a); return k1550_res(eaxIn); }
__declspec(naked) void k1550_Out() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call k1550_H
                                             add  esp, 12
                                             ret  4 } }
}

LAB_TEST(0x00531550, 72, FUN_00531550) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00531550;
    lab::CallMocks cm;
    cm.mock(0x0042C0B0, (void*)&lab::MockU32<0x0042C0B0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&k1550_Conv);
    cm.mock(0x0042BDC0, (void*)&k1550_Out);
    cm.sites({0x0053155F, 0x0053157F, 0x00531587});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(g_k1550_alt, sizeof g_k1550_alt);
    sys.declare(sc);
    g_k1550_sys = &sys;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, g_k1550_alt, sizeof g_k1550_alt);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00531550(self, nullptr, stream); });
    }
    g_k1550_sys = nullptr;
}
