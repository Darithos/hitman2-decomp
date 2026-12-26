// Differential test: ZBloodSplatters_vf110 (0x0044C130) against the original code. Lab v2: the five direct calls are mocked (tests/lab/callmock.h):
//   0x0047E340  __stdcall(stream), a bare `ret 4` in the exe; the mock logs its argument
//   0x005C0150  __thiscall on the stream, RET 8, args (dest, count); the mock writes a scripted dword into dest (this+0x28 / this+0x2C) and, a quarter of the time, REWRITES the count
//               (+0x1C) and buffer pointer (+0x4C) fields of the object under test, so the test shows that the original (and mine) read them AFTER the two 0x005C0150 calls
//   0x005C0240  (a `jmp 0x005C0460` stub) __thiscall on the stream, RET 8, args (dest = the dword at +0x4C, count = the dword at +0x1C); the mock writes min(count,6) scripted dwords into
//               dest and returns a random full EAX (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing all of EAX (first record byte 0xFF:
//               EAX = (entry EAX & 0xFFFFFF00) | 0xFF; other early exits: only AL), otherwise a full random EAX. The full EAX is compared; the partial cases are only right if the entry
//               EAX was the 0x005C0240 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSplatters_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_buf[2] = {nullptr, nullptr};

uint32_t __stdcall M47E340(uint32_t a) {
    lab::rec(0x0047E340, nullptr, a);
    return lab::ret32();
}
uint32_t __fastcall M5C0150(void* st, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0150, st, dest, count);
    lab::put32(dest, 0, lab::ret32());
    if (g_self && (lab::ret32() & 3) == 0) {
        lab::put32(g_self, 0x1C, lab::ret32() % 7);
        lab::putp(g_self, 0x4C, g_buf[lab::ret32() & 1]);
    }
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* st, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, st, dest, count);
    for (uint32_t i = 0; i < count && i < 6; ++i) lab::put32(dest, i * 4, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    switch (lab::ret32() & 3) {
        case 0: return (eaxIn & 0xFFFFFF00u) | 0xFFu;                                   // first record byte 0xFF: only AL written
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // another early exit: only AL written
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

LAB_TEST(0x0044C130, 67, ZBloodSplatters_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044C130;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0044C139, 0x0044C146, 0x0044C153, 0x0044C162, 0x0044C169});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t buf0[0x20];
    alignas(16) uint8_t buf1[0x20];
    g_self = self;
    g_buf[0] = buf0;
    g_buf[1] = buf1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(buf0, sizeof buf0);
    sc.add(buf1, sizeof buf1);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, buf0, sizeof buf0);
        lab::fill(c.rng, buf1, sizeof buf1);
        lab::put32(self, 0x1C, (c.rng.u32() & 15) == 0 ? 0x12345678u : c.rng.below(7));   // the count of the 0x005C0240 call (the mock caps what it writes)
        lab::putp(self, 0x4C, g_buf[c.rng.u32() & 1]);                                     // the destination of the 0x005C0240 call
        void* const st = (c.rng.u32() & 3) ? (void*)stream : (void*)(uintptr_t)c.rng.u32();   // the stream is only passed on, never dereferenced by the mocks
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZBloodSplatters_vf110(self, nullptr, st); });
    }
    g_self = nullptr;
}
