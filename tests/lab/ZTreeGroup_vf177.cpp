// Differential test: ZTreeGroup_vf177 (0x00456080) against the original code. Global fixture: 0x006A8C64 (lab::SysIf): sys+0x18A0 -> holder, holder+0x1C -> a mock object whose vtable
// slot 12 (8 stack args, RET 0x20) is a naked EAX pass-through that fills the caller's 0x48-byte result block (every dword, or every dword except 0 and 0x3C: those two are initialised by the
// function itself, so the leftovers prove the initialisation) and returns its entry EAX (= the address of the stack block), only AL changed, or a full value. The stack address differs
// between the original's frame and ours, so a result that carries it (upper 24 bits equal to the block address) is normalised to a marker plus AL before comparing: the lab then still fails
// when the reimplementation does not preload EAX with the address of ITS block. 0x00424300 (GeomPtrToRef) is mocked. The mock does not log the block address (a stack address).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTreeGroup_vf177.cpp"

namespace {
uint32_t g_lastBuf = 0;
bool g_called = false;
uint32_t __cdecl HV8(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t bufp, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8) {
    lab::rec(id, ecxv, a2, a3, a4, a5, a6, a7, a8);
    g_lastBuf = bufp;
    g_called = true;
    uint32_t* b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(bufp));
    const bool keepInit = (lab::ret32() & 1) != 0;
    for (int i = 0; i < 18; ++i) {
        const uint32_t v = lab::ret32();
        if (keepInit && (i == 0 || i == 15)) continue;
        b[i] = v;
    }
    switch (lab::ret32() % 7) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return lab::ret32() | 1u;
        case 4: return 0u;
        case 5: return 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M12() { __asm { push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push dword ptr [esp + 32]
                                      push 12
                                      push edx
                                      push eax
                                      push ecx
                                      call HV8
                                      add  esp, 48
                                      ret  32 } }
uint32_t norm(uint32_t r) { return (g_called && ((r ^ g_lastBuf) & 0xFFFFFF00u) == 0) ? (0xB0F00000u | (r & 0xFFu)) : r; }
} // namespace

LAB_TEST(0x00456080, 260, ZTreeGroup_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00456080;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);               // __thiscall, 1 stack arg
    cm.sites({0x00456103});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owner[0x80];
    alignas(16) uint8_t rec[0x100];
    alignas(16) uint8_t holder[0x40];
    alignas(16) uint8_t objV[0x40];
    lab::MockVT vt;
    vt.set(12, (void*)&M12);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(rec, sizeof rec);
    sc.add(holder, sizeof holder);
    sc.add(objV, sizeof objV);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, objV, sizeof objV);
        sys.fill(c.rng);
        lab::putp(self, 8, owner);
        uint32_t flags = lab::get32(owner, 0x3C);
        flags = c.rng.below(3) == 0 ? (flags | 0x400u) : (flags & ~0x400u);               // bit 10 set: early exit
        lab::put32(owner, 0x3C, flags);
        lab::putp(sys.blk, 0x18A0, holder);
        lab::putp(holder, 0x1C, objV);
        lab::putp(objV, 0, vt.slot);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_called = false; const uint32_t r = original(self, rec, a2, a3, a4, a5, a6); return norm(r); },
                  [&] { g_called = false; const uint32_t r = h2::impl::ZTreeGroup_vf177(self, nullptr, rec, a2, a3, a4, a5, a6); return norm(r); });
    }
}
