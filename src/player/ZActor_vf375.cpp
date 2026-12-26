// ZActor vtable slot 375 -- 0x00465510 (also ZTRACKLNKHM2; it is also the +0x5DC target called from ZActor_vf380) -- creates (a1 != 0) or destroys (a1 == 0) the actor's transform record
// (this+0x54B) through the record class registered under the name at 0x0068625C.
//
//   uint32_t __thiscall ZActor_vf375(ZActor* this, uint32_t a1 /* only the low BYTE is tested */);    // RET 4; callers read EAX (entryEax, see below)
//
//   X = 0x00422270([[0x006A8C64]+0x98]);                    // thiscall RET 0 (no stack args); X = an object with a vtable
//   [create, a1 != 0:]
//     if (this->0x54B != 0) return;                         // EAX = (caller's EAX & 0xFFFFFF00) | (a1 & 0xFF): `mov al,[esp+4]; cmp al,bl` are the only EAX writes -> `entryEax`
//     X->vf34(0x0068625C, &out);                            // +0x88: two stack args (the ADDRESS of the global string, the address of the output slot = the ARGUMENT slot a1 of this very
//                                                           //  call, zeroed first); if (!out) return <vf34's EAX>
//     cls = out;  vt = [cls];  obj9 = this->vf9();          // [cls] is read BEFORE vf9 (+0x24, RET 0)
//     R = 0x00424310([[0x006A8C64]+0x98], obj9);            // thiscall RET 4 (GeomPtrToRef): the global is re-read
//     rec = ((void**)vt)[1](cls, R);                        // +0x04 of the class object's vtable, one stack arg R, EAX = R at the call
//     [this+0x54B] = rec;  [rec+0x38] = [rec+0x3C] = [rec+0x40] = 0x7E967699;
//     [[this+0x54B]+0x30] = [this+0x54F];  [[this+0x54B]+0x34] = [this+0x553];  byte [[this+0x54B]+0x44] = 1;      // [this+0x54B] re-read for every store
//     if (!([this+8]->float@0x44 < 30.0f)) {} else byte [[this+0x54B]+0x44] = 0;                                 // `fld [..]; fcomp [0x0063B874]; fnstsw ax; test ah,5; jp skip`: skip unless ST0 < 30.0 (ordered)
//     o = this->vf9();  rec = [this+0x54B];  return o->vf33(rec + 0xC, rec);      // +0x84, two stack args; EAX = the target's EAX, entered with EAX = o
//   [destroy, a1 == 0:]
//     [this+0x54B] = 0;  X = 0x00422270(...);  X->vf34(0x0068625C, &out) (out zeroed first);  if (!out) return <vf34's EAX>;
//     vt = [out];  obj9 = this->vf9();  R = 0x00424310([[0x006A8C64]+0x98], obj9);
//     return vt[16](out, R);                                // +0x40, one stack arg R, EAX = R at the call; EAX = the target's EAX
//
// EAX AT THE RET (R1 + callee-EAX rule): (1) a1 != 0 with a record already present: (entryEax & 0xFFFFFF00u) | (a1 & 0xFF) (partial write: `entryEax` parameter, the hook stub passes the caller's
// EAX in EDX); (2) out == 0 in either branch: the result of the vf34 call, which the original enters with EAX = X (the target class of X is unknown: slot 34 of any class); (3) the final
// vf33 (create) / vf16 (destroy) result, entered with EAX = obj9 / EAX = R. All of those five virtual calls (vf34, class slot 1, class slot 16, vf33) go through naked thunks that load ECX, EAX
// and EDX like the original (a C++ vcall cannot choose EAX); the targets are of unknown classes (X, the registered record class) and may return without writing EAX. vf9 (this's own slot,
// 0x0043EDE0, not leaky) and the two direct callees (0x00422270, 0x00424310: all paths write EAX) are plain calls.
// R2: the output slot is ONE dword (the original reuses the 4-byte argument slot; the callee can only write one pointer there): `uint32_t out`.
// x87: the compare is the original's own instruction sequence in an __asm block (the sticky invalid-operation flag of a NaN compare and the stack pop stay identical); only the branch result
// leaves the block. Tested at FNLAB_PC=24/53/64. Globals: 0x006A8C64 (pointer) read 2x per branch; the string 0x0068625C is passed by address; 0x0063B874 (.rdata float 30.0f).
// Unchecked by the lab: all virtual targets and the two direct callees (mocked); the lab's record-class slot-1 mock can only return valid record blocks.
// Verified in the function lab (tests/lab/ZActor_vf375.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// X->vf34(name, &out):   mov eax,X ; mov edx,[eax] ; push out ; push name ; mov ecx,eax ; call [edx+0x88]
__declspec(naked) uint32_t __stdcall ZActor_vf375_CallVf34(uint32_t x, uint32_t name, uint32_t outPtr) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x88]
        ret  12
    }
}
// push R ; mov ecx,cls ; (EAX = R) ; call [vt + off]      -- vt = the class object's vtable pointer (read earlier), one stack argument
__declspec(naked) uint32_t __stdcall ZActor_vf375_CallSlot1(uint32_t vt, uint32_t cls, uint32_t r) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0x04]
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZActor_vf375_CallSlot16(uint32_t vt, uint32_t cls, uint32_t r) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0x40]
        ret  12
    }
}
// o->vf33(a, b):   mov eax,o ; mov edx,[eax] ; push b ; push a ; mov ecx,eax ; call [edx+0x84]
__declspec(naked) uint32_t __stdcall ZActor_vf375_CallVf33(uint32_t o, uint32_t a, uint32_t b) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x84]
        ret  12
    }
}
// fld dword [o+0x44] ; fcomp dword [0x0063B874] ; fnstsw ax ; test ah,5 ; jp skip   ->  returns 1 when the jp is NOT taken (the store of 0 must happen), else 0
__declspec(noinline) uint32_t ZActor_vf375_FloatBelowLimit(const void* o) {
    uint32_t r;
    __asm {
        mov   eax, o
        fld   dword ptr [eax + 0x44]
        fcomp dword ptr ds:[0x0063B874]
        fnstsw ax
        test  ah, 5
        setnp al
        movzx eax, al
        mov   r, eax
    }
    return r;
}
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZActor_vf375(void* self, uint32_t entryEax, uint32_t a1) {
    const uint32_t flag = a1 & 0xFFu;
    if (flag != 0u && h2::rd<uint32_t>(self, 0x54B) != 0u) return (entryEax & 0xFFFFFF00u) | flag;

    if (flag == 0u) h2::wr<uint32_t>(self, 0x54B, 0u);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t x = h2::callThis<uint32_t>(0x00422270, eng);
    volatile uint32_t out = 0u;
    const uint32_t r34 = ZActor_vf375_CallVf34(x, A(h2::gaddr(0x0068625C)), A(const_cast<const uint32_t*>(&out)));
    const uint32_t cls = out;
    if (cls == 0u) return r34;
    const uint32_t vt = h2::rd<uint32_t>(P(cls), 0);
    const uint32_t obj9 = h2::vcall<uint32_t>(self, 9);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng2, obj9);
    if (flag == 0u) return ZActor_vf375_CallSlot16(vt, cls, ref);

    const uint32_t rec = ZActor_vf375_CallSlot1(vt, cls, ref);
    h2::wr<uint32_t>(self, 0x54B, rec);
    h2::wr<uint32_t>(P(rec), 0x38, 0x7E967699u);
    h2::wr<uint32_t>(P(rec), 0x3C, 0x7E967699u);
    h2::wr<uint32_t>(P(rec), 0x40, 0x7E967699u);
    h2::wr<uint32_t>(h2::rdp(self, 0x54B), 0x30, h2::rd<uint32_t>(self, 0x54F));
    h2::wr<uint32_t>(h2::rdp(self, 0x54B), 0x34, h2::rd<uint32_t>(self, 0x553));
    h2::wr<uint8_t>(h2::rdp(self, 0x54B), 0x44, 1u);
    if (ZActor_vf375_FloatBelowLimit(h2::rdp(self, 0x08)) != 0u) h2::wr<uint8_t>(h2::rdp(self, 0x54B), 0x44, 0u);
    const uint32_t o = h2::vcall<uint32_t>(self, 9);
    void* const q = h2::rdp(self, 0x54B);
    return ZActor_vf375_CallVf33(o, A(q) + 0xCu, A(q));
}

} // namespace h2::impl
