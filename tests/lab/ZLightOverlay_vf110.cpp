// Differential test: ZLightOverlay_vf110 (0x0047AEF0) against the original code. The direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __thiscall(this, stream), RET 4, a bare stub in the game: logs this and the stream, returns a random EAX (overwritten later in the original)
//   0x005C0150  __thiscall on the stream (stream, dest*, count), RET 8: logs the stream, the DEST POINTER (the objects are shared by the original and our version, so the pointers are
//               comparable: they show which field each of the three calls targets and in which order) and the count; writes `count` scripted dwords through the pointer; returns a
//               random EAX (ignored)
//   0x005BFDD0  __thiscall on the stream (stream, int), RET 4: logs both, returns a random EAX (ignored)
//   0x005C0240  the thunk of 0x005C0460, same convention as 0x005C0150: logs the stream, the dest pointer and the count (0x13), and writes ALL `count` dwords (19 = this+0x24..0x6F: the
//               post-state shows the exact count and destination); returns a random FULL EAX (what the original has in EAX at the 0x005BF900 call)
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C0240 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_vf110.cpp"

namespace {
uint32_t __fastcall M47E340(void* self, void*, void* stream) {
    lab::rec(0x0047E340, self, stream);
    return lab::ret32();
}
template <uint32_t ADDR> uint32_t __fastcall MRead(void* stream, void*, uint32_t* dest, uint32_t count) {
    lab::rec(ADDR, stream, dest, count);
    for (uint32_t i = 0; i < count && i < 32; ++i) dest[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5BFDD0(void* stream, void*, uint32_t n) {
    lab::rec(0x005BFDD0, stream, n);
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                      // record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {                                        // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0047AEF0, 87, ZLightOverlay_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                      // RET 4
    const Fn original = (Fn)0x0047AEF0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C0150, (void*)&MRead<0x005C0150>);
    cm.mock(0x005BFDD0, (void*)&M5BFDD0);
    cm.mock(0x005C0240, (void*)&MRead<0x005C0240>);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0047AEF9, 0x0047AF06, 0x0047AF13, 0x0047AF20, 0x0047AF29, 0x0047AF36, 0x0047AF3D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x90];                                    // this+0x24 + 19 dwords = 0x70 bytes
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZLightOverlay_vf110(obj, nullptr, st); });
    }
}
