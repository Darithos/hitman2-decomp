// ZActor vtable slot 376 -- 0x0046A0E0 -- build a 0x2C-byte event record from the caller's 0x24-byte parameter block (plus a numeric field converted from a float, a type code mapped through a
// jump table, and a heap copy of a string obtained from the actor) and send it through virtual slot 70.
//
//   uint32_t __thiscall ZActor_vf376(ZActor* this, ParamBlock* p);        // RET 4; EAX = the result of the slot-70 call (see below)
//
// eng = [[0x006A8C64]+0x98] (g_pSysInterface -> engine data base)
//   0x00424330(eng, p->f18)                                  // GeomRefToPtr, RET 4, result IGNORED (EAX is reloaded at once)
//   rec[7] = p->f18 (re-read AFTER that call)
//   out = (the dword that sat in the original's argument slot, i.e. the value of p: only the LOW BYTE is overwritten by the callee)
//   this->vf217(&out, p, p+0x0C)                             // call [[this]+0x364] (vtable read after the 0x00424330 call), 3 stack args (RET 12); writes a type code byte into *out
//   flag = (byte) p->f20 != 0 (read AFTER vf217)
//   ST0 = flag ? this->0x00484990(out /*the full dword; the callee reads its low byte*/) * p->f1c : p->f1c      // 0x00484990: thiscall RET 4, returns a float in ST0; FMUL / FLD read p->f1c AFTER the call
//   r = 0x005A145C()                                         // __ftol: truncates ST0 (pops it), result in EAX (and EDX); executed for real
//   code = table[(byte)out - 1]  (out = 0 or > 9 -> 0):  out 1->2, 2->1, 3->0, 4->0, 5->3, 6->5, 7->0, 8->4, 9->6                     // the original's 9-entry jump table
//   rec[0..5] = p->f0 .. p->f14 (six dwords, read at the end), rec[6] = r, rec[7] = p->f18 (above), rec[8] = heap copy of the string, rec[9] = 0, rec[10] = code
//   s = this->vf272(&out, (r > 0x32) /*bool in the low byte, see below*/, 0)      // call [[this]+0x440] (vtable re-read), 3 stack args (RET 12), E = vtable; s = char*
//   n = strlen(s) + 1 (repne scasb);  rec[8] = 0x004DFA10(n) (cdecl allocator, E = 0);  copy s including the NUL into it (byte loop, source re-read as it goes)
//   return this->vf70(*(uint16_t*)(this+0x52D), &rec, 0)     // call [[this]+0x118] (vtable re-read), 3 stack args (RET 12), E = vtable; the result is the function's EAX
//
// EAX AT THE RET: the result of the slot-70 call untouched (ZGEOM_vf070 family target, any subclass override): the callee may return without writing all of EAX, handing back the vtable pointer it
// was called with (callee-EAX rule): the call goes through a naked preload thunk with EAX = the vtable pointer, ECX = this. The slot-272 call (a char* result that is dereferenced) and the allocator
// (result stored, EAX = 0 at the call) get thunks with the same EAX discipline.
// x87: the 0x00484990 call + FMUL/FLD + __ftol call are ONE naked helper doing the original's own instruction sequence (the float result of 0x00484990 stays in ST0 at full precision until FMUL, the product
// goes straight into __ftol) so every precision control behaves as in the original (test at FNLAB_PC=24/53/64).
// Locals: the original passes the address of its own argument slot (a1, `lea eax,[esp+0x48]`) as the out parameter of slots 217 / 272; we pass a local dword initialised with the value that slot held (p).
// The 12-byte pushed bool of the slot-272 call is `setg dl; mov [tmp],dl; mov ecx,[tmp]` in the original: its UPPER THREE BYTES are uninitialised stack garbage. We push 0 there (the real callees
// read only the low byte: ZLNKWHANDS_vf272 / ZTRACKLNKHM2_vf272 use `mov al,[esp+..]`). The record (0x2C bytes in the original's frame) is a local array of 0x40 bytes here.
// Unchecked by the lab: the real vtable targets (217 / 272 / 70 and 0x00484990 / allocator are mocked), the garbage upper bytes of the bool, NULL / huge strings.
// Verified in the function lab (tests/lab/ZActor_vf376.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ECX = ecxv, EAX = eaxIn at the call, three stack arguments, callee pops them (thiscall RET 12)
__declspec(naked) uint32_t __stdcall Act376_CallE3(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
// cdecl callee with one stack argument (the caller pops it), EAX = eaxIn at the call
__declspec(naked) uint32_t __stdcall Act376_CallC1(uint32_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        push dword ptr [esp + 12]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
// if (flag) { push outv; ecx = self; call fnA; fmul dword ptr [pf1c] } else { fld dword ptr [pf1c] };  call fnFtol;  returns EAX of __ftol (ST0 stays live from the first load to the conversion)
__declspec(naked) uint32_t __stdcall Act376_Calc(uint32_t self, uint32_t outv, uint32_t pf1c, uint32_t flag, uint32_t fnA, uint32_t fnFtol) {
    __asm {
        mov  ecx, [esp + 4]
        cmp  dword ptr [esp + 16], 0
        je   L_nocall
        push dword ptr [esp + 8]
        call dword ptr [esp + 24]
        mov  edx, [esp + 12]
        fmul dword ptr [edx]
        jmp  L_cvt
    L_nocall:
        mov  edx, [esp + 12]
        fld  dword ptr [edx]
    L_cvt:
        call dword ptr [esp + 24]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZActor_vf376(void* self, void* /*edx*/, void* pp) {
    uint8_t* const p = static_cast<uint8_t*>(pp);
    const uint32_t me = A(self);
    const uint32_t f18a = rd<uint32_t>(p, 0x18);
    h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), f18a);
    const uint32_t rec7 = rd<uint32_t>(p, 0x18);
    const void* const vt = rdp(self, 0);
    uint32_t outbuf[4] = {A(pp), 0u, 0u, 0u};                           // the original's argument slot (value p), only its low byte is written by the callee
    reinterpret_cast<uint32_t(__thiscall*)(void*, void*, void*, void*)>(static_cast<uintptr_t>(rd<uint32_t>(vt, 0x364)))(self, outbuf, pp, p + 0x0C);
    const uint32_t flag = (rd<uint8_t>(p, 0x20) != 0u) ? 1u : 0u;
    const uint32_t outv = *reinterpret_cast<volatile uint32_t*>(outbuf);
    const uint32_t r = Act376_Calc(me, outv, A(p + 0x1C), flag, h2::resolveCall(0x00484990), h2::resolveCall(0x005A145C));
    const uint32_t i = static_cast<uint32_t>(*reinterpret_cast<volatile uint8_t*>(outbuf)) - 1u;          // movzx ecx,byte [..] ; dec ecx ; cmp ecx,8 ; ja default
    uint32_t code = 0u;
    switch (i) {                                                         // the 9-entry jump table at 0x0046A230
        case 0: code = 2u; break;
        case 1: code = 1u; break;
        case 2: code = 0u; break;
        case 3: code = 0u; break;
        case 4: code = 3u; break;
        case 5: code = 5u; break;
        case 6: code = 0u; break;
        case 7: code = 4u; break;
        case 8: code = 6u; break;
        default: code = 0u; break;
    }
    const void* const vt2 = rdp(self, 0);
    const uint32_t sFlag = (static_cast<int32_t>(r) > 0x32) ? 1u : 0u;
    const uint32_t s = Act376_CallE3(rd<uint32_t>(vt2, 0x440), me, A(vt2), A(outbuf), sFlag, 0u);
    const volatile uint8_t* sp = reinterpret_cast<const volatile uint8_t*>(static_cast<uintptr_t>(s));
    uint32_t n = 0u;
    while (sp[n] != 0u) ++n;                                            // repne scasb: ecx = ~ecx = length + 1
    ++n;
    const uint32_t copy = Act376_CallC1(h2::resolveCall(0x004DFA10), 0u, n);
    {
        const volatile uint8_t* src = sp;
        volatile uint8_t* dst = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(copy));
        uint8_t ch;
        do {                                                            // mov al,[ecx]; inc ecx; mov [edx],al; inc edx; test al,al; jnz
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0u);
    }
    uint32_t rec[16];
    rec[5] = rd<uint32_t>(p, 0x14);
    rec[4] = rd<uint32_t>(p, 0x10);
    rec[3] = rd<uint32_t>(p, 0x0C);
    rec[2] = rd<uint32_t>(p, 0x08);
    rec[1] = rd<uint32_t>(p, 0x04);
    const uint32_t id = rd<uint16_t>(self, 0x52D);
    rec[0] = rd<uint32_t>(p, 0x00);
    rec[6] = r;
    rec[7] = rec7;
    rec[8] = copy;
    rec[9] = 0u;
    rec[10] = code;
    const void* const vt3 = rdp(self, 0);
    return Act376_CallE3(rd<uint32_t>(vt3, 0x118), me, A(vt3), id, A(rec), 0u);
}

} // namespace h2::impl
