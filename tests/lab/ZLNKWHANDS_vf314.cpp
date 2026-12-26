// Differential test: ZLNKWHANDS_vf314 (0x00481100) against the original code, with mock vtables for this and the object vf309 returns.
// EAX is compared in full. The original calls vf171 with EAX = the object vf309 returned (r), and real vf171 methods can return without writing EAX completely
// (0x00486160 is `xor al,al ; ret 4`). The slot-171 mock is therefore a naked pass-through that sees the entry EAX and, per call, either returns it unchanged (no write),
// writes only AL, or writes a full scripted EAX; so the full-EAX compare also checks that the reimplementation enters vf171 with EAX = r (preload thunk).
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf314.cpp"

namespace {
uint32_t __cdecl H171(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(171, self, a[0], a[1]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);     // writes AL only
    return lab::ret32();                                                     // full write
}
__declspec(naked) void M171() {              // __thiscall, two stack arguments (RET 8): calls H171(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H171
        add  esp, 12
        ret  8
    }
}
} // namespace

LAB_TEST(0x00481100, 32, ZLNKWHANDS_vf314) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX = 0 when vf309 returns null, else the (full) EAX after the vf171 call
    const Fn original = (Fn)0x00481100;
    lab::MockVT vtThis, vtObj;
    vtThis.set(309, (void*)&lab::MockPtr<309>::fn);
    vtObj.set(171, (void*)&M171);
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    lab::g_retPtrs = {nullptr, obj};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKWHANDS_vf314(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
