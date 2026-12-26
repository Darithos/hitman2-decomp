// ZSoundObject::~ZSoundObject (body) -- 0x00454440 -- zsndobj.cpp: releases a sound object's engine resources, only while the sound manager object [g_pSysInterface + 0x189C] exists and its byte [+0xC] is zero.
//   mgr = [sys + 0x189C];  if (mgr == 0 || mgr->byte[0xC] != 0) return mgr;                        // EAX = mgr
//   if ([this] != 0 && (r = 0x00424330([sys+0x98], [this])) != 0) { [r+0x1C] = 0;  r->vf127(1) }   // +0x1FC, 1 arg; thiscall on the lookup record (0x00424330: tail jump to a RET-4 function)
//   if ([this+0x34] != 0 && [this+0x70] != 0) { h = 0x004242E0(this) (stdcall-like, RET 4, ECX ignored: returns [mgr]-> slot 65's result or 0);  buf = {h, [this+0x70]};  [[sys+0x189C]]->vf68([this+0x34], &buf) }   // +0x110, 2 args
//   for (f in [this+0x34], [this+0x2C], [this+0x30]) if (f != 0) [[sys+0x189C] re-read]->vf67(f)  (+0x10C, 1 arg);   then [this+0x34] = [this+0x2C] = [this+0x30] = 0
//
//   uint32_t __thiscall ZSoundObject_dtor_ZSoundObject(void* this);   // plain RET, no stack argument
//   EAX AT THE RET: mgr (early exit) / the result of the LAST vf67 call (on [this+0x30]; entered with EAX = [this+0x30], so a partial-EAX slot hands that back: naked preload thunk, naked pass-through mock) / 0 when [this+0x30] == 0.
//   Stack buffer: the 8-byte local {h, [this+0x70]} (`sub esp,8`) is all the callee of slot 68 may write (R2). 0x00424330 / 0x004242E0 results are used as a pointer / stored.
//   Globals: g_pSysInterface 0x006A8C64 (pointer, read once at entry for the +0x98 lookup and re-read for every manager access, as in the original). receiver unknown slots 127 / 68 / 67.
//   All three vf67 calls enter with EAX = the argument (the original has just loaded it), so all three use the preload thunk (only the last result is returned; the mock logs the entry EAX of every call).
//   pad: none. EDX is rewritten before each use. Direct calls through h2::callThis / callStd (resolvable by the lab).
// Verified in the function lab (tests/lab/ZSoundObject_dtor_ZSoundObject.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->vf67(arg) (+0x10C), entered with EAX = arg: 1 stack arg.
__declspec(naked) uint32_t __stdcall ZSoundObject_dtor_ZSoundObject_Vf67Eax(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x10c]
        ret  8
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSoundObject_dtor_ZSoundObject(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const mgr = h2::rdp(sys, 0x189C);
    if (mgr == nullptr) return P(mgr);
    if (h2::rd<uint8_t>(mgr, 0x0C) != 0) return P(mgr);
    const uint32_t key = h2::rd<uint32_t>(self, 0);
    if (key != 0) {
        void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), key)));
        if (rec != nullptr) {
            h2::wr<uint32_t>(rec, 0x1C, 0u);
            h2::vcall<uint32_t>(rec, 127, 1u);
        }
    }
    if (h2::rd<uint32_t>(self, 0x34) != 0) {
        const uint32_t v70 = h2::rd<uint32_t>(self, 0x70);
        if (v70 != 0) {
            uint32_t buf[2];
            buf[1] = v70;
            const uint32_t h = h2::callStd<uint32_t>(0x004242E0, P(self));
            buf[0] = h;
            void* const m = h2::rdp(h2::gp(0x006A8C64), 0x189C);
            h2::vcall<uint32_t>(m, 68, h2::rd<uint32_t>(self, 0x34), P(buf));
        }
    }
    uint32_t a = h2::rd<uint32_t>(self, 0x34);
    if (a != 0) ZSoundObject_dtor_ZSoundObject_Vf67Eax(h2::rdp(h2::gp(0x006A8C64), 0x189C), a);
    a = h2::rd<uint32_t>(self, 0x2C);
    if (a != 0) ZSoundObject_dtor_ZSoundObject_Vf67Eax(h2::rdp(h2::gp(0x006A8C64), 0x189C), a);
    a = h2::rd<uint32_t>(self, 0x30);
    uint32_t r = a;
    if (a != 0) r = ZSoundObject_dtor_ZSoundObject_Vf67Eax(h2::rdp(h2::gp(0x006A8C64), 0x189C), a);
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x2C, 0u);
    h2::wr<uint32_t>(self, 0x30, 0u);
    return r;
}

} // namespace h2::impl
