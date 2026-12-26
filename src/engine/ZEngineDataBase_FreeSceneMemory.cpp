// ZEngineDataBase::FreeSceneMemory -- 0x00422E20 -- tear down everything the loaded scene allocated, then finish with a tail jump through g_pSysInterface's vf3.
//
//   uint32_t __thiscall ZEngineDataBase_FreeSceneMemory(ZEngineDataBase* this);     // RET, no stack arguments; EAX = the vf3 target's EAX with entry EAX = sys's vtable pointer
//
//  1  sys = [0x006A8C64];  sys.vf4();                                    // g_pSysInterface (global POINTER, unchecked); `call [eax+0x10]`, no stack arguments
//  2  0x00422DC0(this);                                                  // __thiscall, RET 0 (frees this->0x44.. objects, tail-jumps on)
//  3  o = [[sys->0x18A0] + 0x1C]; if (o) o.vf4();                        // sys re-read; [sys->0x18A0] is dereferenced unchecked
//  4  if (this->0xBA1) { free(this->0xBA1) /*0x004029D0, cdecl, 1 arg*/; this->0xBA1 = 0; }       // the store comes AFTER the call
//  5  if (this->0xBA5) { free(this->0xBA5); this->0xBA5 = 0; }                                    // same
//  6  0x00420070(this);  0x0041FD30(this);                               // __thiscall, RET 0
//  7  [[[sys->0x98] + 0x5D1B]].vf2();                                    // sys re-read; unaligned pointer at engine+0x5D1B, unchecked; `call [eax+8]`, no stack arguments
//  8  0x0041FD80(this);
//  9  (this+0x1C4B).vf3();                                               // an object EMBEDDED in this: ECX = this+0x1C4B, vtable pointer read from [this+0x1C4B]; `call [edx+0xC]`
// 10  if (this->0x1C47) { p = this->0x1C47; this->0x1C47 = 0; free(p); }                           // the store comes BEFORE the call here
// 11  if (this->0x40)    { free(this->0x40); this->0x40 = 0; }
// 12  for (n = [sys->0x170C] (re-read); n; n = n->8) { n.vf28(); n.vf4(); }                        // `call [edx+0x70]` then `call [eax+0x10]`, vtable re-read for each; next = [n+8] read AFTER the calls
// 13  0x00414090(sys /*ECX = [0x006A8C64], re-read*/);  0x00420B20(this);  0x0041CDB0(this);        // __thiscall, RET 0
// 14  if (this->8) { this->8.vf0(1); this->8 = 0; }                                                // scalar-deleting destructor, `push 1; call [edx]`, RET 4
// 15  0x0041F280(this);                                                 // CheckAndRemoveRefs
// 16  o = [[sys->0x18A0] + 0x18]; if (o) o.vf9();                       // sys re-read, `call [edx+0x24]`, no stack arguments
// 17  0x0041FD00(this);
// 18  sys = [0x006A8C64] (re-read); return sys.vf3();                   // `mov ecx,[0x006A8C64]; mov eax,[ecx]; pop esi; pop ebx; jmp [eax+0xC]`: TAIL jump, no stack arguments (ECX = sys, EAX = vtable pointer)
//
// EAX AT THE RET (callee-EAX): the tail target's. ZSysInterface slot 3 is 0x00414010 in the real vtable 0x0063BEC0: `mov byte [ecx+0x7B4],1; ret` -- it never writes EAX, so the game's result is
// the vtable pointer `mov eax,[ecx]` left in EAX (and slot 3 of the abstract base 0x0063BD78 is another stub). The tail call therefore goes through a naked thunk (ECX = sys, EAX = vtable pointer,
// EDX = unspecified) and the lab mock is a naked pass-through that sometimes returns its entry EAX. No other result of any call here reaches EAX at the ret (every call is followed by a load
// that rewrites EAX before the final `mov eax,[ecx]`), so those go through plain calls. Arities from the call sites (no pushes before the virtual calls except `push 1` for vf0 of this->8;
// `push eax` + `add esp,4` for the cdecl 0x004029D0). The ECX each call receives is the one the original loads (this for the direct calls, the object for the virtual ones).
// NOT driven by the lab: null [sys->0x18A0], null [[sys->0x98]+0x5D1B] (the original dereferences them unchecked). Not checked: EDX at the calls, the stack depth seen by the vf3 target
// (a call instead of a jmp), the real callee bodies (all mocked).
// Global reads: 0x006A8C64 seven times (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_FreeSceneMemory.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; call fn      (__thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall FreeSceneMemory_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 16]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  16
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void freeBlock(uint32_t p) { h2::callCdecl<uint32_t>(0x004029D0, p); }
} // namespace

uint32_t __fastcall ZEngineDataBase_FreeSceneMemory(void* self, void* edx) {
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 4);                                                         // 1
    h2::callThis<uint32_t>(0x00422DC0, self);                                                           // 2
    {   // 3
        void* const s = h2::gp(0x006A8C64);
        void* const o = h2::rdp(h2::rdp(s, 0x18A0), 0x1C);
        if (o != nullptr) h2::vcall<uint32_t>(o, 4);
    }
    {   // 4
        const uint32_t v = h2::rd<uint32_t>(self, 0xBA1);
        if (v != 0) { freeBlock(v); h2::wr<uint32_t>(self, 0xBA1, 0u); }
    }
    {   // 5
        const uint32_t v = h2::rd<uint32_t>(self, 0xBA5);
        if (v != 0) { freeBlock(v); h2::wr<uint32_t>(self, 0xBA5, 0u); }
    }
    h2::callThis<uint32_t>(0x00420070, self);                                                           // 6
    h2::callThis<uint32_t>(0x0041FD30, self);
    {   // 7
        void* const s = h2::gp(0x006A8C64);
        void* const o = h2::rdp(h2::rdp(s, 0x98), 0x5D1B);
        h2::vcall<uint32_t>(o, 2);
    }
    h2::callThis<uint32_t>(0x0041FD80, self);                                                           // 8
    {   // 9: the vtable pointer is read from the embedded object, ECX = its address
        void* const emb = static_cast<uint8_t*>(self) + 0x1C4B;
        h2::vcall<uint32_t>(emb, 3);
    }
    {   // 10: the store comes before the call
        const uint32_t v = h2::rd<uint32_t>(self, 0x1C47);
        if (v != 0) { h2::wr<uint32_t>(self, 0x1C47, 0u); freeBlock(v); }
    }
    {   // 11
        const uint32_t v = h2::rd<uint32_t>(self, 0x40);
        if (v != 0) { freeBlock(v); h2::wr<uint32_t>(self, 0x40, 0u); }
    }
    {   // 12
        void* n = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        if (n != nullptr) {
            do {
                h2::vcall<uint32_t>(n, 28);
                h2::vcall<uint32_t>(n, 4);
                n = h2::rdp(n, 8);
            } while (n != nullptr);
        }
    }
    h2::callThis<uint32_t>(0x00414090, h2::gp(0x006A8C64));                                             // 13
    h2::callThis<uint32_t>(0x00420B20, self);
    h2::callThis<uint32_t>(0x0041CDB0, self);
    {   // 14
        void* const o = h2::rdp(self, 8);
        if (o != nullptr) { h2::vcall<uint32_t>(o, 0, 1u); h2::wr<uint32_t>(self, 8, 0u); }
    }
    h2::callThis<uint32_t>(0x0041F280, self);                                                           // 15
    {   // 16
        void* const s = h2::gp(0x006A8C64);
        void* const o = h2::rdp(h2::rdp(s, 0x18A0), 0x18);
        if (o != nullptr) h2::vcall<uint32_t>(o, 9);
    }
    h2::callThis<uint32_t>(0x0041FD00, self);                                                           // 17
    void* const sys = h2::gp(0x006A8C64);                                                               // 18: the tail jump
    const uint32_t vt = h2::rd<uint32_t>(sys, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0xC);
    return FreeSceneMemory_Call0(fn, bits(sys), vt, bits(edx));
}

} // namespace h2::impl
