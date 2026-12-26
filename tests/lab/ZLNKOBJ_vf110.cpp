// Differential test: ZLNKOBJ_vf110 (0x0047C440) against the original code. Lab v2: the four direct calls are mocked (tests/lab/callmock.h).
//  * 0x005C05D0 (stream->ReadString(buf)) writes the WHOLE 512-byte region it is given with scripted bytes (the two buffers are on the stack; the vf180 mock logs their
//    contents by value, so a wrong pointer or a too-small local shows up as a different log or a stack smash);
//  * 0x005BF900 is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf110.cpp"

namespace {
uint32_t __fastcall M5C05D0(void* stream, void*, uint8_t* buf) {
    lab::rec(0x005C05D0, stream);
    memset(buf, static_cast<int>(lab::ret32() & 0xFF), 512);                    // the whole region (a trapped loop of 512 steps per call would make the traced runs crawl)
    lab::put32(buf, 0, lab::ret32());
    lab::put32(buf, 0x100, lab::ret32());
    lab::put32(buf, 0x1FC, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall Slot180(void* self, void*, const uint8_t* buf, void* out) {
    lab::rec(180, self, out);
    for (int k : {0, 0x80, 0x100, 0x180, 0x1FC}) lab::g_env.log.push_back(lab::get32(buf, k));      // samples across the whole 512-byte region
    return lab::ret32();
}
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

LAB_TEST(0x0047C440, 115, ZLNKOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0047C440;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005C05D0, (void*)&M5C05D0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0047C452, 0x0047C45E, 0x0047C46D, 0x0047C4A3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(180, (void*)&Slot180);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLNKOBJ_vf110(self, nullptr, stream); });
    }
}
