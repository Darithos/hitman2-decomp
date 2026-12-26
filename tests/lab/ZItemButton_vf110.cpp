// Differential test: ZItemButton_vf110 (0x004781E0) against the original code. Lab v2: all four direct calls are mocked, all __thiscall:
//   0x00473580 (this, ar)  RET 4      0x005C0240 (ar; this+0x82, 1)  RET 8      0x005C0250 (ar; this+0x86, 1)  RET 8      0x005BF900 (ar)  plain RET
// The original returns the result of the LAST call (0x005BF900) in EAX (compared in full). The mocks of 0x005C0240 / 0x005C0250 also write through the field pointer
// they receive (4 resp. 2 bytes), so the post-state shows that each call got the right field address.
// 0x005BF900 is a naked pass-through mock that, like the real callee, about half the time returns WITHOUT writing EAX but its low byte (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
// otherwise a full random EAX: the entry EAX of that call is the full result of 0x005C0250 (random 32 bits), so the full-EAX compare proves the reimplementation preloads it.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemButton_vf110.cpp"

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
uint32_t __fastcall Mock5C0240(void* ar, void*, uint32_t p, uint32_t one) {
    lab::rec(0x005C0240, ar, p, one);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());              // a dword field (like the real stream read)
    return lab::ret32();
}
uint32_t __fastcall Mock5C0250(void* ar, void*, uint32_t p, uint32_t one) {
    lab::rec(0x005C0250, ar, p, one);
    const uint32_t v = lab::ret32();
    memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), &v, 2);                            // a word field
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004781E0, 58, ZItemButton_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004781E0;
    lab::CallMocks cm;
    cm.mock(0x00473580, (void*)&lab::MockU32<0x00473580, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&Mock5C0240);
    cm.mock(0x005C0250, (void*)&Mock5C0250);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004781E9, 0x004781F9, 0x00478209, 0x00478210});                       // the four calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0], ar[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::ZItemButton_vf110(self, nullptr, ar); });
    }
}
