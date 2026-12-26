// ZHM2ScopeCamera_EnterPolaroidMode -- 0x004F1190 -- scope camera: configures the camera's child object [this+0x6E] (this+0x58 = 0x3F5F66F3, flags |= 2, this+0x60 = 10.0f, slot 136 with a 16-byte
// rectangle {0, 0, 1.0f, 1.0f}), then resolves the geometry reference this+0x82 and, when it exists, prepares it for polaroid mode.
//
//   uint32_t __thiscall ZHM2ScopeCamera_EnterPolaroidMode(ZHM2ScopeCamera* this);   // plain RET, no stack argument; EAX = 0 when the reference does not resolve, else the result of 0x004EB980
//
// c = [this+0x6E];  c->0x58 = 0x3F5F66F3;  c->0x44 |= 2;  c->0x60 = 0x41200000;                    // `[this+0x6E]` is RE-READ for each of the three stores, as in the original
// float rect[4] = {0, 0, 1.0f, 1.0f};  c.vf136(rect);                                                // slot 136 = [edx+0x220], 1 stack arg = &rect (the original's 16-byte frame `sub esp,0x10`)
// r = 0x00424330([g_pSysInterface+0x98], this->0x82);                                                // GeomRefToPtr (RET 4); if (!r) return 0
// 0x004EBB10(r);                                                                                     // plain RET, ECX = r
// [g_pSysInterface+0x170C].vf31(r, 0x44960000);                                                      // slot 31 = [edx+0x7C], 2 stack args (push 0x44960000 ; push edi)
// v = r.vf141();                                                                                     // slot 141 = [eax+0x234], no stack argument
// res = 0x004EB980(r, 0);  this->0x1AB = 1;  return res;                                              // RET 4
//
// Callee-EAX: the last call 0x004EB980 can return without writing EAX (its own EAX at ret is the result of its last virtual call, and its entry EAX is the slot-141 result v), so the call goes
// through a naked preload thunk (ECX = r, EAX = v, one stack arg) and the lab mock of 0x004EB980 is a naked pass-through. 0x00424330 -> 0x00428470 writes the full EAX on both paths.
// Receivers: c = [this+0x6E] (camera child, unknown class: slot 136), the system sub-object at [sys+0x170C] (slot 31) and r (a light-like object: the audit lists slot 141 as ZGateLightSpot pops 0 vs
// ZOMNILIGHT pops 1): `receiver unknown slot 141`. No push precedes the slot-141 call, so the original itself is balanced only for a receiver that pops 0; every other push is popped by the call that follows it.
// Global read: g_pSysInterface 0x006A8C64 twice (pointer, unchecked). Verified in the function lab (tests/lab/ZHM2ScopeCamera_EnterPolaroidMode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push arg ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2ScopeCamera_EnterPolaroidMode_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZHM2ScopeCamera_EnterPolaroidMode(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(h2::rdp(self, 0x6E), 0x58, 0x3F5F66F3u);
    void* const c2 = h2::rdp(self, 0x6E);
    h2::wr<uint32_t>(c2, 0x44, h2::rd<uint32_t>(c2, 0x44) | 2u);
    h2::wr<uint32_t>(h2::rdp(self, 0x6E), 0x60, 0x41200000u);
    const void* const c4 = h2::rdp(self, 0x6E);
    uint32_t rect[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::vcall<uint32_t>(c4, 136, rect);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x82);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, engine, ref);
    if (r == 0) return 0u;
    const void* const robj = reinterpret_cast<const void*>(static_cast<uintptr_t>(r));
    h2::callThis<uint32_t>(0x004EBB10, robj);
    const void* const sub = h2::rdp(h2::gp(0x006A8C64), 0x170C);
    h2::vcall<uint32_t>(sub, 31, r, 0x44960000u);
    const uint32_t v = h2::vcall<uint32_t>(robj, 141);
    const uint32_t res = ZHM2ScopeCamera_EnterPolaroidMode_CallThisEax1(h2::resolveCall(0x004EB980), r, v, 0u);
    h2::wr<uint8_t>(self, 0x1AB, 1);
    return res;
}

} // namespace h2::impl
