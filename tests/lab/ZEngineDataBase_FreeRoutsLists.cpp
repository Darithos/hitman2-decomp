// Differential test: ZEngineDataBase_FreeRoutsLists (0x00422DC0) against the original code.
//   the 32 objects at this+0x44..: separate 16-byte mock blocks with a vtable whose slot 0 (deleting dtor, one stack arg) logs this and the arg and scribbles the object's dword 4;
//       each list pointer is null about half of the time.
//   0x00425190 (__thiscall, no args) call 0x00422DF4, 0x004029D0 (__cdecl, one arg, the caller pops it) call 0x00422DFA: mocks that log; the object at +0xC4 is null a third of the time.
//   0x0041BD60 tail jump 0x00422E15: __thiscall no args: logs ECX (= this + 0xC8), scribbles the two dwords it really writes (+0xA04, +0xA0C) and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_FreeRoutsLists.cpp"

namespace {
uint32_t __fastcall MDtor(void* self, void*, uint32_t a) {
    lab::rec(0xD0000000u, self, a);
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    return lab::ret32();
}
uint32_t __fastcall M41BD60(void* self, void*) {
    lab::rec(0x0041BD60, self);
    lab::put32(self, 0xA04, lab::ret32());
    lab::put32(self, 0xA0C, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00422DC0, 90, ZEngineDataBase_FreeRoutsLists) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00422DC0;
    lab::MockVT vt;
    vt.set(0, (void*)&MDtor);
    lab::CallMocks cm;
    cm.mock(0x00425190, (void*)&lab::MockU32<0x00425190>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x0041BD60, (void*)&M41BD60);
    cm.sites({0x00422DF4, 0x00422DFA, 0x00422E15});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xAE0];
    alignas(16) uint8_t objs[33][16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        const unsigned density = c.rng.below(4);                                    // 0: all null, 1: all set, else half
        for (unsigned k = 0; k < 32; ++k) {
            const bool set = density == 0 ? false : density == 1 ? true : c.rng.coin();
            lab::put32(self, 0x44 + 4 * k, set ? (uint32_t)(uintptr_t)objs[k] : 0u);
        }
        lab::put32(self, 0xC4, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)objs[32]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_FreeRoutsLists(self, nullptr); });
    }
}
