// Differential test: ZPianoWirePart_vf110 (0x00504FE0) against the original code. Lab v2: the direct calls 0x0047E340, 0x005BF8E0, 0x005C0460, 0x005BF900 are mocked.
// 0x005BF900 is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF) and otherwise returns a full random EAX:
// the entry EAX (the 0x005C0460 result when AL == 3, else the 0x005BF8E0 result, both with random upper bits) must be the right one, the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written, bits 8..31 are the entry EAX's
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

// 0x005BF8E0: __thiscall on the stream, no stack args. Only AL is compared with 3 (CMP AL,3): AL == 3 with random upper bits, AL != 3 with 3 in the upper
// bytes (must NOT take the branch), AL == 2 / 4 (neighbours), and plain random values.
static uint32_t __fastcall ZPianoWirePart_vf110_Mock5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    switch (lab::ret32() & 7u) {
    case 0: case 1: return (r & ~0xFFu) | 3u;
    case 2: return (r & ~0xFFFFu) | 0x0300u | ((r & 0xFFu) == 3u ? 0u : (r & 0xFFu));
    case 3: return (r & ~0xFFu) | 2u;
    case 4: return (r & ~0xFFu) | 4u;
    case 5: return r & ~0xFFu;
    default: return r;
    }
}

LAB_TEST(0x00504FE0, 50, ZPianoWirePart_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00504FE0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);          // `ret 4` stub, ECX = this at the call
    cm.mock(0x005BF8E0, (void*)&ZPianoWirePart_vf110_Mock5BF8E0);
    cm.mock(0x005C0460, (void*)&lab::MockU32<0x005C0460, void*, uint32_t>::fn); // __thiscall on the stream, 2 stack args (this+0x19, 1)
    cm.mock(0x005BF900, (void*)&M5BF900);                                        // __thiscall on the stream, no stack args; its EAX is the result (sometimes only AL written)
    cm.sites({0x00504FE9, 0x00504FF0, 0x00505001, 0x00505008});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZPianoWirePart_vf110(self, nullptr, arg); });
    }
}
