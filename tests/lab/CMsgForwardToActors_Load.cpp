// Differential test: CMsgForwardToActors_Load (0x00488880, __thiscall, one stack argument = the stream, RET 4). Direct callees 0x0042BDA0 (ushort read into the pointer, RET 4) and 0x0042BDE0 (dword read
// into the pointer, RET 4), both mocked: they write scripted bytes through the pointer (so the post-state shows the right addresses), the FOURTH call gets the address of the function's own stack slot
// (the original passes [esp+0xc]; ours a local): the mock logs a marker instead of that address and writes 0 about half of the time. Slot 144 of the list object [[sys+0x98]+0xAD8] is a NAKED pass-through
// (entry EAX = the vtable pointer logged). EAX is compared in full: AL = 1 with the upper 24 bits of the slot result (or 0 when the flag is 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CMsgForwardToActors_Load.cpp"

namespace {
uint32_t ldr_lo = 0, ldr_hi = 0;
uint32_t __fastcall ldr_M_A0(void* self, void*, uint32_t p) {
    lab::rec(0x0042BDA0, self, p);
    const uint16_t v = static_cast<uint16_t>(lab::ret32());
    memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), &v, 2);
    return lab::ret32();
}
uint32_t __fastcall ldr_M_E0(void* self, void*, uint32_t p) {
    const bool inSelf = p >= ldr_lo && p < ldr_hi;
    lab::rec(0x0042BDE0, self, inSelf ? p : 0xFEEDF00Du);
    const uint32_t r = lab::ret32();
    const uint32_t v = inSelf ? lab::ret32() : ((r & 1) ? 0u : lab::ret32() | 1u);
    memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), &v, 4);
    return lab::ret32();
}
uint32_t __cdecl ldr_H144(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(144, ecxIn, a, b, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void ldr_M144() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call ldr_H144
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00488880, 113, CMsgForwardToActors_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00488880;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&ldr_M_A0);
    cm.mock(0x0042BDE0, (void*)&ldr_M_E0);
    cm.sites({0x00488897, 0x004888A2, 0x004888AD, 0x004888B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t list[0x40];
    ldr_lo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    ldr_hi = ldr_lo + sizeof self;
    lab::MockVT vt;
    vt.set(144, (void*)&ldr_M144);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(list, 0, vt.slot);
        lab::putp(sys.engine, 0xAD8, list);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMsgForwardToActors_Load(self, nullptr, stream); });
    }
}
