// Differential test: ZMaterialDesc_vf110 (0x00445820) against the original code. The direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __thiscall(this, stream), RET 4 (bare stub in the game): logs this and the stream, random EAX (ignored)
//   0x005C0240 / 0x005C0150 / 0x005C0460   __thiscall on the stream (stream, dest*, count), RET 8: log the stream, the DEST POINTER (the objects are shared by the original and our
//               version, so the pointers are comparable: they show which field each call targets, in which order and with which of the three read routines), and the count; write `count`
//               scripted dwords through the pointer; return a random EAX (ignored)
//   0x005BF8E0  __thiscall on the stream, no stack args: random full EAX whose AL is 8 about half of the time (the `cmp al,8` branch; AL=9, AL=0 and AL=8 with non-zero upper bits are driven too)
//   0x005BF900  __thiscall on the stream, no stack args: logs the stream; also re-points the dword at this+0x8 (the object pointer the original RE-READS after all the calls) most of the time
//   0x005BBFA0  __thiscall (ECX = the object pointer read from this+0x8) (flagsSet, flagsClear), RET 8: logs ECX and both arguments, returns a random FULL EAX; the original returns it
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMaterialDesc_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M47E340(void* self, void*, void* stream) {
    lab::rec(0x0047E340, self, stream);
    return lab::ret32();
}
template <uint32_t ADDR> uint32_t __fastcall MRead(void* stream, void*, uint32_t* dest, uint32_t count) {
    lab::rec(ADDR, stream, dest, count);
    for (uint32_t i = 0; i < count && i < 32; ++i) dest[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    switch (lab::ret32() & 7) {
        case 0: case 1: return (r & 0xFFFFFF00u) | 8u;                      // AL == 8, upper bits random
        case 2: return 8u;                                                  // exactly 8
        case 3: return r & 0xFFFFFF00u;                                     // AL == 0, upper bits non-zero
        case 4: return (r & 0xFFFFFF00u) | 9u;
        case 5: return (r & 0xFFFFFF00u) | 0xFFu;
        case 6: return (r & 0xFFFFFF00u) | 3u;
        default: return r;                                                  // fully random
    }
}
uint32_t __fastcall M5BF900(void* stream, void*) {
    lab::rec(0x005BF900, stream);
    const uint32_t k = lab::ret32();
    if (k & 3) lab::put32(g_self, 0x8, lab::ret32());                       // another object pointer (never dereferenced)
    return lab::ret32();
}
uint32_t __fastcall M5BBFA0(void* objp, void*, uint32_t setBits, uint32_t clearBits) {
    lab::rec(0x005BBFA0, objp, setBits, clearBits);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445820, 185, ZMaterialDesc_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                        // RET 4
    const Fn original = (Fn)0x00445820;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C0240, (void*)&MRead<0x005C0240>);
    cm.mock(0x005C0150, (void*)&MRead<0x005C0150>);
    cm.mock(0x005C0460, (void*)&MRead<0x005C0460>);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.mock(0x005BBFA0, (void*)&M5BBFA0);
    cm.sites({0x00445829, 0x00445836, 0x00445843, 0x00445850, 0x0044585D, 0x0044586A, 0x00445877, 0x00445884, 0x00445891, 0x00445898,
              0x004458A9, 0x004458B6, 0x004458BD, 0x004458CF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x60];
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
        g_self = static_cast<uint8_t*>(obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZMaterialDesc_vf110(obj, nullptr, st); });
    }
}
