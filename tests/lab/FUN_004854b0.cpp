// Differential test: FUN_004854b0 (0x004854B0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object (tests/lab/sysif.h).
// Direct callees mocked:
//   0x0042BDE0  __thiscall (ECX = the stream argument, one stack argument = the ADDRESS of the caller's own argument slot, RET 4): the mock logs ECX and the VALUE behind the pointer
//               (the address differs between the original's and our frame) and in about half of the cases overwrites that slot like the real stream read does, so a missing
//               re-read of the slot after the call shows in the next call's log.
//   0x00424330  __thiscall (ECX = the engine object, one stack argument = the slot value re-read after the call, RET 4 through `jmp 0x00428470`): random full EAX, which must be returned
//               and stored at this+8.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004854b0.cpp"

namespace {
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* slot) {
    lab::rec(0x0042BDE0, self, *slot);
    if (lab::ret32() & 1) *slot = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004854B0, 46, FUN_004854b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004854B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004854BC, 0x004854D2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004854b0(self, nullptr, (uint32_t)(uintptr_t)stream); });
    }
}
