// ZSIGTE_Init -- 0x004A23C0 -- sigtecon.cpp: initialise a SIGTE controller from a property reader: read five values, set the defaults of the state fields, then run the two setup calls.
//
//   uint32_t __thiscall ZSIGTE_Init(void* this, uint32_t a1, void* reader);   // RET 8; a1 (the FIRST stack argument) is never read; the reader is the SECOND one ([esp+0x14] after the three pushes),
//                                                                             // and the original spills the float it reads into that slot: "writes own arg slot" (callee pops: harmless)
//
//   r1 = 0x005C1430(reader) ; [this+0x7C] = r1;  r2 = 0x005C1330(reader);  f = 0x005C1240(reader)   (float in ST0, FSTP to a stack slot);
//   [this+0xE9] = 0x005C1430(reader);  [this+0xED] = 0x005C1430(reader);          (all four reader calls: __thiscall, ECX = reader, no stack arguments, RET 0; each writes EAX at its start)
//   this->vt[33]();                                                              // call [eax+0x84], no args, result ignored
//   [this+0x89] = r2;  [this+0xE5] = 0;  [this+0x8D] = f * f (FLD f ; FMUL f ; FSTP);  [this+0xFC] = 0;  [this+0x9F] = [this+0xA3] = 3;
//   [this+0xB5 / 0xB9 / 0xBD / 0xC1 / 0xC5 / 0xC9] = 0;  [this+0x74] = 1;  byte [this+0x84] = 1;  [this+0x85] = [this+0x93] = [this+0x97] = [this+0x9B] = 0;
//   0x004A2730(this)  (__thiscall, no args);  rb = 0x004A26B0(this, [this+0xE9])  (__thiscall, one argument, RET 4);
//   obj = [this+0x6E];  byte [this+0xFB] = 0;  al = obj->vt[115](0x0010002E)   (call [edx+0x1CC], one argument: entered with EAX = rb, the result of 0x004A26B0);
//   if (al) { obj = [this+0x6E] (re-read); obj->vt[48](0) }   (call [eax+0xC0], one argument, entered with EAX = obj's vtable pointer);
//   return EAX of the LAST virtual call (the AL test does not change EAX): slot 115's when AL == 0, else slot 48's.
//
// EAX (R1) / callee-EAX: both virtual calls are entered through preload thunks with the original's EAX (rb / the vtable pointer) and their result is returned in full. Slot 33 of this and slots 115 / 48
// of [this+0x6E] (a loaded pointer: receiver unknown) take 0 / 1 / 1 stack arguments (arities from the call sites, not from slot targets). The float product uses the same FLD / FMUL / FSTP as the original
// (the product of two floats is exact in a double, so the 24- and 53-bit precision controls agree).
// Convention from the asm only (ECX = this first; RET 8); no direct caller checked. pad: none.
// Verified in the function lab (tests/lab/ZSIGTE_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, eaxIn ; push arg ; call [[ecx] + byteOff]   (a virtual method with ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall ZSIGTE_Init_Vcall1Eax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  edx, [edx]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSIGTE_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* reader) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x7C, r1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1330, reader);
    const float f = h2::callThis<float>(0x005C1240, reader);
    h2::wr<uint32_t>(self, 0xE9, h2::callThis<uint32_t>(0x005C1430, reader));
    h2::wr<uint32_t>(self, 0xED, h2::callThis<uint32_t>(0x005C1430, reader));
    h2::vcall<uint32_t>(self, 33);                                            // vtable slot 33 (call [eax+0x84])
    const float sq = f * f;
    h2::wr<uint32_t>(self, 0x89, r2);
    h2::wr<uint32_t>(self, 0xE5, 0);
    h2::wr<float>(self, 0x8D, sq);
    h2::wr<uint32_t>(self, 0xFC, 0);
    h2::wr<uint32_t>(self, 0x9F, 3);
    h2::wr<uint32_t>(self, 0xA3, 3);
    h2::wr<uint32_t>(self, 0xB5, 0);
    h2::wr<uint32_t>(self, 0xB9, 0);
    h2::wr<uint32_t>(self, 0xBD, 0);
    h2::wr<uint32_t>(self, 0xC1, 0);
    h2::wr<uint32_t>(self, 0xC5, 0);
    h2::wr<uint32_t>(self, 0xC9, 0);
    h2::wr<uint32_t>(self, 0x74, 1);
    h2::wr<uint8_t>(self, 0x84, 1);
    h2::wr<uint32_t>(self, 0x85, 0);
    h2::wr<uint32_t>(self, 0x93, 0);
    h2::wr<uint32_t>(self, 0x97, 0);
    h2::wr<uint32_t>(self, 0x9B, 0);
    h2::callThis<uint32_t>(0x004A2730, self);
    const uint32_t rb = h2::callThis<uint32_t>(0x004A26B0, self, h2::rd<uint32_t>(self, 0xE9));
    void* obj = h2::rdp(self, 0x6E);
    h2::wr<uint8_t>(self, 0xFB, 0);
    uint32_t r = ZSIGTE_Init_Vcall1Eax(obj, 0x1CC, 0x0010002Eu, rb);
    if ((r & 0xFF) != 0) {
        obj = h2::rdp(self, 0x6E);
        r = ZSIGTE_Init_Vcall1Eax(obj, 0xC0, 0u, h2::rd<uint32_t>(obj, 0));
    }
    return r;
}

} // namespace h2::impl
