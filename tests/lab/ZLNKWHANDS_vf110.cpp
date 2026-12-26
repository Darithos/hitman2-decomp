// Differential test: ZLNKWHANDS_vf110 (0x00480730) against the original code. All six direct calls are mocked (tests/lab/callmock.h):
//   0x0046F810  __thiscall(this; stream), RET 4, result dead: the mock scribbles over +0x58 (the field the function stores to on the type-4 path)
//   0x005BF8E0  __thiscall(stream), no stack args: returns a full random EAX whose AL is the record type (3 about half of the time, then 4 about a quarter, 0xFF, random)
//   0x005C0460  __thiscall(stream; int* dest, count), RET 8: logs the initial dword of the local the original passes (junk = the ECX at entry = this), writes a scripted dword into it
//   0x005C06F0  __thiscall(stream; int* dest), RET 4: logs the initial dword of the stack ARGUMENT slot the original passes (= the stream pointer), writes a scripted dword into it and
//               returns a full random EAX (the entry EAX of the final 0x005BF900 call on that path)
//   0x005BF900  __thiscall(stream), no stack args: a naked pass-through that, like the real routine, sometimes returns WITHOUT a full write: AL = 0xFF with the high bytes of the entry
//               EAX (first record byte 0xFF), or AL replaced, or a full random EAX. The partial cases are only right if the reimplementation preloads EAX (= the second 0x005BF8E0
//               result, or the 0x005C06F0 result on the type-4 path) like the original: the FULL EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M46F810(void* self, void*, uint32_t stream) {
    lab::rec(0x0046F810, self, stream);
    lab::put32(self, 0x58, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    uint32_t type;
    switch (r & 7) {
        case 0: case 1: case 2: case 3: type = 3; break;
        case 4: case 5: type = 4; break;
        case 6: type = 0xFF; break;
        default: type = (r >> 8) & 0xFF; break;
    }
    return (lab::ret32() & 0xFFFFFF00u) | type;
}
uint32_t __fastcall M5C0460(void* self, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0460, self, *dest, count);
    *dest = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M5C06F0(void* self, void*, uint32_t* dest) {
    lab::rec(0x005C06F0, self, *dest);
    *dest = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // another AL-only exit
    return lab::ret32();                                                               // a full write (table value)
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

LAB_TEST(0x00480730, 83, ZLNKWHANDS_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00480730;
    lab::CallMocks cm;
    cm.mock(0x0046F810, (void*)&M46F810);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C06F0, (void*)&M5C06F0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0048073A, 0x00480741, 0x00480753, 0x0048075A, 0x0048076A, 0x00480778});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLNKWHANDS_vf110(self, nullptr, stream); });
    }
}
