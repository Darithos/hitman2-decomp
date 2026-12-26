// Differential test: ZWINGROUP_vf082 (0x004B9040) against the original code.
//  * 0x00425D50 (the `jmp -> ret` hook, __thiscall, no stack args) is a direct-call mock: it logs `this` and, half of the time, SWAPS the object's vtable to a second mock table.
//    The original loads the vtable AFTER that call, so a reimplementation that read it before the call would use the wrong table (different slot tag in the log).
//  * slot 28 (RET 4, one stack arg = pointer to the 36-byte record on the caller's stack) logs the record's 9 dwords BY VALUE (the address differs between the two stack frames),
//    then overwrites the WHOLE 36 bytes with random data (the real callee may write the whole record: a smaller local would corrupt the stack) and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINGROUP_vf082.cpp"

namespace {
lab::MockVT g_vtA, g_vtB;
uint32_t __fastcall HookMock(void* self, void*) {
    lab::rec(0x00425D50, self);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB.slot);
    return lab::ret32();
}
template <unsigned TAG> uint32_t __fastcall Slot28(void* self, void*, uint32_t* rec) {
    lab::rec(TAG, self);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(rec[i]);                   // content at call time, by value
    for (int i = 0; i < 9; ++i) rec[i] = lab::ret32();                              // the callee may write the whole 36-byte record
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B9040, 100, ZWINGROUP_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B9040;
    g_vtA.set(28, (void*)&Slot28<28>);
    g_vtB.set(28, (void*)&Slot28<0x1028>);
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&HookMock);
    cm.sites({0x004B9046});                                                          // the `call 0x00425d50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, g_vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); },
                  [&] { return h2::impl::ZWINGROUP_vf082(obj, nullptr); });
    }
}
