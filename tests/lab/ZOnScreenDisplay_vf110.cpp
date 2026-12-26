// Differential test: ZOnScreenDisplay_vf110 (0x005619F0) against the original code. Lab v2: every direct callee is mocked (tests/lab/callmock.h):
//  * 0x0047E340 (base load, `ret 4` stub): __thiscall(this, stream), logs both;
//  * 0x005C06F0 (stream->SkipValue(&ptr)): the original passes the address of its OWN ARGUMENT SLOT (initially = stream), ours the address of a local initialised the same way;
//    the mock logs the dword the pointer refers to BEFORE the call (so the initial value and the value left by the previous mock call are compared) and then overwrites it;
//  * 0x005C0240 (a `jmp 0x005C0460` stub) / 0x005C0460 (stream->ReadValues(dst, count)): log (stream, dst, count) and write `count` scripted dwords into dst, so the post-state
//    shows every destination offset and the 69-dword block;
//  * 0x005BF900 (stream->SkipRecord) is a NAKED mock that, like the real callee, sometimes returns WITHOUT writing all of EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF); it LOGS its
//    entry EAX (= the result of the 0x005C0460 call), so a missing/wrong EAX preload shows up in the call log and in the returned value. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf110.cpp"

namespace {
uint32_t __fastcall M5C06F0(void* self, void*, uint32_t* p) {
    lab::rec(0x005C06F0, self, *p);
    *p = lab::ret32();
    return lab::ret32();
}
template <uint32_t ID> uint32_t __fastcall MRead(void* self, void*, uint8_t* dst, uint32_t cnt) {
    lab::rec(ID, self, dst, cnt);
    uint32_t s = lab::ret32();
    for (uint32_t k = 0; k < cnt; ++k) {
        s = s * 1664525u + 1013904223u;
        lab::put32(dst, 4 * k, s);
    }
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);               // another AL-only path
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

LAB_TEST(0x005619F0, 256, ZOnScreenDisplay_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005619F0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005C06F0, (void*)&M5C06F0);
    cm.mock(0x005C0240, (void*)&MRead<0x005C0240>);
    cm.mock(0x005C0460, (void*)&MRead<0x005C0460>);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x005619FA, 0x00561A0B, 0x00561A1E, 0x00561A2E, 0x00561A3E, 0x00561A4E, 0x00561A5E, 0x00561A6E, 0x00561A7E, 0x00561A8E, 0x00561A9E, 0x00561AAE, 0x00561ABE, 0x00561ACE,
              0x00561ADE, 0x00561AE5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZOnScreenDisplay_vf110(self, nullptr, stream); });
    }
}
