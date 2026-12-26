// ZParticleController vtable slot 87 -- 0x00446AB0 -- message handler: when the 16-bit message id equals the controller's id word at this+0x28420 (and the message block carries the
// magic 0x12345678), forward the message to this->vf129 together with the engine's value at g_pSysInterface+0x38 (passed twice) and a zeroed 12-byte result buffer. Returns 0.
//
//   uint32_t __thiscall ZParticleController_vf087(ZParticleController* this, uint32_t msgId, uint32_t* msg);        // RET 8; EAX = 0 (`xor eax,eax`, a full write) on every path
//
// uint32_t buf[3] = {0, 0, 0};                                        // the original's 12-byte local (sub esp,0xC), zeroed BEFORE the id compare
// if ((uint16_t)msgId == *(uint16_t*)(this + 0x28420)) {              // cmp ax,word ptr [esi+0x28420]: 16-bit compare
//     if (msg[0] != 0x12345678) {                                     // cmp dword ptr [edi],0x12345678
//         h = [0x006A8C88];                                           // g_pInt3Handler
//         if (h) h(); else INT3;                                      // `call eax` (EAX = h) / INT3 and continue; both resume at the code below
//     }
//     t1 = [[0x006A8C64] + 0x38];                                     // g_pSysInterface (global POINTER, read unchecked); t1 is the stack slot pushed first = the LAST argument
//     vt = [this];                                                    // `mov ebx,[esi]`: the vtable pointer is read HERE and kept in EBX across the next call (not re-read later)
//     // t2: a second stack slot (the original `push ecx`s it, then calls 0x005E5F20 with ECX = &t2 and the address [0x006A8C64]+0x38 [the global is RE-READ]: a __thiscall
//     // copy of one dword, RET 4, that stores *(uint32_t*)([0x006A8C64]+0x38) into t2)
//     thiscall 0x005E5F20(&t2, [0x006A8C64] + 0x38);
//     vt[0x204/4](this, msg[1], &msg[2], buf, t2, t1);                // __thiscall, FIVE stack arguments (RET 0x14, verified in the only vtable: ZParticleController slot 129 = 0x00446B80)
// }
// return 0;
// The two slot-copy temporaries are real stack arguments: a version that passed only three arguments would unbalance the stack. The result of vf129 is ignored (xor eax,eax follows), so no callee-EAX issue.
// Globals: 0x006A8C64 (pointer, read twice), 0x006A8C88 (handler, read only when the magic differs). Unchecked by the lab: what the real 0x00446B80 does with buf (the lab mock writes all 12 bytes
// and the test logs the zeroed contents it sees at entry) and the real 0x005E5F20 (mocked with a scripted store into its destination); the real handler's clobbering of ECX/EDX.
// Verified in the function lab (tests/lab/ZParticleController_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZParticleController_vf087_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
typedef uint32_t(__thiscall* ZParticleController_vf087_Fwd)(void*, uint32_t, void*, void*, uint32_t, uint32_t);
} // namespace

uint32_t __fastcall ZParticleController_vf087(void* self, void* /*edx*/, uint32_t msgId, void* msg) {
    uint32_t buf[3] = {0u, 0u, 0u};
    if (static_cast<uint16_t>(msgId) == h2::rd<uint16_t>(self, 0x28420)) {
        if (h2::rd<uint32_t>(msg, 0) != 0x12345678u) {
            ZParticleController_vf087_Int3Handler(h2::g<uint32_t>(0x006A8C88));
        }
        void* const sys1 = h2::gp(0x006A8C64);
        const uint32_t t1 = h2::rd<uint32_t>(sys1, 0x38);
        void* const sys2 = h2::gp(0x006A8C64);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        uint32_t t2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys1));        // the pushed ECX; overwritten by the copy below
        h2::callThis<uint32_t>(0x005E5F20, &t2, reinterpret_cast<const void*>(static_cast<uintptr_t>(reinterpret_cast<uintptr_t>(sys2) + 0x38u)));
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x204);
        reinterpret_cast<ZParticleController_vf087_Fwd>(static_cast<uintptr_t>(fn))(self, h2::rd<uint32_t>(msg, 4), static_cast<uint8_t*>(msg) + 8, buf, t2, t1);
    }
    return 0u;
}

} // namespace h2::impl
