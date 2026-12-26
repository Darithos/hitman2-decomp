// Differential test: ZLNKWHANDS_vf293 (0x004845E0) against the original code, with a mock vtable that logs the five arguments of slot 291.
// EAX is compared in full. The real vf291 (0x00481BA0) can return without writing EAX completely: on its early exit (`mov al,[this+0x40D]; test al,al; jne`) EAX =
// (EAX at its entry & 0xFFFFFF00) | AL, and the EAX at its entry is 0 in the original (`xor eax,eax` before `call [ebx+0x48C]`). The slot-291 mock is a naked
// pass-through that does the same on about half of the calls (the other half returns a full scripted EAX), so the full-EAX compare also checks the entry EAX.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf293.cpp"

namespace {
uint32_t __cdecl H291(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(291, self, a[0], a[1], a[2], a[3], a[4]);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // early exit: only AL written
    return lab::ret32();
}
__declspec(naked) void M291() {              // __thiscall with 5 stack arguments (RET 0x14): calls H291(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H291
        add  esp, 12
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x004845E0, 55, ZLNKWHANDS_vf293) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004845E0;
    lab::MockVT vt;
    vt.set(291, (void*)&M291);
    alignas(16) uint8_t self[0x420];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf293(self, nullptr); });
    }
}
