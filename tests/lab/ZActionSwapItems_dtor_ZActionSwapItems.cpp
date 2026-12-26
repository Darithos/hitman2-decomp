// Differential test: ZActionSwapItems::~ZActionSwapItems (0x00485490, scalar deleting destructor, thiscall RET 4) against the original code. The base destructor body 0x00526B80
// (`mov [ecx],0x64B380 ; ret`: __thiscall, no stack argument, ECX logged) and 0x004029D0 (operator_delete: __cdecl, one argument; the mock logs it) are mocked; EAX = this is compared
// in full; the flag bit 0 is driven both ways (the other bits random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionSwapItems_dtor_ZActionSwapItems.cpp"

namespace {
void __cdecl MDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
} // namespace

LAB_TEST(0x00485490, 30, ZActionSwapItems_dtor_ZActionSwapItems) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00485490;
    lab::CallMocks cm;
    cm.mock(0x00526B80, (void*)&lab::MockU32<0x00526B80>::fn);          // __thiscall, no stack argument, plain RET
    cm.mock(0x004029D0, (void*)&MDelete);                               // __cdecl
    cm.sites({0x00485493, 0x004854A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZActionSwapItems_dtor_ZActionSwapItems(self, nullptr, flags); });
    }
}
