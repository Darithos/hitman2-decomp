// ZHITMAN2_vf396 -- 0x00520B30 -- zhitman2.cpp (ZHITMAN2 vtable 0x00658B60 slot 396; Ghidra calls it GetAnims): looks up Hitman's own animations by name and stores each handle in a field of this.
//   57 lookups through this->vf130(name) ([[this]+0x208]) and this->vf206(name) ([[this]+0x338]), each result stored at its field (+0xDC0 ... +0xF28, one unaligned at +0x279),
//   plus one this->vf363(&this->field_ED0) ([[this]+0x5AC]) between them (result unused).
//
//   uint32_t __thiscall ZHITMAN2_vf396(void* this);        // plain RET, no stack arguments; EAX = the result of the last call (vf206("..." 0x0068F94C))
//
// Callee-EAX: every lookup result is stored AND reaches the next call as its entry EAX (`mov edx,[esi] ; call [edx+..]` calls enter with the previous result, `mov eax,[esi]` calls
// with the vtable pointer), and the last call's result is the function's EAX. So every call goes through the naked thunk V1, which enters the slot with the original's EAX; the lab mocks
// are naked pass-throughs that sometimes return their entry EAX (whole or partly).
// Pop counts (receiver = this, class ZHITMAN2, vtable 0x00658B60 stored by its constructor; no subclass in data/classes.json): slot 130 = 0x0047C630 (RET 4), slot 206 = 0x00471680
// (`mov eax,[ecx] ; jmp [eax+0x208]`, i.e. slot 130: RET 4), slot 363 = 0x0045C320 (RET 4). The frame gives only the sum (no ESP-relative read after any call; POP EDI / POP ESI / RET
// at the end balance only when the 58 calls together pop the 58 pushed dwords), the split is from those RET n.
// Straight-line call list: script draft + hand review against the .asm.
// Verified in the function lab (tests/lab/ZHITMAN2_vf396.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push a ; call [edx+off]    (one stack argument, the callee pops it)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf396_V1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf396(void* self, void* /*edx*/) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    auto vt = [&]() { return h2::rd<uint32_t>(self, 0); };                                         // mov eax,[esi]: EAX = the vtable pointer at the call
    auto at = [&](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + off)); };
    auto V1 = [](void* obj, uint32_t off, uint32_t a, uint32_t eaxIn) { return ZHITMAN2_vf396_V1(obj, off, a, eaxIn); };
    uint32_t r;
    r = V1(self, 0x208, 0x0068FCECu, vt());   // 00520B3B
    h2::wr<uint32_t>(self, 0xDC0, r);
    r = V1(self, 0x208, 0x0068FCD8u, r);   // 00520B50
    h2::wr<uint32_t>(self, 0xDC4, r);
    r = V1(self, 0x208, 0x0068FCCCu, vt());   // 00520B65
    h2::wr<uint32_t>(self, 0xDB0, r);
    r = V1(self, 0x208, 0x0068FCC0u, r);   // 00520B7A
    h2::wr<uint32_t>(self, 0xDCC, r);
    r = V1(self, 0x208, 0x0068FCB0u, vt());   // 00520B8F
    h2::wr<uint32_t>(self, 0xDD0, r);
    r = V1(self, 0x208, 0x0068FCA0u, r);   // 00520BA4
    h2::wr<uint32_t>(self, 0xDD4, r);
    r = V1(self, 0x208, 0x0068FC94u, vt());   // 00520BB9
    h2::wr<uint32_t>(self, 0xDD8, r);
    r = V1(self, 0x208, 0x0068E180u, r);   // 00520BCE
    h2::wr<uint32_t>(self, 0xDDC, r);
    r = V1(self, 0x208, 0x0068E170u, vt());   // 00520BE3
    h2::wr<uint32_t>(self, 0xDE0, r);
    r = V1(self, 0x208, 0x0068FC80u, r);   // 00520BF8
    h2::wr<uint32_t>(self, 0xDE4, r);
    r = V1(self, 0x208, 0x0068FCA0u, vt());   // 00520C0D
    h2::wr<uint32_t>(self, 0xDE8, r);
    r = V1(self, 0x208, 0x0068FC70u, r);   // 00520C22
    h2::wr<uint32_t>(self, 0xDEC, r);
    r = V1(self, 0x208, 0x0068FC64u, vt());   // 00520C37
    h2::wr<uint32_t>(self, 0xDC8, r);
    r = V1(self, 0x208, 0x0068FC54u, r);   // 00520C4C
    h2::wr<uint32_t>(self, 0xE50, r);
    r = V1(self, 0x208, 0x0068FC44u, vt());   // 00520C61
    h2::wr<uint32_t>(self, 0xE54, r);
    r = V1(self, 0x208, 0x0068FC38u, r);   // 00520C76
    h2::wr<uint32_t>(self, 0xE58, r);
    r = V1(self, 0x208, 0x0068FC28u, vt());   // 00520C8B
    h2::wr<uint32_t>(self, 0xE5C, r);
    r = V1(self, 0x208, 0x0068FC18u, r);   // 00520CA0
    h2::wr<uint32_t>(self, 0xE60, r);
    r = V1(self, 0x208, 0x0068FC08u, vt());   // 00520CB5
    h2::wr<uint32_t>(self, 0xE64, r);
    r = V1(self, 0x208, 0x0068FBF8u, r);   // 00520CCA
    h2::wr<uint32_t>(self, 0xE68, r);
    r = V1(self, 0x208, 0x0068FBE4u, vt());   // 00520CDF
    h2::wr<uint32_t>(self, 0xE6C, r);
    r = V1(self, 0x208, 0x0068FBDCu, r);   // 00520CF4
    h2::wr<uint32_t>(self, 0xDB8, r);
    r = V1(self, 0x338, 0x0068FBCCu, vt());   // 00520D09
    h2::wr<uint32_t>(self, 0xF10, r);
    r = V1(self, 0x338, 0x0068FBB8u, r);   // 00520D24
    h2::wr<uint32_t>(self, 0xED0, r);
    r = V1(self, 0x338, 0x0068FBA8u, vt());   // 00520D35
    h2::wr<uint32_t>(self, 0xEEC, r);
    r = V1(self, 0x208, 0x0068FB94u, r);   // 00520D4A
    h2::wr<uint32_t>(self, 0xEE8, r);
    r = V1(self, 0x5AC, at(0xED0), vt());   // 00520D5B  this->vf363(&field_ED0), result only reaches the next call's EAX
    r = V1(self, 0x208, 0x0068FB7Cu, r);   // 00520D6A
    h2::wr<uint32_t>(self, 0xE28, r);
    r = V1(self, 0x338, 0x0068FB6Cu, vt());   // 00520D7F
    h2::wr<uint32_t>(self, 0xDA4, r);
    r = V1(self, 0x338, 0x0068FB5Cu, r);   // 00520D94
    h2::wr<uint32_t>(self, 0xDA8, r);
    r = V1(self, 0x338, 0x0068FB4Cu, vt());   // 00520DA9
    h2::wr<uint32_t>(self, 0xDAC, r);
    r = V1(self, 0x208, 0x0068FB3Cu, r);   // 00520DBE
    h2::wr<uint32_t>(self, 0xE40, r);
    r = V1(self, 0x208, 0x0068FB24u, vt());   // 00520DD3
    h2::wr<uint32_t>(self, 0xE44, r);
    r = V1(self, 0x208, 0x0068FB10u, r);   // 00520DE8
    h2::wr<uint32_t>(self, 0xE48, r);
    r = V1(self, 0x208, 0x0068FAFCu, vt());   // 00520DFD
    h2::wr<uint32_t>(self, 0xF88, r);
    r = V1(self, 0x208, 0x0068FAE4u, r);   // 00520E12
    h2::wr<uint32_t>(self, 0xE30, r);
    r = V1(self, 0x208, 0x0068FAD4u, vt());   // 00520E27
    h2::wr<uint32_t>(self, 0xDF0, r);
    r = V1(self, 0x338, 0x00687AB0u, r);   // 00520E3C
    h2::wr<uint32_t>(self, 0x279, r);      // unaligned field, as in the original
    r = V1(self, 0x338, 0x0068F93Cu, vt());   // 00520E51
    h2::wr<uint32_t>(self, 0xE4C, r);
    r = V1(self, 0x338, 0x0068FAC8u, r);   // 00520E66
    h2::wr<uint32_t>(self, 0xE14, r);
    r = V1(self, 0x338, 0x0068FAB4u, vt());   // 00520E7B
    h2::wr<uint32_t>(self, 0xE18, r);
    r = V1(self, 0x338, 0x0068FA9Cu, r);   // 00520E90
    h2::wr<uint32_t>(self, 0xE1C, r);
    r = V1(self, 0x338, 0x0068FA88u, vt());   // 00520EA5
    h2::wr<uint32_t>(self, 0xE20, r);
    r = V1(self, 0x338, 0x0068FA78u, r);   // 00520EBA
    h2::wr<uint32_t>(self, 0xE34, r);
    r = V1(self, 0x338, 0x0068FA68u, vt());   // 00520ECF
    h2::wr<uint32_t>(self, 0xE38, r);
    r = V1(self, 0x338, 0x0068FA58u, r);   // 00520EE4
    h2::wr<uint32_t>(self, 0xE3C, r);
    r = V1(self, 0x338, 0x0068FA88u, vt());   // 00520EF9
    h2::wr<uint32_t>(self, 0xF04, r);
    r = V1(self, 0x338, 0x0068FA48u, r);   // 00520F0E
    h2::wr<uint32_t>(self, 0xF08, r);
    r = V1(self, 0x338, 0x0068FA30u, vt());   // 00520F23
    h2::wr<uint32_t>(self, 0xF0C, r);
    r = V1(self, 0x208, 0x0068FA1Cu, r);   // 00520F38
    h2::wr<uint32_t>(self, 0xDB4, r);
    r = V1(self, 0x208, 0x0068FA10u, vt());   // 00520F4D
    h2::wr<uint32_t>(self, 0xE00, r);
    r = V1(self, 0x208, 0x0068E144u, r);   // 00520F62
    h2::wr<uint32_t>(self, 0xE04, r);
    r = V1(self, 0x208, 0x0068F9FCu, vt());   // 00520F77
    h2::wr<uint32_t>(self, 0xE08, r);
    r = V1(self, 0x208, 0x0068F9E4u, r);   // 00520F8C
    h2::wr<uint32_t>(self, 0xE0C, r);
    r = V1(self, 0x208, 0x0068F9D4u, vt());   // 00520FA1
    h2::wr<uint32_t>(self, 0xDFC, r);
    r = V1(self, 0x208, 0x0068F9C0u, r);   // 00520FB6
    h2::wr<uint32_t>(self, 0xDF8, r);
    r = V1(self, 0x208, 0x0068F9ACu, vt());   // 00520FCB
    h2::wr<uint32_t>(self, 0xDF4, r);
    r = V1(self, 0x208, 0x0068F99Cu, r);   // 00520FE0
    h2::wr<uint32_t>(self, 0xE24, r);
    r = V1(self, 0x208, 0x0068F98Cu, vt());   // 00520FF5
    h2::wr<uint32_t>(self, 0xE10, r);
    r = V1(self, 0x208, 0x0068F984u, r);   // 0052100A
    h2::wr<uint32_t>(self, 0xE2C, r);
    r = V1(self, 0x338, 0x006867C8u, vt());   // 0052101F
    h2::wr<uint32_t>(self, 0xEA0, r);
    r = V1(self, 0x338, 0x0068F970u, r);   // 00521034
    h2::wr<uint32_t>(self, 0xE70, r);
    r = V1(self, 0x338, 0x0068F95Cu, vt());   // 00521049
    h2::wr<uint32_t>(self, 0xE88, r);
    r = V1(self, 0x338, 0x0068FB3Cu, r);   // 0052105E
    h2::wr<uint32_t>(self, 0xEB8, r);
    r = V1(self, 0x338, 0x0068F94Cu, vt());   // 00521073
    h2::wr<uint32_t>(self, 0xF28, r);
    return r;                               // EAX = the last call's result
}

} // namespace h2::impl
