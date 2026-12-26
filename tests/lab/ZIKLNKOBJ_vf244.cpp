// Differential test: ZIKLNKOBJ_vf244 (0x00470990) against the original code. p = [this+0x1f5]; if [p] == 0 the original calls virtual slot 247 (0x3DC) with EAX = p, re-reads
// [this+0x1f5] into ECX and tail jumps to 0x004722A0 (EAX = p, or the vcall result). Both the slot-247 target and 0x004722A0 can return WITHOUT writing EAX (real code:
// 0x00470830 returns at once when [this+0x1f1] is 0; 0x004722A0 does `pop esi; ret`), so both lab mocks are naked stubs that sometimes return their entry EAX unchanged.
// The slot-247 mock also sometimes REPLACES the pointer at this+0x1f5 (a second block), which shows that the pointer is re-read after the vcall.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf244.cpp"

namespace {
uint8_t* g_alt = nullptr;                          // the replacement pointer block
uint32_t __cdecl HSlot247(uint32_t selfv, uint32_t eaxIn) {
    void* self = reinterpret_cast<void*>(static_cast<uintptr_t>(selfv));
    lab::rec(247, self);
    const uint32_t r = lab::ret32();
    if (r & 2) lab::putp(self, 0x1F5, g_alt);      // the pointer field changes under the call
    if (r & 1) return eaxIn;                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MSlot247() { __asm { push eax
                                            push ecx
                                            call HSlot247
                                            add  esp, 8
                                            ret } }
uint32_t __cdecl H4722A0(uint32_t ecxv, uint32_t eaxIn) {
    lab::rec(0x004722A0, reinterpret_cast<void*>(static_cast<uintptr_t>(ecxv)));
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // `pop esi; ret`: EAX untouched
    return lab::ret32();
}
__declspec(naked) void M4722A0() { __asm { push eax
                                           push ecx
                                           call H4722A0
                                           add  esp, 8
                                           ret } }
} // namespace

LAB_TEST(0x00470990, 36, ZIKLNKOBJ_vf244) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00470990;
    lab::MockVT vt;
    vt.set(247, (void*)&MSlot247);
    lab::CallMocks cm;
    cm.mock(0x004722A0, (void*)&M4722A0);
    cm.sites({0x004709AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t p1[0x20];
    alignas(16) uint8_t p2[0x20];
    g_alt = p2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p1, sizeof p1);
    sc.add(p2, sizeof p2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p1, sizeof p1);
        lab::fill(c.rng, p2, sizeof p2);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x1F5, p1);
        if (c.rng.coin()) lab::put32(p1, 0, 0);                    // [p] == 0: the vcall happens; otherwise (random non-zero dword) it does not
        else if (lab::get32(p1, 0) == 0) lab::put32(p1, 0, 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf244(self, nullptr); });
    }
}
