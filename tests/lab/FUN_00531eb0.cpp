// Differential test: FUN_00531EB0 (0x00531EB0) against the original code. __thiscall, one stack argument (RET 4: the stream a1); EAX = the base-class result when its AL is 0, else AL = 1 over the EAX the stream's slot 4
// call leaves. Mocks: 0x0054C7E0 (thiscall RET 4: AL zero a quarter of the time, random high bytes), 0x0042C0B0 x4 / 0x0042BDC0 x6 / 0x0042BE00 / 0x0042BFF0 (thiscall RET 4, log the VALUES pushed), 0x0040D7D0 (thiscall
// RET 0) and 0x00531550 (thiscall RET 4); the list at this+0x158 has slot 18 (+0x48) and slot 20 (+0x50) (1 arg each; the cursor is 3 dwords, written completely; slot 20 is a NAKED pass-through that sometimes returns its
// ENTRY EAX = &cursor, so the reimplementation's preload of EAX = &cur is checked: the 0x0040D7D0 mock logs its receiver, and a receiver equal to the live cursor address is logged as a marker because the two runs have different frames);
// the stream's slot 4 (+0x10, 2 args) is a naked pass-through returning its entry EAX (the last slot 20 result) some of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00531eb0.cpp"

namespace {
alignas(16) uint8_t Tfd_self[0x300], Tfd_stream[0x20];
lab::MockVT Tfd_lvt, Tfd_svt;
uint32_t Tfd_cur = 0;                                            // the live cursor address (set by slots 18 / 20)

uint32_t __fastcall Tfd_M54c7e0(void* self, void*, void* a1) {
    lab::rec(0x0054C7E0u, self, (uint32_t)(uintptr_t)a1);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall Tfd_M2(void* self, void*, uint32_t a) { lab::rec(0x0042C0B0u, self, a); return lab::ret32(); }
uint32_t __fastcall Tfd_Mdc0(void* self, void*, uint32_t a) { lab::rec(0x0042BDC0u, self, a); return lab::ret32(); }
uint32_t __fastcall Tfd_Me00(void* self, void*, uint32_t a) { lab::rec(0x0042BE00u, self, a); return lab::ret32(); }
uint32_t __fastcall Tfd_Mff0(void* self, void*, uint32_t a) { lab::rec(0x0042BFF0u, self, a); return lab::ret32(); }
uint32_t __fastcall Tfd_M550(void* self, void*, uint32_t a) { lab::rec(0x00531550u, self, a); return lab::ret32(); }
uint32_t __fastcall Tfd_Md7d0(void* self, void*) {
    lab::rec(0x0040D7D0u, (uint32_t)(uintptr_t)self == Tfd_cur ? (void*)0xC0DE0001u : self);
    return lab::ret32();
}
uint32_t __fastcall Tfd_V18(void* self, void*, uint32_t* p) {
    lab::rec(18u, self);
    Tfd_cur = (uint32_t)(uintptr_t)p;
    p[0] = lab::ret32() % 4 == 0 ? 0u : lab::ret32() | 1u;
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl Tfd_H20(void* ecxv, uint32_t* p, uint32_t eaxIn) {
    lab::rec(20u, ecxv, p[0]);
    Tfd_cur = (uint32_t)(uintptr_t)p;
    p[0] = lab::ret32() % 3 == 0 ? 0u : lab::ret32() | 1u;
    p[1] = lab::ret32(); p[2] = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Tfd_V20() {
    __asm {
        mov  edx, [esp + 4]
        push eax
        push edx
        push ecx
        call Tfd_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl Tfd_H4(void* ecxv, uint32_t a, uint32_t b, uint32_t eaxIn) {
    lab::rec(4u, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 1) && eaxIn != Tfd_cur) return eaxIn;                // returns without writing EAX (the entry EAX), except for a live stack address
    return lab::ret32();
}
__declspec(naked) void Tfd_V4() {
    __asm {
        mov  edx, [esp + 8]
        push eax
        push edx
        mov  edx, [esp + 12]
        push edx
        push ecx
        call Tfd_H4
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00531EB0, 304, FUN_00531eb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00531EB0;
    lab::CallMocks cm;
    cm.mock(0x0054C7E0, (void*)&Tfd_M54c7e0);
    cm.mock(0x0042C0B0, (void*)&Tfd_M2);
    cm.mock(0x0042BDC0, (void*)&Tfd_Mdc0);
    cm.mock(0x0042BE00, (void*)&Tfd_Me00);
    cm.mock(0x0042BFF0, (void*)&Tfd_Mff0);
    cm.mock(0x00531550, (void*)&Tfd_M550);
    cm.mock(0x0040D7D0, (void*)&Tfd_Md7d0);
    cm.sites({0x00531EBC, 0x00531ED7, 0x00531EE5, 0x00531EF3, 0x00531F01, 0x00531F0F, 0x00531F1D, 0x00531F2B, 0x00531F39, 0x00531F47, 0x00531F55, 0x00531F65, 0x00531F73, 0x00531FA4, 0x00531FAC});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tfd_lvt.set(18, (void*)&Tfd_V18);
    Tfd_lvt.set(20, (void*)&Tfd_V20);
    Tfd_svt.set(4, (void*)&Tfd_V4);
    lab::Scene sc;
    sc.add(Tfd_self, sizeof Tfd_self);
    sc.add(Tfd_stream, sizeof Tfd_stream);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, Tfd_self, sizeof Tfd_self);
        lab::fill(c.rng, Tfd_stream, sizeof Tfd_stream);
        lab::putp(Tfd_self + 0x158, 0, Tfd_lvt.slot);
        lab::putp(Tfd_stream, 0, Tfd_svt.slot);
        Tfd_cur = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tfd_self, Tfd_stream); }, [&] { return h2::impl::FUN_00531eb0(Tfd_self, nullptr, Tfd_stream); });
    }
}
