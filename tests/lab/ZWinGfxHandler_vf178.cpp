// Differential test: ZWinGfxHandler_vf178 (0x004BC450) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): 0x00424330 gets ECX = sys->0x98 and the id from
// this+0x6C / this+0x70 (a3 == 0 / != 0) and returns 0 or one of two mock objects. 0x005C2BE0 (matrix init) is mocked and writes 9 scripted dwords into the 36-byte matrix in the frame.
// The slot-106 mock (0x1A8, SEVEN stack args, RET 0x1C) is a naked pass-through: it logs ECX, EDX, the four by-value arguments, the by-value contents of the vector and the matrix in the
// frame and the distance between them (12: contiguous), overwrites all 48 bytes, and sometimes returns its ENTRY EAX unchanged (= a0, which the test then points at a valid mock object)
// or only changes AL (a0's pointer low byte is then not usable, so that case is not driven); otherwise returns another mock object. Its result is the receiver of slot 148 (two args).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZWinGfxHandler_vf178.cpp"

namespace {
uint8_t* g_obj[4] = {nullptr, nullptr, nullptr, nullptr};

uint32_t __fastcall M424330(void* ecx, void*, uint32_t id) {                    // 0 (null) or one of the first two objects
    lab::rec(0x00424330, ecx, id);
    const uint32_t r = lab::ret32() % 4;
    return r == 0 ? 0u : (r == 1 ? (uint32_t)(uintptr_t)g_obj[0] : (uint32_t)(uintptr_t)g_obj[1]);
}
void __fastcall M5C2BE0(uint32_t* m, void*) {
    lab::rec(0x005C2BE0, nullptr);
    for (int i = 0; i < 9; ++i) m[i] = lab::ret32();
}
uint32_t __cdecl HV106(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t* args) {
    uint32_t* mat = (uint32_t*)(uintptr_t)args[1];
    uint32_t* vec = (uint32_t*)(uintptr_t)args[2];
    lab::rec(106, ecxv, edxIn, args[0], args[3], args[4], args[5], args[6]);
    lab::g_env.log.push_back((uint32_t)((uint8_t*)mat - (uint8_t*)vec));
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(vec[i]);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(mat[i]);
    for (int i = 0; i < 3; ++i) vec[i] = lab::ret32();                             // the callee may write the whole frame region
    for (int i = 0; i < 9; ++i) mat[i] = lab::ret32();
    const uint32_t mode = lab::ret32() % 3;
    const uint32_t other = lab::ret32() & 1;
    bool valid = false;
    for (int k = 0; k < 4; ++k) valid |= (eaxIn == (uint32_t)(uintptr_t)g_obj[k]);
    if (mode == 0 && valid) return eaxIn;                                          // returns without writing EAX: the original's EAX = a0
    return (uint32_t)(uintptr_t)g_obj[2 + other];
}
__declspec(naked) void MV106() {                                                    // __thiscall(ecx, 7 stack args), RET 0x1C: HV106(ecx, eax, edx, &args)
    __asm {
        push esi
        lea  esi, [esp + 8]
        push esi
        push edx
        push eax
        push ecx
        call HV106
        add  esp, 16
        pop  esi
        ret  28
    }
}
} // namespace

LAB_TEST(0x004BC450, 140, ZWinGfxHandler_vf178) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);   // EAX = 0 or the slot-106 result (full 32 bits)
    const Fn original = (Fn)0x004BC450;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x004BC470, 0x004BC497});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(106, (void*)&MV106);
    vt.set(148, (void*)&lab::MockU32<148, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t o0[0x40], o1[0x40], o2[0x40], o3[0x40];
    g_obj[0] = o0; g_obj[1] = o1; g_obj[2] = o2; g_obj[3] = o3;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o0, sizeof o0); sc.add(o1, sizeof o1); sc.add(o2, sizeof o2); sc.add(o3, sizeof o3);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o0, sizeof o0); lab::fill(c.rng, o1, sizeof o1); lab::fill(c.rng, o2, sizeof o2); lab::fill(c.rng, o3, sizeof o3);
        sys.fill(c.rng);
        lab::putp(o0, 0, vt.slot); lab::putp(o1, 0, vt.slot); lab::putp(o2, 0, vt.slot); lab::putp(o3, 0, vt.slot);
        const uint32_t a0 = (c.rng.below(10) < 6) ? (uint32_t)(uintptr_t)g_obj[c.rng.below(4)] : c.rng.u32();
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = (c.rng.below(2) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3); }, [&] { return h2::impl::ZWinGfxHandler_vf178(self, nullptr, a0, a1, a2, a3); });
    }
}
