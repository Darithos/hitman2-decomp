// Differential test: ZScrollbar_vf083 (0x004BFE00) against the original code: 0x004BF300(this); this.vf210(this->0xB0); tail jump to this.vf205().
//   0x004BF300 (call site 0x004BFE03, thiscall, plain RET) is a call mock; it also CHANGES this->0xB0 and this's vtable pointer half of the time (the original reads both AFTER the call).
//   Slot 210 (RET 4: one argument = the value of this->0xB0 after 0x004BF300) and slot 205 (RET 0) are NAKED pass-through mocks with the targets' real conventions; each returns its ENTRY
//   EAX unchanged half of the time: slot 210's entry EAX is the vtable pointer, slot 205's entry EAX is slot 210's result, so the original's final EAX can be the vtable pointer, slot 210's
//   value, or slot 205's own value, and the reimplementation only matches if it preloads EAX at both calls. Two vtables alternate. Full EAX compared; the log shows ECX and the argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_vf083.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::MockVT g_vtA, g_vtB;
uint32_t __fastcall M4BF300(void* self, void*) {
    lab::rec(0x004BF300u, self);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0xB0, lab::ret32());
    if (r & 2) lab::putp(g_self, 0, (r & 4) ? g_vtA.slot : g_vtB.slot);
    return lab::ret32();
}
uint32_t __cdecl H210(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(210u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock210() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H210
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H205(void* self, uint32_t eaxIn) {
    lab::rec(205u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock205() {
    __asm {
        push eax
        push ecx
        call H205
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BFE00, 36, ZScrollbar_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BFE00;
    g_vtA.set(210, (void*)&Mock210);
    g_vtA.set(205, (void*)&Mock205);
    g_vtB.set(210, (void*)&Mock210);
    g_vtB.set(205, (void*)&Mock205);
    lab::CallMocks cm;
    cm.mock(0x004BF300, (void*)&M4BF300);
    cm.sites({0x004BFE03});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScrollbar_vf083(self, nullptr); });
    }
}
