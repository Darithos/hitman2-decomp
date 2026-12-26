// Differential test: ZItemTemplate_vf110 (0x00472B90) against the original code. All nine direct calls are mocked (tests/lab/callmock.h):
//   0x0043F860 __thiscall(this, ar)                RET 4        0x005C0460 / 0x005C0240 (a jmp thunk to it) __thiscall(ar, ptr, 1)   RET 8
//   0x005BF8E0 __thiscall(ar) -> AL compared with 0x0B           0x005BF900 __thiscall(ar) -> its EAX is the function's EAX
// EAX (full 32 bits) must be the result of the last call 0x005BF900; the call log carries the order, ECX and every argument (this+0x5C..0x78).
// 0x005BF900 is a naked pass-through mock that, like the real callee, about half the time returns WITHOUT writing EAX but its low byte (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
// otherwise a full random EAX. The entry EAX of that call is the full result of 0x005C0240 (this+0x78) when 0x005BF8E0's AL was 0x0B, else the full result of 0x005BF8E0 (random
// upper bytes in the mock), so the full-EAX compare proves the reimplementation preloads the right one on both paths.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

// 0x005BF8E0: only AL matters to the caller. Mix: AL == 0x0B with junk above, AL != 0x0B with 0x0B in byte 1 (a wider compare would be fooled), exact 0x0B, random.
static uint32_t __fastcall ZItemTemplate_vf110_M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t a = lab::ret32();
    const uint32_t b = lab::ret32();
    switch (a & 3) {
        case 0: return (b & 0xFFFFFF00u) | 0x0Bu;
        case 1: return (b & 0xFFFFFF00u) | (((b & 0xFFu) == 0x0Bu) ? 0x0Cu : (b & 0xFFu));
        case 2: return 0x0Bu;
        default: return (b & 0xFFFF0000u) | 0x0B00u | (((b & 0xFFu) == 0x0Bu) ? 0x0Au : (b & 0xFFu));
    }
}

LAB_TEST(0x00472B90, 115, ZItemTemplate_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472B90;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, uint32_t>::fn);
    cm.mock(0x005C0460, (void*)&lab::MockU32<0x005C0460, uint32_t, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&lab::MockU32<0x005C0240, uint32_t, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&ZItemTemplate_vf110_M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00472B99, 0x00472BA6, 0x00472BB3, 0x00472BC0, 0x00472BCD, 0x00472BDA, 0x00472BE1, 0x00472BF2, 0x00472BF9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], ar[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::ZItemTemplate_vf110(self, nullptr, ar); });
    }
}
