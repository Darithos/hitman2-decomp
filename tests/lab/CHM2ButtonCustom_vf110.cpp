// Differential test: CHM2ButtonCustom_vf110 (0x00534700) against the original code. Lab v2: all direct calls are mocked (tests/lab/callmock.h):
//   0x00534310  __thiscall(this, stream), RET 4, result ignored
//   0x005C0240  __thiscall(stream, dst, 1), RET 8 (a jmp thunk to 0x005C0460): writes a scripted dword into dst (this+0xC4..0xD4), random EAX; five call sites
//   0x005BF900  __thiscall(stream), RET 0: a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | AL):
//               the entry EAX is the result of the LAST 0x005C0240 call, so the full EAX of the function proves the pass-through.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2ButtonCustom_vf110.cpp"

namespace {
uint32_t __fastcall M534310(void* self, void*, void* stream) {
    lab::rec(0x00534310, self, stream);
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, void* dst, uint32_t n) {
    lab::rec(0x005C0240, stream, dst, n);
    lab::put32(dst, 0, lab::ret32());                                          // the real callee reads one value from the stream into dst
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);             // only AL written (first record byte 0xFF in the real code)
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

LAB_TEST(0x00534700, 106, CHM2ButtonCustom_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                          // RET 4
    const Fn original = (Fn)0x00534700;
    lab::CallMocks cm;
    cm.mock(0x00534310, (void*)&M534310);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00534709, 0x00534719, 0x00534729, 0x00534739, 0x00534749, 0x00534759, 0x00534760});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xE0];                                           // the class is 0xD8 bytes
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CHM2ButtonCustom_vf110(self, nullptr, stream); });
    }
}
