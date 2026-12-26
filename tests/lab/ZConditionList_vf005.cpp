// Differential test: ZConditionList_vf005 (0x0046F1B0) against the original code. Lab v2: every direct call is mocked (callmock.h), the stream (arg 1) is a mock object whose
// vtable has slot 3 (+0xC, one stack arg) and slot 4 (+0x10, two stack args):
//  * 0x0046D2A0 (fills the 0x18-byte list object on the stack, R2): logs `this` and a HASH of the initialised fields (vtable, +4/+8/+0xC, byte +0x14: stack addresses differ between the
//    original's frame and ours), then writes the whole 0x18 bytes (+0x10 included: the original reads it after the call);
//  * 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 (operator<<: int / bool / float*): thiscall, 1 stack arg, RANDOM EAX (the real ones return their receiver: the next call's receiver comes from the
//    previous result, so the chain is checked through the log);
//  * 0x005E5F20 (RET 4): copies *src into the caller's stack slot (ECX) exactly like the real one, logs src only (the slot is a stack address);
//  * 0x005DE610 (the temporary's destructor): a NAKED mock that sometimes returns its ENTRY EAX unchanged (the real one leaves the upper EAX bits alone on its plain paths): the original's
//    `mov al,1` keeps the callee's upper 24 bits, so the full EAX tests the preload (EAX = last [this+0x56] read) of the reimplementation;
//  * 0x00444EA0 (base writer) and the two stream slots log their (value) arguments.
// this+0x56 (entry count) takes -2..4 (loop skipped for <= 0, run 1..4 times), this+0x5A points at a block of 16-byte entries. The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_vf005.cpp"

namespace {
uint32_t fnv(const uint8_t* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u;
    return h;
}
uint32_t __fastcall M46D2A0(void* self, void*, uint8_t* obj) {
    lab::rec(0x0046D2A0, self);
    uint8_t init[0x11];
    memcpy(init, obj, 0x10);
    init[0x10] = obj[0x14];
    lab::g_env.log.push_back(fnv(init, 0x11));
    for (size_t k = 0; k < 0x18; k += 4) lab::put32(obj, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5E5F20(void* slot, void*, const uint8_t* src) {
    lab::rec(0x005E5F20, nullptr, src);
    memcpy(slot, src, 4);
    return reinterpret_cast<uint32_t>(slot);
}
uint32_t __cdecl H5DE610(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005DE610, nullptr);
    lab::g_env.log.push_back(fnv(static_cast<const uint8_t*>(ecxv), 0x18));
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (r >> 8 & 0xFFu);  // only AL written (mov al,[ecx+0x14])
    return lab::ret32();
}
__declspec(naked) void M5DE610() {                              // __thiscall, no stack arguments, RET 0: H5DE610(ecx, eax)
    __asm {
        push eax
        push ecx
        call H5DE610
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0046F1B0, 365, ZConditionList_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046F1B0;
    lab::CallMocks cm;
    cm.mock(0x00444EA0, (void*)&lab::MockU32<0x00444EA0, uint32_t>::fn);
    cm.mock(0x0046D2A0, (void*)&M46D2A0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x005E5F20, (void*)&M5E5F20);
    cm.mock(0x005DE610, (void*)&M5DE610);
    cm.sites({0x0046F1D3, 0x0046F208, 0x0046F23E, 0x0046F245, 0x0046F24C, 0x0046F253, 0x0046F267, 0x0046F274, 0x0046F27B, 0x0046F282, 0x0046F291, 0x0046F298,
              0x0046F2A7, 0x0046F2AE, 0x0046F2CA, 0x0046F2E5, 0x0046F301});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    vt.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t arr[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(stream, 0, vt.slot);
        lab::putp(self, 0x5A, arr);
        lab::put32(self, 0x56, static_cast<uint32_t>(static_cast<int32_t>(c.rng.below(7)) - 2));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZConditionList_vf005(self, nullptr, stream); });
    }
}
