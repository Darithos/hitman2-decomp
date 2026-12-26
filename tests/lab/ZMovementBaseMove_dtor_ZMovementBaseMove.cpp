// Differential test: ZMovementBaseMove::~ZMovementBaseMove (0x00458770, scalar deleting destructor, thiscall RET 4) against the original code. The destructor body 0x00458790
// (`mov [ecx],0x6466E8 ; jmp 0x00457C00`: __thiscall, no stack argument, ECX logged) and 0x004029D0 (operator_delete: __cdecl, one argument; the mock logs it) are mocked; EAX = this is
// compared in full; the flag bit 0 is driven both ways (the other bits random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMovementBaseMove_dtor_ZMovementBaseMove.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00458770, 30, ZMovementBaseMove_dtor_ZMovementBaseMove) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00458770;
    lab::CallMocks cm;
    cm.mock(0x00458790, (void*)&lab::MockU32<0x00458790>::fn);          // __thiscall, no stack argument, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x00458773, 0x00458780});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZMovementBaseMove_dtor_ZMovementBaseMove(self, nullptr, flags); });
    }
}
