// Differential test: FUN_00428bc0 (0x00428BC0) against the original code. Global fixture: 0x006A8C58 (g_pSysMem, a POINTER, read once) -> a mock block with a MockVT; slot 53 (`call [eax+0xD4]`, plain
// RET, no stack argument) is a MockU32 with no arguments. operator_delete (0x004029D0, __cdecl, one argument) is mocked at the call site 0x00428BDC by a NAKED pass-through that sometimes
// returns the EAX it was entered with (the real one returns the EAX of the heap's slot 3, which writes only AL); the object's destructor (slot 0 of the object at this+0x2C, `push 1 ; call [edx]`,
// RET 4) is a NAKED mock of the same kind. The four combinations of (+0x30 null / set) x (+0x2C null / set) are driven; the full EAX, the call log and the cleared fields (+0x2C,+0x30,+0x34,+0x38)
// are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428bc0.cpp"

namespace {
uint32_t __cdecl HDel(uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x004029D0, nullptr, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                        // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MDelete() {                                  // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HDel
        add  esp, 8
        ret
    }
}
uint32_t __cdecl HDtor(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x00000000, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void MDtor() {                                    // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HDtor
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00428BC0, 64, FUN_00428bc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00428BC0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDelete);
    cm.sites({0x00428BDC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t sysmem[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vtSys, vtObj;
    vtSys.set(53, (void*)&lab::MockU32<53>::fn);
    vtObj.set(0, (void*)&MDtor);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysmem, sizeof sysmem);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(sysmem, 0, vtSys.slot);
        lab::putp(obj, 0, vtObj.slot);
        sc.globalPtr(0x006A8C58, sysmem, sizeof sysmem);
        if (c.rng.coin()) lab::put32(self, 0x30, 0);
        else if (c.rng.below(8) == 0) lab::put32(self, 0x30, 1);
        if (c.rng.coin()) lab::put32(self, 0x2c, 0); else lab::putp(self, 0x2c, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00428bc0(self, nullptr); });
    }
}
