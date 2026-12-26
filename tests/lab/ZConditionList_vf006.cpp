// Differential test: ZConditionList_vf006 (0x0046F320) against the original code. Lab v2: every direct call is mocked (callmock.h), the stream (arg 1) is a mock object whose vtable has
// slot 6 (+0x18, two stack args):
//  * 0x0042BDE0 (operator>>(int*)), 0x0042BE20 (bool*), 0x0042BEA0 (float*): thiscall, 1 stack arg (a pointer), RANDOM EAX (the real ones return their receiver, so the next receiver comes from
//    the previous result and the chain is checked through the log). Like the real callees they WRITE through the pointer: 4 / 1 / 12 scripted bytes. A pointer on the stack (the original's
//    reused argument slot) is logged by marker + value written instead of its address; the write to this+0x56 is a small signed count (-2..4) so the loop runs 0..4 times;
//  * 0x005DE5E0 (list object constructor, ECX = the stack object, arg = size): logs the size and a HASH of the initialised fields, then fills all 0x18 bytes (R2);
//  * 0x0046D5D0 (consume, arg = &tmp): logs `this` and a hash of the whole object, then changes a dword of it; 0x00444F50 (base reader): logs its argument;
//  * 0x005DE610 (the temporary's destructor): NAKED mock that sometimes returns its ENTRY EAX unchanged (the real one leaves the upper EAX bits alone on its plain paths); the original's
//    `mov al,1` keeps them, so the full EAX tests the preload (last [this+0x56] load, or the last chain result when the loop is skipped).
// this+0x5A points at a block of 16-byte entries (the loop's int reads write into it). The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_vf006.cpp"

namespace {
const uint8_t* g_cnt;                                                  // &this[0x56]: the count the loop reads back
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t fnv(const uint8_t* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u;
    return h;
}
void logPtr(const void* p, uint32_t v) {                               // stack pointers by marker + value, the others by address
    if (onStack(p)) { lab::g_env.log.push_back(0x57AC0000u); lab::g_env.log.push_back(v); }
    else lab::g_env.log.push_back(lab::u32Of(p));
}
uint32_t __fastcall M42BDE0(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BDE0, self);
    uint32_t v = lab::ret32();
    if (p == g_cnt) v = static_cast<uint32_t>(static_cast<int32_t>(v % 7u) - 2);
    logPtr(p, v);
    memcpy(p, &v, 4);
    return lab::ret32();
}
uint32_t __fastcall M42BE20(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BE20, self);
    const uint32_t v = lab::ret32();
    logPtr(p, v & 0xFF);
    *p = static_cast<uint8_t>(v);
    return lab::ret32();
}
uint32_t __fastcall M42BEA0(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BEA0, self);
    logPtr(p, 0);
    for (int k = 0; k < 12; k += 4) { const uint32_t v = lab::ret32(); memcpy(p + k, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall M5DE5E0(void* obj, void*, uint32_t size) {
    lab::rec(0x005DE5E0, nullptr, size);
    uint8_t init[0x11];
    memcpy(init, obj, 0x10);
    init[0x10] = static_cast<const uint8_t*>(obj)[0x14];
    lab::g_env.log.push_back(fnv(init, 0x11));
    for (size_t k = 0; k < 0x18; k += 4) lab::put32(obj, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M46D5D0(void* self, void*, uint8_t* obj) {
    lab::rec(0x0046D5D0, self);
    lab::g_env.log.push_back(fnv(obj, 0x18));
    lab::put32(obj, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5DE610(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005DE610, nullptr);
    lab::g_env.log.push_back(fnv(static_cast<const uint8_t*>(ecxv), 0x18));
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                           // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (r >> 8 & 0xFFu);        // only AL written (mov al,[ecx+0x14])
    return lab::ret32();
}
__declspec(naked) void M5DE610() {                                      // __thiscall, no stack arguments, RET 0: H5DE610(ecx, eax)
    __asm {
        push eax
        push ecx
        call H5DE610
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0046F320, 354, ZConditionList_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046F320;
    lab::CallMocks cm;
    cm.mock(0x00444F50, (void*)&lab::MockU32<0x00444F50, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BEA0, (void*)&M42BEA0);
    cm.mock(0x005DE5E0, (void*)&M5DE5E0);
    cm.mock(0x0046D5D0, (void*)&M46D5D0);
    cm.mock(0x005DE610, (void*)&M5DE610);
    cm.sites({0x0046F343, 0x0046F34F, 0x0046F362, 0x0046F38F, 0x0046F3AC, 0x0046F3C3, 0x0046F3CA, 0x0046F3D1, 0x0046F3D8, 0x0046F3EB, 0x0046F3F2, 0x0046F3F9,
              0x0046F408, 0x0046F40F, 0x0046F41E, 0x0046F425, 0x0046F43B, 0x0046F44A, 0x0046F466});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t arr[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(arr, sizeof arr);
    g_cnt = self + 0x56;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(stream, 0, vt.slot);
        lab::putp(self, 0x5A, arr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZConditionList_vf006(self, nullptr, stream); });
    }
}
