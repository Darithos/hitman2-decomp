// Differential test: ZMatPosAnim_Save (0x004B5BE0, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream operators are __thiscall on the stream with one stack argument,
// RET 4, random full EAX: 0x0042BE80 (POINTER, 12 bytes: the mock logs the pointer and the 12 bytes behind it), 0x0042BEC0 (POINTER, 36 bytes: logged by value), 0x0042BE00 (zero-extended byte VALUE), 0x0042BD80
// (zero-extended word VALUE), 0x0042BDC0 (dword VALUE). 0x005CA9D0 (site 0x004B5C9E, thiscall ECX = this+0x72, one argument = the stream, RET 4) logs the receiver as an offset into this. The upper 24 bits of its
// result reach EAX (`mov al,1`); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMatPosAnim_Save.cpp"

namespace {
uint8_t* g_mpSelf = nullptr;
template <int N, int W> uint32_t __fastcall mp_Ptr(void* self, void*, uint32_t p) {
    lab::rec(N, self, p);
    for (int k = 0; k < W; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[k]);
    return lab::ret32();
}
uint32_t __fastcall mp_MA9D0(void* ecx, void*, void* stream) {
    lab::rec(0x005CA9D0, stream, (uint32_t)(static_cast<uint8_t*>(ecx) - g_mpSelf));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B5BE0, 202, ZMatPosAnim_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B5BE0;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&mp_Ptr<0x0042BE80, 12>);
    cm.mock(0x0042BEC0, (void*)&mp_Ptr<0x0042BEC0, 36>);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x005CA9D0, (void*)&mp_MA9D0);
    cm.sites({0x004B5BFA, 0x004B5C08, 0x004B5C18, 0x004B5C28, 0x004B5C38, 0x004B5C49, 0x004B5C57, 0x004B5C69, 0x004B5C77, 0x004B5C87, 0x004B5C95, 0x004B5C9E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    g_mpSelf = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMatPosAnim_Save(self, nullptr, stream); });
    }
}