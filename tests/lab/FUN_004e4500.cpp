// Differential test: FUN_004e4500 (0x004E4500, __thiscall(), plain RET, a 12000-byte stack frame via __chkstk 0x005A1750 which runs for real) against the original code. Callees mocked:
// 0x004E4960 (__thiscall, RET 4, receives the address of the stack buffer and writes the WHOLE 0x2EE0-byte region: R2), 0x004E52F0 / 0x004E5420 / 0x004E5490 / 0x004E4560 (__thiscall, no
// stack argument), 0x005BBFA0 (__thiscall, RET 8; its result is the function's EAX, full compare). The function stores the STACK address of its buffer into this+0x178: the stack
// addresses of the two runs differ, so inside each lambda the stored pointer is checked to lie inside the stack range just below the caller's frame and replaced by a sentinel
// (a mismatch there fails the compare); the 4E4960 mock logs only "pointer is within 0x400 above the mock's own frame".
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004e4500.cpp"

namespace {
uint32_t __fastcall T4500Fill(void* ecx, void*, void* buf) {
    int probe;
    const uint32_t d = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)) - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&probe));
    lab::rec(0x004E4960, ecx, static_cast<uint32_t>(d < 0x400u));
    // the callee may write the whole frame region: touch it with dword stores at a stride (a byte loop / rep stos would be single-stepped by the traced run) incl. the first and last dword
    for (uint32_t k = 0; k < 0x2EE0 / 4; k += 0x40) static_cast<uint32_t*>(buf)[k] = lab::ret32();
    static_cast<uint32_t*>(buf)[0x2EE0 / 4 - 1] = lab::ret32();
    return lab::ret32();
}
// the stored stack pointer must lie inside [top - 0x8000, top - 0x2EE0]: normalise it, or leave it (then the compare fails)
void T4500Norm(void* self, uint32_t top) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x178);
    if (p >= top - 0x8000u && p + 0x2EE0u <= top) h2::wr<uint32_t>(self, 0x178, 0xB0FFB0FFu);
}
} // namespace

LAB_TEST(0x004E4500, 90, FUN_004e4500) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E4500;
    lab::CallMocks cm;
    cm.mock(0x004E4960, (void*)&T4500Fill);
    cm.mock(0x004E52F0, (void*)&lab::MockU32<0x004E52F0>::fn);
    cm.mock(0x004E5420, (void*)&lab::MockU32<0x004E5420>::fn);
    cm.mock(0x004E5490, (void*)&lab::MockU32<0x004E5490>::fn);
    cm.mock(0x004E4560, (void*)&lab::MockU32<0x004E4560>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004E4512, 0x004E4529, 0x004E4530, 0x004E4537, 0x004E453E, 0x004E454D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t o[0x40];
    alignas(16) uint8_t inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0x6E, o);
        lab::putp(o, 8, inner);
        lab::Both(c, sc, c.rng.u32(),
                  [&] {
                      volatile uint8_t marker = 0;
                      const uint32_t r = original(self);
                      T4500Norm(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&marker)));
                      return r;
                  },
                  [&] {
                      volatile uint8_t marker = 0;
                      const uint32_t r = h2::impl::FUN_004e4500(self, nullptr);
                      T4500Norm(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&marker)));
                      return r;
                  });
    }
}
