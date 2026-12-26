// Differential test: EditPrint (0x00415BA0) against the original code. cdecl, one stack argument.
// Global fixture: 0x006A8C5C holds a pointer to a mock object (vtable at dword 0; slot 11 is the mock). The slot is a naked cdecl pass-through: like real callees it sometimes
// returns WITHOUT writing EAX (the object pointer comes back), sometimes writes only AL, sometimes a full EAX. Only the naked thunk EditPrint_CallVt11 can pass the test.
#include "lab.h"
#include "../../src/engine/EditPrint.cpp"

namespace {
uint32_t __cdecl H11(uint32_t eaxIn, void* obj, const void* addr, uint32_t arg) {
    lab::rec(11, obj, addr, arg);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                              // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);     // only AL written
        default: return lab::ret32();                                      // full EAX written
    }
}
__declspec(naked) uint32_t __cdecl M11() {    // cdecl (obj, addr, arg); EAX = the entry EAX (the object pointer): calls H11(eax, obj, addr, arg)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        call H11
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x00415BA0, 25, EditPrint) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x00415BA0;
    lab::MockVT vt;
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.globalPtr(0x006A8C5C, obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arg); }, [&] { return h2::impl::EditPrint(arg); });
    }
}
