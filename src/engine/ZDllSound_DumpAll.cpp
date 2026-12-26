// ZDllSound_DumpAll -- 0x005EEAE0 -- sound.cpp (PS2 twin ZDllSound::DumpAll, string match high): report six (value, value, name) triples of the sound engine's property block through the
// virtual dump method of `this` (slot 100): for i = 0..5 the call is  this.vf100(rec[0x18 + 4*i], rec[4*i], <name string i>), rec = blk + [blk] with blk = [this+0x4A04].
//
//   uint32_t __thiscall ZDllSound_DumpAll(void* this);       // plain RET, no stack argument (ECX = this)
//
//   blk = [this+0x4A04]; rec = blk + [blk];                   // rec read once, the fields are re-read from rec before every call (mocks may change memory)
//   vf100(this, rec[0x18], rec[0x00], 0x00689E90);            // call [vt+0x190], three stack arguments pushed 0x689E90, [rec+0], [rec+0x18]; the callee pops them (PS2 twin: this + 3 arguments)
//   vf100(this, rec[0x1C], rec[0x04], 0x00683624);
//   vf100(this, rec[0x20], rec[0x08], 0x0069CE58);
//   vf100(this, rec[0x24], rec[0x0C], 0x0069CE4C);
//   vf100(this, rec[0x28], rec[0x10], 0x0069CE38);
//   return vf100(this, rec[0x2C], rec[0x14], 0x0069CE30);     // EAX = the result of the LAST call
//
// vtable slot: 0x190 / 4 = 100; the receiver's vtable (a ZDllSound class, 0x00661xxx range) is not in data/vtables_raw.json: receiver unknown slot 100 (the three-argument shape comes from the
// PS2 twin and the push count; the pop count of the real target was not read). Callee-EAX rule: the last call goes through a naked preload thunk (EAX = the vtable pointer at the call, like the
// original: `mov eax,[edi]` before the pushes); the first five results are ignored.
// Verified in the function lab (tests/lab/ZDllSound_DumpAll.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; push c ; push b ; push a ; call [eax+0x190]   (EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall DumpAll_Call100(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0x190]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZDllSound_DumpAll(void* self, void* /*edx*/) {
    void* const blk = h2::rdp(self, 0x4A04);
    uint8_t* const rec = reinterpret_cast<uint8_t*>(blk) + h2::rd<uint32_t>(blk, 0);
    uint32_t b = h2::rd<uint32_t>(rec, 0x00);
    uint32_t a = h2::rd<uint32_t>(rec, 0x18);
    h2::vcall<uint32_t>(self, 100, a, b, 0x00689E90u);
    b = h2::rd<uint32_t>(rec, 0x04);
    a = h2::rd<uint32_t>(rec, 0x1C);
    h2::vcall<uint32_t>(self, 100, a, b, 0x00683624u);
    b = h2::rd<uint32_t>(rec, 0x08);
    a = h2::rd<uint32_t>(rec, 0x20);
    h2::vcall<uint32_t>(self, 100, a, b, 0x0069CE58u);
    b = h2::rd<uint32_t>(rec, 0x0C);
    a = h2::rd<uint32_t>(rec, 0x24);
    h2::vcall<uint32_t>(self, 100, a, b, 0x0069CE4Cu);
    b = h2::rd<uint32_t>(rec, 0x10);
    a = h2::rd<uint32_t>(rec, 0x28);
    h2::vcall<uint32_t>(self, 100, a, b, 0x0069CE38u);
    b = h2::rd<uint32_t>(rec, 0x14);
    a = h2::rd<uint32_t>(rec, 0x2C);
    return DumpAll_Call100(self, a, b, 0x0069CE30u);
}

} // namespace h2::impl
