// Differential test: ZHM2CameraClass_vf151 (0x004ED310) against the original code. Lab v2. Objects: the camera (self, vtable slot 38), two owner objects T[0]/T[1] (the pointer at
// self+0x19A refers to one of them; vtable slots 33 and 55; bytes +0x1215/+0x1216/+0x1217 are the flags the function tests/sets) and the render context ctx (vtable slots 10 and 11).
//   direct 0x004354E0 (this, ctx, a2) RET 8: logs this->0x28 (must be 0 on the second pass) and the three flag bytes of the CURRENT owner; then scribbles this->0x28 and this->0x196,
//               randomises the +0x1216 flag of both owners and +0x1217 of both, and half of the time re-points this->0x19A to the other owner (the original re-reads that pointer
//               after every call); returns a random full EAX (path 1 returns it unchanged).
//   slot 33 (owner, A2, A1), slot 38 (camera, A2, A1): the two vector arguments live in the original's 0x30-byte frame region; the mocks log A2-A1 (must be 0xC), fill the WHOLE 0x30 bytes
//               from A1 with scripted data, log and scribble this->0x2C / 0x44 / byte 0x16C (the function must read +0x44/+0x2C only AFTER these calls, and restore from its copies).
//   slot 10 (ctx, this, 0): logs/scribbles the same fields, and half of the time re-points this->0x19A (the owner for slot 55 is re-read after this call).
//   slot 55 (owner, ctx, this, A2, A1): logs A2-A1 and all 0x30 bytes of the region BY VALUE (stack addresses differ between the runs), the fields; scribbles the fields.
//   direct 0x00430070 (this, ctx) RET 4: logs/scribbles the fields.
//   slot 11 (ctx): naked pass-through mock, like the real methods it sometimes returns WITHOUT writing EAX (EAX = vtable pointer of ctx at the call), sometimes writes only AL, sometimes a full
//               random EAX. It logs its entry EAX, so the original's `mov eax,[edi]` preload must be reproduced (the thunk of the reimplementation).
// The full EAX is compared: path 1 = the 0x004354E0 result; path 2 with a zero +0x1216 flag = (owner pointer re-read after the call & ~0xFF) | flag; else the slot-11 result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2CameraClass_vf151.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_T[2] = {nullptr, nullptr};

void logFields() {
    lab::g_env.log.push_back(lab::get32(g_self, 0x2C));
    lab::g_env.log.push_back(lab::get32(g_self, 0x44));
    lab::g_env.log.push_back(g_self[0x16C]);
}
void scribbleFields() {
    lab::put32(g_self, 0x2C, lab::ret32());
    lab::put32(g_self, 0x44, lab::ret32());
    g_self[0x16C] = static_cast<uint8_t>(lab::ret32());
}
void maybeRepoint() {
    if (lab::ret32() & 1) lab::putp(g_self, 0x19A, g_T[lab::ret32() & 1]);
}

uint32_t __fastcall M4354E0(void* self, void*, void* ctx, uint32_t a2) {
    lab::rec(0x004354E0, self, ctx, a2);
    lab::g_env.log.push_back(lab::get32(self, 0x28));
    const uint8_t* const o = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(lab::get32(self, 0x19A)));
    lab::g_env.log.push_back(o[0x1215]);
    lab::g_env.log.push_back(o[0x1216]);
    lab::g_env.log.push_back(o[0x1217]);
    lab::put32(self, 0x28, lab::ret32());
    lab::put32(self, 0x196, lab::ret32());
    for (int k = 0; k < 2; ++k) {
        g_T[k][0x1216] = (lab::ret32() & 1) ? 0 : static_cast<uint8_t>(lab::ret32() | 1u);
        g_T[k][0x1217] = static_cast<uint8_t>(lab::ret32());
    }
    maybeRepoint();
    return lab::ret32();
}
void fillRegion(uint8_t* a1) { for (int k = 0; k < 12; ++k) lab::put32(a1, 4 * k, lab::ret32()); }
uint32_t __fastcall M33(void* self, void*, uint8_t* a2, uint8_t* a1) {
    lab::rec(33, self, static_cast<uint32_t>(a2 - a1));
    logFields();
    fillRegion(a1);
    scribbleFields();
    return lab::ret32();
}
uint32_t __fastcall M38(void* self, void*, uint8_t* a2, uint8_t* a1) {
    lab::rec(38, self, static_cast<uint32_t>(a2 - a1));
    logFields();
    fillRegion(a1);
    scribbleFields();
    return lab::ret32();
}
uint32_t __fastcall M10(void* self, void*, void* thisArg, uint32_t zero) {
    lab::rec(10, self, thisArg, zero);
    logFields();
    scribbleFields();
    maybeRepoint();
    return lab::ret32();
}
uint32_t __fastcall M55(void* self, void*, void* ctx, void* thisArg, uint8_t* a2, uint8_t* a1) {
    lab::rec(55, self, ctx, thisArg, static_cast<uint32_t>(a2 - a1));
    for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(lab::get32(a1, 4 * k));
    logFields();
    scribbleFields();
    return lab::ret32();
}
uint32_t __fastcall M430070(void* self, void*, void* ctx) {
    lab::rec(0x00430070, self, ctx);
    logFields();
    scribbleFields();
    return lab::ret32();
}
uint32_t __cdecl H11(void* ctx, uint32_t eaxIn) {
    lab::rec(11, ctx);
    lab::g_env.log.push_back(eaxIn);
    logFields();
    scribbleFields();
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M11() {              // __thiscall, no stack arguments, RET 0; calls H11(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H11
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004ED310, 294, ZHM2CameraClass_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x004ED310;
    lab::MockVT vtSelf, vtT, vtC;
    vtSelf.set(38, (void*)&M38);
    vtT.set(33, (void*)&M33);
    vtT.set(55, (void*)&M55);
    vtC.set(10, (void*)&M10);
    vtC.set(11, (void*)&M11);
    lab::CallMocks cm;
    cm.mock(0x004354E0, (void*)&M4354E0);
    cm.mock(0x00430070, (void*)&M430070);
    cm.sites({0x004ED332, 0x004ED367, 0x004ED406});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    alignas(16) uint8_t T[2][0x1240];
    alignas(16) uint8_t ctx[0x40];
    g_self = self;
    g_T[0] = T[0];
    g_T[1] = T[1];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T[0], sizeof T[0]);
    sc.add(T[1], sizeof T[1]);
    sc.add(ctx, sizeof ctx);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T[0], sizeof T[0]);
        lab::fill(c.rng, T[1], sizeof T[1]);
        lab::fill(c.rng, ctx, sizeof ctx);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(T[0], 0, vtT.slot);
        lab::putp(T[1], 0, vtT.slot);
        lab::putp(ctx, 0, vtC.slot);
        lab::putp(self, 0x19A, T[c.rng.u32() & 1]);
        for (int k = 0; k < 2; ++k) {
            T[k][0x1215] = (c.rng.u32() & 1) ? 0 : static_cast<uint8_t>(c.rng.u32() | 1u);
            T[k][0x1216] = (c.rng.u32() & 1) ? 0 : static_cast<uint8_t>(c.rng.u32() | 1u);
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ctx, a2); }, [&] { return h2::impl::ZHM2CameraClass_vf151(self, nullptr, ctx, a2); });
    }
}
