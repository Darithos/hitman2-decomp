// Differential test: ZSIGTE_GetpCUI (0x004A27B0, __thiscall, no stack argument, plain RET) against the original code. Global g_pSysInterface = lab::SysIf fixture.
// 0x00422270 (`lea eax,[ecx+0x1c4b]`) runs for real: the sub-object lives at engine+0x1C4B with its mock vtable at that (unaligned) address. Mocked: slot 34 of that sub-object (TWO stack
// args: the 0x684994 immediate, logged, and the address of the 4-byte local, which must hold 0 on entry (logged) and receives 0 or a random value; the pointer itself is not logged: it is
// a stack address); 0x00424330 (__thiscall(engine, id), RET 4, site 004A280D) returns a random full EAX and logs the id (the cached value, re-read from this+0xF3). this+0xF3 is 0 in half
// of the cases (slot-34 path) else random. EAX (0 or the lookup result) and the cached dword at this+0xF3 compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSIGTE_GetpCUI.cpp"

namespace {
uint32_t __fastcall T_M34(void* self, void*, uint32_t a, uint32_t pLocal) {
    uint32_t* const p = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(pLocal));
    lab::rec(34, self, a, *p);
    const uint32_t r = lab::ret32();
    *p = (r % 3 == 0) ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A27B0, 101, ZSIGTE_GetpCUI) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A27B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004A280D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(34, (void*)&T_M34);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, vt.slot);
        if (i & 1) lab::put32(self, 0xF3, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSIGTE_GetpCUI(self, nullptr); });
    }
}
