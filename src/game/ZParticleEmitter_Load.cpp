// ZParticleEmitter::Load -- 0x004B6FC0 -- (zparticleemitter.cpp) save-game reader: clear flag 0x40 of this+8, read the emitter fields from the stream and run the post-load step 0x004B6D90
// with the result of this.vf9().
//
//   uint32_t __thiscall ZParticleEmitter_Load(void* this, void* stream);   // RET 4; EAX = (result of 0x004B6D90 & 0xFFFFFF00) | 1
//
//   this[8] &= 0xFFFFFFBF;
//   r1 = 0x0042BDE0(stream, &this[0x72]);                        // ReadDword into a pointer: __thiscall, one stack argument (RET 4), returns its ECX in full (`mov eax,esi`)
//   r2 = 0x0042BDE0(r1, &this[0x76]);                            // CHAINED: `mov ecx,eax ; call 0x0042BDE0` = the second read uses the object the first call RETURNED
//   0x0042BDE0(stream, &this[0x7A]);  0x0042BDE0(stream, &this[0x7E]);
//   0x0042BE20(stream, &this[0x13E]);                            // ReadByte into a pointer
//   0x0042BDE0(stream, &this[0x82]);
//   v = this.vf9();                                              // slot 9 (0x24) of `this`, no stack argument; EAX AT THE CALL = [this] (the vtable pointer, `mov eax,[esi]`)
//   r = 0x004B6D90(this, v);                                     // thiscall, one stack argument (RET 4); starts with `mov eax,fs:[0]`: always writes EAX
//   return (r & 0xFFFFFF00) | 1;                                 // `mov al,1`
//
// Callee-EAX: the slot-9 result is passed on as an argument (it can only come from EAX), so the call goes through a naked preload thunk (ECX = this, EAX = [this]) and the lab mock is a
// naked pass-through. Receiver of slot 9 = `this` (own class, no stack argument). Unaligned fields. Verified in the function lab (tests/lab/ZParticleEmitter_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method WITHOUT stack arguments that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZParticleEmitter_Load_T0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t ZParticleEmitter_Load_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZParticleEmitter_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDE0, stream, ZParticleEmitter_Load_u32(s + 0x72));
    h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r1)), ZParticleEmitter_Load_u32(s + 0x76));
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZParticleEmitter_Load_u32(s + 0x7A));
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZParticleEmitter_Load_u32(s + 0x7E));
    h2::callThis<uint32_t>(0x0042BE20, stream, ZParticleEmitter_Load_u32(s + 0x13E));
    h2::callThis<uint32_t>(0x0042BDE0, stream, ZParticleEmitter_Load_u32(s + 0x82));
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 9u * 4u);
    const uint32_t v = ZParticleEmitter_Load_T0(fn, ZParticleEmitter_Load_u32(self), vt);
    const uint32_t r = h2::callThis<uint32_t>(0x004B6D90, self, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
