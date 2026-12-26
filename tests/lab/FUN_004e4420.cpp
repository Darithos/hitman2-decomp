// Differential test: FUN_004e4420 (0x004E4420, __thiscall(), plain RET) against the original code. Callees mocked: 0x005BBFA0 (__thiscall, RET 8), 0x005BCC30 (__thiscall, RET 4, writes
// the 12-byte stack temporary whose address it receives: R2; the mock logs only whether the pointer is non-null, a stack address differs between the two runs), 0x0042C3A0 (__thiscall,
// RET 8; its result is the function's EAX, compared in full) and the virtual slot 17 of the object [this+0x6E] (no stack argument; vtable = a mock). [this+0x6E] and [[this+0x6E]+8]
// point at separate blocks; the byte this+0x13A is cleared by the function.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004e4420.cpp"

namespace {
uint32_t __fastcall T4420Stat(void* ecx, void*, void* buf) {
    lab::rec(0x005BCC30, ecx, static_cast<uint32_t>(buf != nullptr));
    for (int k = 0; k < 3; ++k) static_cast<uint32_t*>(buf)[k] = lab::ret32();     // the whole 12-byte temporary
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004E4420, 68, FUN_004e4420) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E4420;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x005BCC30, (void*)&T4420Stat);
    cm.mock(0x0042C3A0, (void*)&lab::MockU32<0x0042C3A0, uint32_t, uint32_t>::fn);
    cm.sites({0x004E4437, 0x004E4447, 0x004E445A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(17, (void*)&lab::MockU32<17>::fn);                 // [vt+0x44] of the object at this+0x6E; vtable address unknown (receiver loaded from the object)
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t o[0x40];
    alignas(16) uint8_t inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0x6E, o);
        lab::putp(o, 0, vt.slot);
        lab::putp(o, 8, inner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004e4420(self, nullptr); });
    }
}
