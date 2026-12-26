// Differential test: FUN_004ee6f0 (0x004EE6F0). __thiscall, no stack argument, plain RET; EAX = this[0x8E] (full pointer). Direct callees (all mocked with CUSTOM mocks that log the CONTENT of the
// stack-local buffers, never their addresses, and fill them with scripted bytes): 0x005C1F10 (__thiscall, no stack argument; site 0x004EE727; A = 12 bytes), 0x005C4090 (TRUE REGISTER convention:
// ECX = B, EDX = A, ONE stack argument = 0, RET 4; site 0x004EE736; fills the 36 bytes of B), 0x00520680 (__thiscall, TWO stack arguments (&B, &this[0x227]), RET 8; site 0x004EE747; logs B).
// The original and our version both have a 0x30-byte frame. this[0x8E] points at a fake base object whose +0x11E2 byte is cleared. Compared: EAX, call log, post-state of both blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004ee6f0.cpp"

namespace {
uint32_t __fastcall m6_Vec(void* self, void*) {
    lab::rec(0x005C1F10, nullptr);
    uint32_t* a = static_cast<uint32_t*>(self);
    for (int i = 0; i < 3; ++i) { lab::rec(0x1000 + i, nullptr, a[i]); a[i] = lab::ret32(); }
    return lab::ret32();
}
uint32_t __cdecl m6_H4090(void* B, uint32_t* A, uint32_t arg) {
    lab::rec(0x005C4090, nullptr, arg, A[0], A[1], A[2]);
    uint32_t* b = static_cast<uint32_t*>(B);
    for (int i = 0; i < 9; ++i) b[i] = lab::ret32();
    return lab::ret32();
}
__declspec(naked) void m6_M4090() { __asm { push dword ptr [esp + 4]
                                            push edx
                                            push ecx
                                            call m6_H4090
                                            add  esp, 12
                                            ret  4 } }
uint32_t __fastcall m6_Set(void* self, void*, const uint32_t* B, void* flag) {
    lab::rec(0x00520680, self, flag);
    for (int i = 0; i < 9; ++i) lab::rec(0x2000 + i, nullptr, B[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004EE6F0, 111, FUN_004ee6f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EE6F0;
    lab::CallMocks cm;
    cm.mock(0x005C1F10, (void*)&m6_Vec);
    cm.mock(0x005C4090, (void*)&m6_M4090);
    cm.mock(0x00520680, (void*)&m6_Set);
    cm.sites({0x004EE727, 0x004EE736, 0x004EE747});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t base[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(base, sizeof base);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, base, sizeof base);
        lab::putp(self, 0x8E, base);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004ee6f0(self, nullptr); });
    }
}
