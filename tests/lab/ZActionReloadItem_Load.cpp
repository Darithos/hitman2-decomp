// Differential test: ZActionReloadItem_Load (0x00485840, __thiscall, one stack argument, RET 4) against the original code. The stream helpers 0x0042BDE0 (>> int*) and 0x0042BE20 (>> bool*)
// are mocked (__thiscall on the stream, 1 stack arg each, RET 4): they log the stream and WHICH slot the pointer designates (this+0x28 / a stack local; raw stack addresses differ between the
// two runs), write a scripted value through it (the flag byte is zero about half of the time) and return a random result. Slot 9 (call [vt+0x24], one stack argument, RET 4; vtable of the
// ctor 0x0064B430) is a NAKED pass-through mock (logs ECX, the entry EAX and the argument; returns the entry EAX or a random value). EAX compared in full, post-state of self/stream.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZActionReloadItem_Load.cpp"

namespace {
uint8_t* g_self;
uint32_t __fastcall MockInt(void* stream, void*, uint32_t* p) {          // 0x0042BDE0
    lab::rec(0x0042BDE0, stream, (uint32_t)((uint8_t*)p == g_self + 0x28 ? 1u : 2u));
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MockBool(void* stream, void*, uint8_t* p) {          // 0x0042BE20
    lab::rec(0x0042BE20, stream, 0u);
    const uint32_t r = lab::ret32();
    *p = (r & 1) ? 0 : (uint8_t)(r >> 8) | 1;
    return lab::ret32();
}
uint32_t __cdecl H9(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(9, self, eaxIn, a1);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M9() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H9
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00485840, 73, ZActionReloadItem_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00485840;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MockInt);
    cm.mock(0x0042BE20, (void*)&MockBool);
    cm.sites({0x0048584F, 0x0048585B, 0x0048586F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x40], stream[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZActionReloadItem_Load(self, nullptr, stream); });
    }
}
