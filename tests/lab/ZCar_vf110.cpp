// Differential test: ZCar_vf110 (0x00590150) against the original code. Lab v2: the four direct calls are mocked (tests/lab/callmock.h).
//  * 0x00595400 (base load, __thiscall RET 4) logs its arguments and scribbles over the object;
//  * 0x005C0460 and 0x005C0150 (stream->Read(dst, count), __thiscall RET 8) log this/dst/count and write one scripted dword to dst (so a wrong destination pointer shows in
//    the post-state) and return a full random EAX;
//  * 0x005BF900 (stream->SkipRecord(), no stack args) is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX passes through) or only writes
//    AL: it logs the EAX it is entered with (= the 0x005C0150 result in the original), and the full 32-bit EAX of the function is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZCar_vf110.cpp"

namespace {
uint32_t __fastcall M595400(void* self, void*, void* stream) {
    lab::rec(0x00595400, self, stream);
    lab::put32(self, 0xFF4, lab::ret32());
    lab::put32(self, 0xFF8, lab::ret32());
    lab::put32(self, 0x08, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* stream, void*, void* dst, uint32_t count) {
    lab::rec(0x005C0460, stream, dst, count);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0150(void* stream, void*, void* dst, uint32_t count) {
    lab::rec(0x005C0150, stream, dst, count);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX at all
        case 1: return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written
        case 2: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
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

LAB_TEST(0x00590150, 58, ZCar_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00590150;
    lab::CallMocks cm;
    cm.mock(0x00595400, (void*)&M595400);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00590159, 0x00590169, 0x00590179, 0x00590180});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1010];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCar_vf110(self, nullptr, stream); });
    }
}
