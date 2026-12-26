// Differential test: ZTTFONT_vf110 (0x004C3B70) against the original code. Lab v2: all five direct callees are mocked (tests/lab/callmock.h):
//   0x004C05F0  __thiscall(this, stream) RET 4 (ZFONT_vf110): result ignored
//   0x005BFA50  __thiscall(stream), no stack args, plain RET: result ignored
//   0x005C0240  __thiscall(stream, uint32_t* dst, 1) RET 8 (`jmp 0x005C0460`): logs ECX, the dword dst refers to BEFORE the read (the original's dst is its own argument slot, which
//               holds the stream pointer; the address differs between the two runs so it is not logged) and n; writes a scripted int through dst about 3/4 of the time, so the value
//               passed to 0x004C3BB0 is sometimes the initial dword (the stream pointer)
//   0x004C3BB0  __thiscall(this, int value) RET 4: logs this + the value, returns a full random EAX = the EAX the original carries into 0x005BF900
//   0x005BF900  naked __thiscall(stream) plain RET: like the real callee, about half of the time it returns WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the
//               `mov al,[edx]` early exit), else a full random EAX; the full 32-bit EAX is compared (a missing preload thunk in the reimplementation fails)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTTFONT_vf110.cpp"

namespace {
uint32_t __fastcall MockZTTFONT_5C0240(void* stream, void*, uint32_t* dst, uint32_t n) {
    lab::rec(0x005C0240, stream, lab::get32(dst, 0), n);
    if (lab::ret32() % 4 != 0) lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl HZTTFONT_5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void MockZTTFONT_5BF900() {          // __thiscall, no stack arguments, RET 0; calls HZTTFONT_5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call HZTTFONT_5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004C3B70, 59, ZTTFONT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3B70;
    lab::CallMocks cm;
    cm.mock(0x004C05F0, (void*)&lab::MockU32<0x004C05F0, uint32_t>::fn);
    cm.mock(0x005BFA50, (void*)&lab::MockU32<0x005BFA50>::fn);
    cm.mock(0x005C0240, (void*)&MockZTTFONT_5C0240);
    cm.mock(0x004C3BB0, (void*)&lab::MockU32<0x004C3BB0, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&MockZTTFONT_5BF900);
    cm.sites({0x004C3B79, 0x004C3B80, 0x004C3B8E, 0x004C3B9A, 0x004C3BA1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t self[2][0xB0], stream[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::ZTTFONT_vf110(obj, nullptr, st); });
    }
}
