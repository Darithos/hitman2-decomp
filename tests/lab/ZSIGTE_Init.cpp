// Differential test: ZSIGTE_Init (0x004A23C0, __thiscall, two stack arguments (unused a1, reader), RET 8; EAX = the result of the last virtual call) against the original code.
// Mocked at their sites: 0x005C1430 (x3) / 0x005C1330 (__thiscall on the reader, no args, EAX result), 0x005C1240 (same, float result in ST0), 0x004A2730 (this, no args), 0x004A26B0 (this, one
// argument, RET 4; its EAX is the entry EAX of the slot-115 call). Virtuals: this slot 33 (no args), [this+0x6E] slot 115 (+0x1CC, one argument) and slot 48 (+0xC0, one argument): naked pass-through
// mocks that log their ENTRY EAX (rb for 115, the vtable pointer for 48: the callee-EAX rule) and return it unchanged / with AL forced 0 / non-zero (so both sides of `test al,al` are driven).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSIGTE_Init.cpp"

namespace {
uint32_t __cdecl MV_body(uint32_t slot, uint32_t entryEax, void* self, uint32_t a) {
    lab::rec(slot, self, entryEax, a);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return entryEax;
        case 1: return (entryEax & 0xFFFFFF00u) | 0u;
        case 2: return (r & 0xFFFFFF00u) | (1u + ((r >> 8) % 255u));
        default: return (entryEax & 0xFFFFFF00u) | (1u + ((r >> 8) % 255u));
    }
}
__declspec(naked) void __fastcall MV115(void* /*self*/, void* /*edx*/, uint32_t /*a*/) { __asm { push dword ptr [esp + 4]
                                                                                            push ecx
                                                                                            push eax
                                                                                            push 115
                                                                                            call MV_body
                                                                                            add  esp, 16
                                                                                            ret  4 } }
__declspec(naked) void __fastcall MV48(void* /*self*/, void* /*edx*/, uint32_t /*a*/) { __asm { push dword ptr [esp + 4]
                                                                                           push ecx
                                                                                           push eax
                                                                                           push 48
                                                                                           call MV_body
                                                                                           add  esp, 16
                                                                                           ret  4 } }
}

LAB_TEST(0x004A23C0, 265, ZSIGTE_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004A23C0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.mock(0x004A2730, (void*)&lab::MockU32<0x004A2730>::fn);
    cm.mock(0x004A26B0, (void*)&lab::MockU32<0x004A26B0, uint32_t>::fn);
    cm.sites({0x004A23CB, 0x004A23D5, 0x004A23DE, 0x004A23E9, 0x004A23F6, 0x004A248A, 0x004A2498});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    alignas(16) uint8_t obj[0x10];
    alignas(16) uint8_t reader[0x10];
    lab::MockVT selfVt, objVt;
    selfVt.set(33, (void*)&lab::MockU32<33>::fn);
    objVt.set(115, (void*)&MV115);
    objVt.set(48, (void*)&MV48);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, reader, sizeof reader);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(obj, 0, objVt.slot);
        lab::putp(self, 0x6E, obj);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::ZSIGTE_Init(self, nullptr, a1, reader); });
    }
}
