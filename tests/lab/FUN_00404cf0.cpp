// Differential test: FUN_00404cf0 (0x00404CF0, 62 bytes, __thiscall(key), RET 4) against the original code. this+0xAC holds a mock vtable whose slot 27 (find,
// one argument, pops 4) logs ECX (must be this+0xAC) and the key and returns 0 (one time in three) or an entry block whose [+4] points at a random block;
// 0x005B3060 is mocked at its site 0x00404D0C (thiscall, no argument) and logs ECX (must be [entry+4]) and returns a random dword. g_pSysInterface is the
// sysif fixture; its slot 20 (two arguments, pops 8) logs ECX, the key, the dword its pointer argument points at (the key: the original passes its argument
// slot) and writes a random dword through that pointer, which the function returns. EAX compared in full.
// Size 62 checked against the exe bytes with capstone: `ret 4` at 0x00404D2B is the last instruction (ends at 0x00404D2E; padding after it).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00404cf0.cpp"

namespace {
alignas(16) uint8_t F404CF0_entry[0x10];
alignas(16) uint8_t F404CF0_val[0x10];
uint32_t __fastcall F404CF0_Find(void* self, void*, uint32_t key) {
    lab::rec(27, self, key);
    return (lab::ret32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)F404CF0_entry;
}
uint32_t __fastcall F404CF0_Get(void* self, void*) {
    lab::rec(0x005B3060, self);
    return lab::ret32();
}
uint32_t __fastcall F404CF0_Sys(void* self, void*, uint32_t key, uint32_t* p) {
    lab::rec(20, self, key, *p);
    *p = lab::ret32();
    return lab::ret32();
}
// ECX = this, one pushed argument (the key); the callee pops it.
__declspec(noinline) uint32_t F404CF0_Drive(void* fn, void* self, uint32_t key) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push key
        mov  ecx, self
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00404CF0, 62, FUN_00404cf0) {
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&F404CF0_Get);
    cm.sites({0x00404D0C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(27, (void*)&F404CF0_Find);
    lab::SysIf sys;
    sys.vt.set(20, (void*)&F404CF0_Sys);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(F404CF0_entry, sizeof F404CF0_entry);
    sc.add(F404CF0_val, sizeof F404CF0_val);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, F404CF0_entry, sizeof F404CF0_entry);
        lab::fill(c.rng, F404CF0_val, sizeof F404CF0_val);
        sys.fill(c.rng);
        lab::putp(self, 0xAC, vt.slot);
        lab::putp(F404CF0_entry, 4, F404CF0_val);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F404CF0_Drive((void*)0x00404CF0, self, key); },
                  [&] { return F404CF0_Drive((void*)&h2::impl::FUN_00404cf0, self, key); });
    }
}
