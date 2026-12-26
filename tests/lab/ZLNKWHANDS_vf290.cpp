// Differential test: ZLNKWHANDS_vf290 (0x00484300) against the original code, with a mock vtable for slot 289 (all seven arguments are logged).
// EAX is compared in full. The real vf289 (0x00484340) can return without writing EAX completely: on its early exit (`mov al,[this+0x40D]; test al,al; jne`) EAX =
// (EAX at its entry & 0xFFFFFF00) | AL, and the EAX at its entry is the vtable pointer (the original's `mov eax,[ecx]` before `call [eax+0x484]`). The slot-289 mock is a
// naked pass-through that does the same on about half of the calls (the other half returns a full scripted EAX), so the full-EAX compare also checks the entry EAX.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf290.cpp"

namespace {
uint32_t __cdecl H289(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(289, self, a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // early exit: only AL written
    return lab::ret32();
}
__declspec(naked) void M289() {              // __thiscall with 7 stack arguments (RET 0x1C): calls H289(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H289
        add  esp, 12
        ret  0x1C
    }
}
} // namespace

LAB_TEST(0x00484300, 57, ZLNKWHANDS_vf290) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00484300;
    lab::MockVT vt;
    vt.set(289, (void*)&M289);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a[6] = {c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32(), c.rng.u32()};
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4], a[5]); }, [&] { return h2::impl::ZLNKWHANDS_vf290(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5]); });
    }
}
