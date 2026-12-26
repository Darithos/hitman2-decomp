// Differential test: ZHM2Camera1stp_Load (0x004ECDB0) against the original code. __thiscall(this, s), RET 4, EAX = (EAX of the final 0x004ECE60 call & ~0xFF) | 1.
// Direct calls mocked: 0x004ECE60 (NAKED pass-through: returns its entry EAX / entry EAX with only AL replaced / random; mocked at 0x004ECDB5 and 0x004ECE52), 0x004EAC60 (RET 4), 0x0042BDE0 x7
// (operator>> int*: RET 4, writes a scripted dword through the pointer; the pointer is logged as an offset into `self` or 0xFFFF when it points at the stack local), 0x0042BEA0 (12 bytes),
// 0x0042BE20 (1 byte), 0x00424330 (1 stack arg). The `tmp` local is filled by the mock, so a wrong local address shows as a different 0x00424330 argument. Global g_pSysInterface: lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZHM2Camera1stp_Load.cpp"

namespace {
uint8_t* g_ld_self = nullptr;
uint32_t ld_key(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    return (q >= g_ld_self && q < g_ld_self + 0x300) ? static_cast<uint32_t>(q - g_ld_self) : 0xFFFFu;
}
template <unsigned ADDR, int N> struct LdRead {
    static uint32_t __fastcall fn(void* s, void*, uint8_t* p) {
        lab::rec(ADDR, s, ld_key(p));
        for (int k = 0; k < N; k += 4) {
            const uint32_t v = lab::ret32();
            memcpy(p + k, &v, (N - k) >= 4 ? 4 : (N - k));
        }
        return lab::ret32();
    }
};
uint32_t __cdecl ld_H_ECE60(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x004ECE60, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ld_M_ECE60() { __asm { push eax
                                              push ecx
                                              call ld_H_ECE60
                                              add  esp, 8
                                              ret } }
} // namespace

LAB_TEST(0x004ECDB0, 175, ZHM2Camera1stp_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004ECDB0;
    lab::CallMocks cm;
    cm.mock(0x004ECE60, (void*)&ld_M_ECE60);
    cm.mock(0x004EAC60, (void*)&lab::MockU32<0x004EAC60, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&LdRead<0x0042BDE0, 4>::fn);
    cm.mock(0x0042BEA0, (void*)&LdRead<0x0042BEA0, 12>::fn);
    cm.mock(0x0042BE20, (void*)&LdRead<0x0042BE20, 1>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004ECDB5, 0x004ECDC1, 0x004ECDCF, 0x004ECDDD, 0x004ECDEB, 0x004ECDF9, 0x004ECE07, 0x004ECE13, 0x004ECE29, 0x004ECE3D, 0x004ECE4B, 0x004ECE52});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t stream[0x20];
    g_ld_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2Camera1stp_Load(self, nullptr, stream); });
    }
}
