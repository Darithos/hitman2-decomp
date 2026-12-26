// Differential test: CIngameMap_AddMapGroup (0x00541CE0, __thiscall, three stack arguments, RET 12) against the original code. The REFTAB embedded at this+0x18E gets a mock vtable whose slots
// 18 (+0x48, iterator init: writes scripted dwords into the caller's 12-byte buffer), 21 (+0x54, iterator next: logs the buffer's bytes, returns one of 3 element blocks or null) and 1 (+0x04, Add:
// returns a pointer into a writable block) are custom mocks; 0x00619070 (CRT _strcmpi, cdecl) and 0x00424330 (GeomRefToPtr, __thiscall one arg) are call mocks. Elements carry the searched ref in +4
// in about half of the cases (first / later / never match). Global: g_pSysInterface via lab::SysIf. EAX = vf1 result - 4 (or 0 on the REFERENCE path), compared in full. The `this+0x18E == 0`
// branch (this = 0xFFFFFE72) cannot be driven; its join is reached by the loop exits, so every instruction is covered.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CIngameMap_AddMapGroup.cpp"

namespace {
uint8_t* g_amgOut = nullptr;
uint32_t __cdecl amgStr(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : ((r & 1) ? 1u : 0xFFFFFFFFu);
}
uint32_t __fastcall amgIterInit(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) { it[i] = lab::ret32(); lab::g_env.log.push_back(it[i]); }
    return lab::ret32();
}
void* __fastcall amgIterNext(void* self, void*, const uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    return lab::retPtr();
}
void* __fastcall amgAdd(void* self, void*, uint32_t count) {
    lab::rec(1, self, count);
    return g_amgOut + 0x10;
}
} // namespace

LAB_TEST(0x00541CE0, 200, CIngameMap_AddMapGroup) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*, uint32_t);
    const Fn original = (Fn)0x00541CE0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&amgStr);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00541CF0, 0x00541D7D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&amgIterInit);
    vt.set(21, (void*)&amgIterNext);
    vt.set(1, (void*)&amgAdd);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t out[0x40];
    alignas(16) uint8_t el[3][0x20];
    alignas(16) char nameBuf[16] = "somename";
    g_amgOut = out;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (auto& e : el) sc.add(e, sizeof e);
    sys.declare(sc);
    lab::g_retPtrs = {el[0], el[1], el[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        for (auto& e : el) lab::fill(c.rng, e, sizeof e);
        sys.fill(c.rng);
        lab::putp(self, 0x18E, vt.slot);
        const uint32_t ref = c.rng.u32(), count = c.rng.u32();
        for (auto& e : el) if (c.rng.coin()) lab::put32(e, 4, ref);
        if ((i % 5) == 0) lab::put32(self, 0x1AA, 0u);                      // counter 0 / wrap boundary
        if ((i % 7) == 0) lab::put32(self, 0x1AA, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, nameBuf, count); }, [&] { return h2::impl::CIngameMap_AddMapGroup(self, nullptr, ref, nameBuf, count); });
    }
}
