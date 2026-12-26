// Differential test: ZCameraOverlay_vf110 (0x004480E0) against the original code. Lab v2: all ten direct calls are mocked (tests/lab/callmock.h):
//   0x00438BA0  __thiscall(this, stream), RET 4, result dead              0x005BF900  __thiscall(stream), no stack args, result dead
//   0x005C0260  __thiscall on the stream (dest, count): writes `count` BYTES (scripted)
//   0x005C0150  __thiscall on the stream (dest, count): writes `count` dwords of scripted floats (incl. signalling NaN, denormals, infinities, zeros)
//   0x005C0460 / 0x005C0240 (the `jmp 0x005C0460` stub)  (dest, count): write `count` scripted ints, each 0 about a third of the time (so both `0 -> 1` fixes are driven)
// Every mock logs the stream (ECX), dest pointer and count, and returns a random full EAX (dead in the original: it must not leak into the return value).
// The function's EAX is the dword at +0x8C as read; the four floats at +0x90..+0x9C are multiplied by the float at 0x00640838 and compared bit for bit (post-state of the object).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCameraOverlay_vf110.cpp"

namespace {
uint32_t __fastcall ZCameraOverlay_vf110_M5C0260(void* self, void*, uint8_t* dest, uint32_t count) {
    lab::rec(0x005C0260, self, dest, count);
    for (uint32_t k = 0; k < count; ++k) dest[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZCameraOverlay_vf110_M5C0150(void* self, void*, uint8_t* dest, uint32_t count) {
    lab::rec(0x005C0150, self, dest, count);
    for (uint32_t k = 0; k < count; ++k) lab::put32(dest, 4u * k, lab::specialF32(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall ZCameraOverlay_vf110_M5C0460(void* self, void*, uint8_t* dest, uint32_t count) {
    lab::rec(0x005C0460, self, dest, count);
    for (uint32_t k = 0; k < count; ++k) {
        const uint32_t r = lab::ret32();
        lab::put32(dest, 4u * k, (r % 3u) == 0 ? 0u : lab::ret32());
    }
    return lab::ret32();
}
uint32_t __fastcall ZCameraOverlay_vf110_M5C0240(void* self, void*, uint8_t* dest, uint32_t count) {      // the jmp stub: same job, logged under its own address
    lab::rec(0x005C0240, self, dest, count);
    for (uint32_t k = 0; k < count; ++k) {
        const uint32_t r = lab::ret32();
        lab::put32(dest, 4u * k, (r % 3u) == 0 ? 0u : lab::ret32());
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004480E0, 255, ZCameraOverlay_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                   // RET 4; EAX = this->+0x8C as read
    const Fn original = (Fn)0x004480E0;
    lab::CallMocks cm;
    cm.mock(0x00438BA0, (void*)&lab::MockU32<0x00438BA0, uint32_t>::fn);
    cm.mock(0x005C0260, (void*)&ZCameraOverlay_vf110_M5C0260);
    cm.mock(0x005C0150, (void*)&ZCameraOverlay_vf110_M5C0150);
    cm.mock(0x005C0460, (void*)&ZCameraOverlay_vf110_M5C0460);
    cm.mock(0x005C0240, (void*)&ZCameraOverlay_vf110_M5C0240);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.sites({0x004480EB, 0x004480FB, 0x0044810B, 0x0044811B, 0x0044812B, 0x0044813B, 0x0044814B, 0x0044815B, 0x0044816B, 0x00448172});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, stream, sizeof stream);
        // fields the code tests: +0x88 / +0x8C are normally rewritten by the 0x005C0460 mock (0 a third of the time), but keep them 0 before the call too in some cases
        if ((i % 5) == 0) { lab::put32(obj, 0x88, 0); lab::put32(obj, 0x8C, 0); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); },
                  [&] { return h2::impl::ZCameraOverlay_vf110(obj, nullptr, stream); });
    }
}
