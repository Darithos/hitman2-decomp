// Differential test: ZEngineDataBase_DeleteEvent (0x00422880) against the original code (no globals, no direct calls). Mock objects: `ev` (the event: vtable with slot 1 = destructor, a NAKED
// pass-through RET 4, and slot 20 = a standard 3-argument mock; the flag fields at +8/+0x20/+0x28 and the pointers at +0x62/+0x6A are driven to every branch), `owner` (slot 80, 1 argument),
// `pblk` (the block [ev+0x6A] points at: fields +0x3F/+0x2B/+0x43 at odd offsets) and `obj` (this->4: slot 18 = a NAKED pass-through RET 4). The two naked mocks log ECX and the argument and
// return, half of the time (always in one case of five), their ENTRY EAX unchanged: for slot 1 that is the event's vtable pointer, for slot 18 the previous result, so the reimplementation only
// matches when it keeps that EAX chain (the full 32-bit EAX is compared). Not driven: owner == 0 and ev == 0 (the original dereferences ev at +0x28 with ev = 0).
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_DeleteEvent.cpp"

namespace {
bool g_allPass = false;
uint32_t __cdecl HD(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, ecxv, a1);
    const uint32_t r = lab::ret32();
    return (g_allPass || (r & 1)) ? eaxIn : lab::ret32();
}
#define PT_MOCK1(NAME, ID) __declspec(naked) void NAME() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm push ID __asm call HD __asm add esp, 16 __asm ret 4 }
PT_MOCK1(MSlot1, 1)
PT_MOCK1(MSlot18, 18)
} // namespace

LAB_TEST(0x00422880, 144, ZEngineDataBase_DeleteEvent) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00422880;
    lab::MockVT vtEvA, vtEvB, vtOwner, vtObj;
    vtEvA.set(1, (void*)&MSlot1);
    vtEvA.set(20, (void*)&lab::MockU32<20, uint32_t, uint32_t, uint32_t>::fn);
    vtEvB.set(1, (void*)&MSlot1);
    vtEvB.set(20, (void*)&lab::MockU32<20, uint32_t, uint32_t, uint32_t>::fn);
    vtOwner.set(80, (void*)&lab::MockU32<80, uint32_t>::fn);
    vtObj.set(18, (void*)&MSlot18);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t ev[0x100];
    alignas(16) uint8_t owner[0x40];
    alignas(16) uint8_t pblk[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    sc.add(owner, sizeof owner);
    sc.add(pblk, sizeof pblk);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, pblk, sizeof pblk);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(ev, 0, (i & 1) ? vtEvA.slot : vtEvB.slot);
        lab::putp(owner, 0, vtOwner.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(self, 4, obj);
        g_allPass = (i % 5) == 0;
        // [ev+8] bit 8, [ev+0x20] (0 / bit 2 / other / random), [ev+0x28], [ev+0x62] (owner pointer or 0), [ev+0x6A] (pblk or 0)
        if (c.rng.below(3) == 0) lab::put32(ev, 8, lab::get32(ev, 8) | 0x100u); else lab::put32(ev, 8, lab::get32(ev, 8) & ~0x100u);
        switch (c.rng.below(4)) {
            case 0: lab::put32(ev, 0x20, 0); break;
            case 1: lab::put32(ev, 0x20, 4u | (c.rng.u32() & 0xF0u)); break;
            case 2: lab::put32(ev, 0x20, 1u << c.rng.below(3)); break;
            default: break;
        }
        if (c.rng.below(2)) lab::put32(ev, 0x28, 0);
        if (c.rng.below(3) == 0) lab::put32(ev, 0x62, 0); else lab::putp(ev, 0x62, owner);
        if (c.rng.below(4) == 0) lab::put32(ev, 0x6A, 0); else lab::putp(ev, 0x6A, pblk);
        if (c.rng.below(4) == 0) lab::put32(pblk, 0x3F, 0);
        if (c.rng.below(2)) lab::put32(pblk, 0x2B, lab::get32(pblk, 0x2B) | 0x800u); else lab::put32(pblk, 0x2B, lab::get32(pblk, 0x2B) & ~0x800u);
        if (c.rng.below(2)) lab::put32(pblk, 0x43, 1);
        void* const a1 = c.rng.below(3) == 0 ? nullptr : (void*)owner;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, ev); }, [&] { return h2::impl::ZEngineDataBase_DeleteEvent(self, nullptr, a1, ev); });
    }
}
