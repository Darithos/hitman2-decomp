// ZMoveOnSpline vtable slot 189 -- 0x005931E0 -- resolve the reference `ref`, let that object create/look up another object `r` (vf170(owner)), attach `r` to this, hand it this + the owner and finish
// it off; everything goes through the helper object at g_pSysInterface+0x98 (GeomRefToPtr / GeomPtrToRef).
//
//   uint32_t __thiscall ZMoveOnSpline_vf189(ZMoveOnSpline* this, uint32_t ref, void* owner);            // RET 8; EAX = the result of the last call (0x00424310)
//
// h = [0x006A8C64]->0x98;                                        // g_pSysInterface (global POINTER, used unchecked); re-read before EVERY use below
// a = 0x00424330(h /*ECX*/, ref);                                // GeomRefToPtr, __thiscall, 1 stack arg; a is used unchecked
// r = a.vf170(owner);                                            // vtable +0x2A8, 1 stack arg; the result is the object r (targets 0x00404C80 / 0x00422470 / 0x00455800 can return without writing EAX:
//                                                                // then r == EAX at the call == a; a naked thunk preloads ECX and EAX)
// r.vf12();                                                      // vtable +0x30, no args, result unused
// if (owner == 0) owner = this;
// this.vf155(r, 0, 1);                                           // vtable +0x26C, 3 stack args (pushed 1, 0, r), result unused
// h = [0x006A8C64]->0x98;  vt = r->0;                            // g_pSysInterface re-read, then the vtable of r is read NOW (EBP)
// x = 0x00424310(h, this);                                       // GeomPtrToRef, __thiscall, 1 stack arg (the original pushed 1 and `owner` for the next call before it)
// vt[179](r, x, owner, 1);                                       // vtable +0x2CC of the SAVED vtable, 3 stack args, result unused
// r.vf48(0);                                                     // vtable +0xC0 (r->0 re-read), 1 stack arg
// h = [0x006A8C64]->0x98;  return 0x00424310(h, r);              // EAX = that result (full EAX, audit: not leaky)
// Callee-EAX: slot 170's result is a VALUE (the pointer r), so its leaky targets matter: the call goes through a naked thunk with EAX = a (the original's EAX at the call). Slots 155 / 179 / 12 / 48 and the
// first 0x00424310 call have their results overwritten; 0x00424310 / 0x00424330 write all of EAX.
// Global read: 0x006A8C64 (pointer, read three times). Verified in the function lab (tests/lab/ZMoveOnSpline_vf189.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf189_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf189(void* self, void* /*edx*/, uint32_t ref, void* owner) {
    const void* helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const a = h2::callThis<void*>(0x00424330, helper, ref);
    const uint32_t vtA = h2::rd<uint32_t>(a, 0);                                       // mov edx,[eax]
    const uint32_t fn170 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtA)), 0x2A8);
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(
        ZMoveOnSpline_vf189_CallEax1(static_cast<uintptr_t>(fn170), ptrBits(a), ptrBits(a), ptrBits(owner))));
    h2::vcall<uint32_t>(r, 12);
    void* const eb = owner == nullptr ? self : owner;
    h2::vcall<uint32_t>(self, 155, static_cast<const void*>(r), 0u, 1u);
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(r, 0);
    const uint32_t x = h2::callThis<uint32_t>(0x00424310, helper, self);
    {
        void* const* v = reinterpret_cast<void* const*>(static_cast<uintptr_t>(vt));
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, const void*, uint32_t)>(v[179])(r, x, eb, 1u);
    }
    h2::vcall<uint32_t>(r, 48, 0u);
    helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424310, helper, r);
}

} // namespace h2::impl
