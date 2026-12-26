// Differential test: FUN_005ccf70 (0x005CCF70) against the original code. __thiscall without stack arguments, plain RET. Loop: while [this+4] is neither [this+8] nor 0: 0x005CCE50 (mocked, __thiscall RET 4;
// its mock rewrites [this+4] so that the loop ends: = [this+8], = 0 or another node) then the sink's slot 8 (RET 4 mock; the sink's vtable pointer is read before the erase call and used after it: the mock
// of 0x005CCE50 also swaps the sink's dword 0 for another vtable in some runs). Then the sink's slot 0 (naked EAX pass-through mock, RET 4) when this+0x1D is not null. EAX compared in full: the
// loop-test value on the null-sink path, the slot-0 mock's result otherwise (it returns its entry EAX unchanged / with only AL replaced / random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ccf70.cpp"

namespace {
uint8_t* t05ccf70_sink = nullptr;       // the sink object
void* t05ccf70_vt2 = nullptr;           // a second vtable the erase mock may install in the sink (the original keeps calling through the vtable pointer it read BEFORE the erase)
uint32_t __fastcall t05ccf70_Erase(void* self, void*, uint32_t node) {      // 0x005CCE50
    lab::rec(0x005CCE50, self, node);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
        case 0: lab::put32(self, 4, lab::get32(self, 8)); break;
        case 1: lab::put32(self, 4, 0u); break;
        default: lab::put32(self, 4, (r >> 8) | 0x1000u); break;                 // another node: the loop continues
    }
    if ((r & 0xC00u) == 0xC00u) lab::putp(t05ccf70_sink, 0, t05ccf70_vt2);
    return r;
}
uint32_t __fastcall t05ccf70_Slot8(void* self, void*, uint32_t a) { lab::rec(8, self, a); return lab::ret32(); }
uint32_t __fastcall t05ccf70_Slot8b(void* self, void*, uint32_t a) { lab::rec(88, self, a); return lab::ret32(); }
uint32_t __cdecl t05ccf70_H0(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(0, self, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t05ccf70_M0() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm call t05ccf70_H0 __asm add esp, 12 __asm ret 4 }
} // namespace

LAB_TEST(0x005CCF70, 66, FUN_005ccf70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005CCF70;
    lab::CallMocks cm;
    cm.mock(0x005CCE50, (void*)&t05ccf70_Erase);
    cm.sites({0x005CCF94});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&t05ccf70_M0);
    vt.set(8, (void*)&t05ccf70_Slot8);        // displacement 0x20 of the sink's vtable
    lab::MockVT vt2;
    vt2.set(0, (void*)&t05ccf70_M0);
    vt2.set(8, (void*)&t05ccf70_Slot8b);
    t05ccf70_vt2 = vt2.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sink[0x40];
    t05ccf70_sink = sink;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sink, sizeof sink);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sink, sizeof sink);
        lab::putp(sink, 0, vt.slot);
        const uint32_t m = c.rng.below(8);
        const uint32_t first = c.rng.u32() | 0x1000u;
        const uint32_t nil = c.rng.u32() | 0x2000u;
        lab::put32(self, 8, nil);
        if (m == 0) lab::put32(self, 4, nil);                    // loop skipped: first == sentinel
        else if (m == 1) lab::put32(self, 4, 0u);                // loop skipped: first == 0 (sentinel not 0)
        else lab::put32(self, 4, first);                         // loop runs at least once
        if (c.rng.below(5) == 0) lab::put32(self, 0x1D, 0u);     // no sink (only possible when the loop does not run)
        else lab::putp(self, 0x1D, sink);
        if (lab::get32(self, 0x1D) == 0u && m >= 2) lab::putp(self, 0x1D, sink);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ccf70(self, nullptr); });
    }
}
