// Differential test: FUN_004d6560 (0x004D6560, __thiscall, RET 4). Mocked: 0x004D5EB0 (site 4D656D, one stack arg), 0x0042BDE0 (4D657B, 4D6589), 0x0042BFA0 (4D6597), 0x0042BE20 (4D65A5),
// 0x0042BDA0 (4D65B0) all __thiscall on the stream with one stack argument; 0x004D6450 (site 4D65B7, __thiscall, no stack argument, plain RET); 0x004D5D30 (site 4D65C4, one stack argument, RET 4) is
// a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (its entry EAX = the result of 0x004D6450 comes back): the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d6560.cpp"

namespace {
uint32_t __cdecl s6560_H5D30(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x004D5D30, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void s6560_M5D30() {      // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call s6560_H5D30
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004D6560, 112, FUN_004d6560) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D6560;
    lab::CallMocks cm;
    cm.mock(0x004D5EB0, (void*)&lab::MockU32<0x004D5EB0, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BFA0, (void*)&lab::MockU32<0x0042BFA0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x004D6450, (void*)&lab::MockU32<0x004D6450>::fn);
    cm.mock(0x004D5D30, (void*)&s6560_M5D30);
    cm.sites({0x004D656D, 0x004D657B, 0x004D6589, 0x004D6597, 0x004D65A5, 0x004D65B0, 0x004D65B7, 0x004D65C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d6560(self, nullptr, stream); });
    }
}
