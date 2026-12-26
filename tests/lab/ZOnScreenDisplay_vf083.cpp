// Differential test: ZOnScreenDisplay_vf083 (0x00561B00) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h):
//  * 0x00563B10 / 0x00561F20 (set defaults / reload layout, __thiscall, no args): log `this`; they also MODIFY the object (this->8 and the owner pointer at this+0x5CD, which is
//    switched between two owner objects) so the original's "read both fields AFTER the two calls" order is compared, not only their values;
//  * 0x005C2BE0 (3x3 matrix constructor on ECX, a stack address): writes 9 scripted dwords into the 36 bytes it is given (nothing to log: the address differs between the runs);
//  * vtable slot 144 of the owner (`call [eax+0x240]`, 1 arg) is a normal mock;
//  * vtable slot 32 of the object (`call [eax+0x80]`, args (matrix, vector), RET 8) is a NAKED wrapper around a mock that LOGS its entry EAX (= the vtable pointer in the original),
//    the matrix (9 dwords) and the vector (3 dwords) BY VALUE, then writes 48 bytes (the whole frame region the original reserved: `sub esp,0x30`) starting at the vector pointer
//    (R2: a too small frame in the reimplementation smashes the stack), and sometimes returns WITHOUT writing all of EAX ((entry EAX & 0xFFFFFF00) | AL). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf083.cpp"

namespace {
uint32_t g_eaxIn = 0;
alignas(16) uint8_t g_owner[2][0x40];

uint32_t __fastcall M563B10(void* self, void*) {
    lab::rec(0x00563B10, self);
    lab::put32(self, 8, lab::ret32());                                      // this->8 changes: read again after the call
    return lab::ret32();
}
uint32_t __fastcall M561F20(void* self, void*) {
    lab::rec(0x00561F20, self);
    lab::put32(self, 8, lab::ret32());
    lab::putp(self, 0x5CD, g_owner[lab::ret32() & 1]);                      // the owner pointer changes: read again after the call
    return lab::ret32();
}
uint32_t __fastcall M5C2BE0(void* self, void*) {
    lab::rec(0x005C2BE0, nullptr);
    for (int k = 0; k < 9; ++k) lab::put32(self, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall Slot32Impl(void* self, void*, const uint8_t* mat, uint8_t* vec) {
    lab::rec(32, self);
    lab::g_env.log.push_back(g_eaxIn);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(lab::get32(mat, 4 * k));
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(vec, 4 * k));
    uint32_t s = lab::ret32();
    for (int k = 0; k < 12; ++k) {                                          // the whole frame region of the original (48 bytes) from the vector pointer
        s = s * 1664525u + 1013904223u;
        lab::put32(vec, 4 * k, s);
    }
    const uint32_t r = lab::ret32();
    if (r & 1) return (g_eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);        // AL-only return
    return lab::ret32();
}
__declspec(naked) void Slot32W() {          // __thiscall, 2 stack args, RET 8: remember the entry EAX, continue in the __fastcall mock (same stack layout, same RET 8)
    __asm {
        mov dword ptr [g_eaxIn], eax
        jmp Slot32Impl
    }
}
} // namespace

LAB_TEST(0x00561B00, 94, ZOnScreenDisplay_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00561B00;
    lab::MockVT vtSelf, vtOwner;
    vtSelf.set(32, (void*)&Slot32W);
    vtOwner.set(144, (void*)&lab::MockU32<144, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00563B10, (void*)&M563B10);
    cm.mock(0x00561F20, (void*)&M561F20);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x00561B06, 0x00561B0D, 0x00561B28});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_owner[0], sizeof g_owner[0]);
    sc.add(g_owner[1], sizeof g_owner[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_owner[0], sizeof g_owner[0]);
        lab::fill(c.rng, g_owner[1], sizeof g_owner[1]);
        lab::putp(g_owner[0], 0, vtOwner.slot);
        lab::putp(g_owner[1], 0, vtOwner.slot);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x5CD, g_owner[c.rng.below(2)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZOnScreenDisplay_vf083(self, nullptr); });
    }
}
