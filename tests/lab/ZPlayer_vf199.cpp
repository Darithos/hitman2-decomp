// Differential test: ZPlayer_vf199 (0x0045C2F0) against the original code, with mock vtables for this and the objects vf386 returns.
// EAX is compared in full. The original calls vf7 with EAX = the object vf386 returned (o), and the real common slot-7 method (0x0043BC70) has early exits that never write EAX.
// The slot-7 mock is therefore a naked pass-through that sees the entry EAX and, per call, either returns it unchanged (no write), writes only AL, or writes a full scripted EAX;
// so the compare also checks that the reimplementation enters vf7 with EAX = o (preload thunk).
#include "lab.h"
#include "../../src/player/ZPlayer_vf199.cpp"

namespace {
uint32_t __cdecl H7(void* self, uint32_t eaxIn) {
    lab::rec(7, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);     // writes AL only
    return lab::ret32();                                                     // full write
}
__declspec(naked) void M7() {                // __thiscall, no stack arguments (plain RET): calls H7(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H7
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0045C2F0, 34, ZPlayer_vf199) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = arg2 (flags bit 0x1000 clear) / the full EAX after the vf7 call
    const Fn original = (Fn)0x0045C2F0;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(386, (void*)&lab::MockPtr<386, uint32_t>::fn);
    vtObj.set(7, (void*)&M7);
    alignas(16) uint8_t self[0xA00], o1[0x40], o2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    lab::g_retPtrs = {o1, o2};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(o1, 0, vtObj.slot);
        lab::putp(o2, 0, vtObj.slot);
        const uint32_t a = c.rng.u32(), flags = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, flags); }, [&] { return h2::impl::ZPlayer_vf199(self, nullptr, a, flags); });
    }
    lab::g_retPtrs.clear();
}
