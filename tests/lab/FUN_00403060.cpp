// Differential test: FUN_00403060 (0x00403060) against the original code. TRUE REGISTER CONVENTION: ECX = code address, EDX = number of context lines; plain RET, no stack args.
// The original is called through a naked thunk that loads ECX and EDX.
// LIMIT: no real API runs: the IAT dwords (in the lab's private image copy) of CreateFileA 0x0063B1A0, GetFileSize 0x0063B04C, GetProcessHeap 0x0063B048, HeapAlloc 0x0063B044,
// ReadFile 0x0063B03C, HeapFree 0x0063B038, CloseHandle 0x0063B1A4, GetModuleFileNameA 0x0063B194 (all __stdcall, mocks pop the same dwords) and wsprintfA 0x0063B270 (__cdecl variadic)
// are patched with logging mocks and restored; no file is opened, no heap block allocated or freed. The .bss function pointer [0x006A5418] (SymGetLineFromAddr, __stdcall 4 args) is a
// declared global pointed at a mock that fills the IMAGEHLP_LINE (LineNumber +8, FileName +0xC) and returns 0 / 1.
// Direct callees: 0x00402A40 (log printf: `jmp [0x006A5850]`, __cdecl variadic; the mock reads 0 / 3 / 1 more args depending on the format: the dump title, the "(line %d to %d)"
// format, or a wsprintfA-made format (logged by content hash: it lives in the function's frame)); 0x00402A50 (__cdecl, no args, reads no ECX: its first instructions are
// `sub esp ; push esi ; push edi ; push imm ; call [IAT]`); 0x00402A10 (__thiscall on the module path buffer, plain RET: returns the buffer + a scripted offset; logs the buffer's
// content hash, its address is a stack address); 0x005A0ED0 strchr (__cdecl: returns the real strchr result, or null on some calls); tail target 0x00402C70 (plain RET, no args):
// a NAKED pass-through mock that logs its entry EAX and returns it / AL replaced / random (callee-EAX rule).
// Stack buffers passed to mocks (FileName of the second open, wsprintfA output, the module path) are logged by content (FNV hash), never by address.
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00403060.cpp"

namespace {
uint8_t* stu_3060_text = nullptr;
uint8_t* stu_3060_path1 = nullptr;
uint8_t* stu_3060_path2 = nullptr;
uint32_t stu_3060_symCalls = 0;
struct stu_3060_Patch {
    uintptr_t slot; uint32_t old;
    stu_3060_Patch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~stu_3060_Patch() { memcpy((void*)slot, &old, 4); }
};
uint32_t stu_3060_hash(const void* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 16777619u;
    return h;
}
uint32_t stu_3060_strHash(uint32_t p) { const char* s = (const char*)(uintptr_t)p; return stu_3060_hash(s, strlen(s)); }
uint32_t __stdcall stu_3060_Sym(uint32_t hp, uint32_t addr, uint32_t pDisp, uint32_t pLine) {
    lab::rec(0x006A5418, nullptr, hp, addr, lab::get32((void*)(uintptr_t)pLine, 0));
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) return 0;
    lab::put32((void*)(uintptr_t)pDisp, 0, lab::ret32());
    lab::put32((void*)(uintptr_t)pLine, 8, 1u + lab::ret32() % 12u);
    lab::putp((void*)(uintptr_t)pLine, 0xC, stu_3060_symCalls++ == 0 ? stu_3060_path1 : stu_3060_path2);
    return 1;
}
uint32_t __stdcall stu_3060_CreateFile(uint32_t name, uint32_t a, uint32_t b, uint32_t c2, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x0063B1A0, nullptr, stu_3060_strHash(name), name == (uint32_t)(uintptr_t)stu_3060_path1, a, b, c2, d, e, f);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0xFFFFFFFFu : (r | 0x10u);
}
uint32_t __stdcall stu_3060_GetFileSize(uint32_t h, uint32_t p) { lab::rec(0x0063B04C, nullptr, h, p); const uint32_t r = lab::ret32(); return (r % 8u) == 0 ? 0xFFFFFFFFu : 0x200u; }
uint32_t __stdcall stu_3060_GetProcessHeap() { lab::rec(0x0063B048, nullptr); return lab::ret32(); }
uint32_t __stdcall stu_3060_HeapAlloc(uint32_t hh, uint32_t fl, uint32_t sz) {
    lab::rec(0x0063B044, nullptr, hh, fl, sz);
    return (lab::ret32() % 8u) == 0 ? 0u : (uint32_t)(uintptr_t)stu_3060_text;
}
uint32_t __stdcall stu_3060_ReadFile(uint32_t h, uint32_t buf, uint32_t sz, uint32_t pRead, uint32_t ovl) {
    lab::rec(0x0063B03C, nullptr, h, buf, sz, ovl);
    lab::put32((void*)(uintptr_t)pRead, 0, lab::ret32());
    return (lab::ret32() % 8u) == 0 ? 0u : 1u;
}
uint32_t __stdcall stu_3060_HeapFree(uint32_t hh, uint32_t fl, uint32_t p) { lab::rec(0x0063B038, nullptr, hh, fl, p); return lab::ret32(); }
uint32_t __stdcall stu_3060_CloseHandle(uint32_t h) { lab::rec(0x0063B1A4, nullptr, h); return lab::ret32(); }
uint32_t __stdcall stu_3060_GetModuleFileName(uint32_t hm, uint32_t buf, uint32_t sz) {
    static const char* const names[] = {"C:\\Games\\H2\\hitman2.exe", "D:/x/y.exe", "h2.exe", "C:\\a\\b\\c\\d\\e.exe"};
    const char* const s = names[lab::ret32() % 4u];
    lab::rec(0x0063B194, nullptr, hm, sz);
    memcpy((void*)(uintptr_t)buf, s, strlen(s) + 1);
    return (uint32_t)strlen(s);
}
uint32_t __cdecl stu_3060_Wsprintf(uint32_t buf, uint32_t fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    const uint32_t len = va_arg(ap, uint32_t);
    va_end(ap);
    lab::rec(0x0063B270, nullptr, fmt, len);
    char* const o = (char*)(uintptr_t)buf;
    const int n = 1 + (int)(lab::ret32() % 20u);
    for (int i = 0; i < n; ++i) o[i] = (char)('A' + (len + i) % 26);
    o[n] = 0;
    return (uint32_t)n;
}
uint32_t __cdecl stu_3060_Log(uint32_t fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (fmt == 0x00680BF4u) {
        lab::rec(0x00402A40, nullptr, fmt);
    } else if (fmt == 0x00680BD4u) {
        const uint32_t a = va_arg(ap, uint32_t), b = va_arg(ap, uint32_t), c2 = va_arg(ap, uint32_t);
        lab::rec(0x00402A40, nullptr, fmt, a, b, c2);
    } else {
        const uint32_t a = va_arg(ap, uint32_t);
        lab::rec(0x00402A40, nullptr, stu_3060_strHash(fmt), a);
    }
    va_end(ap);
    return lab::ret32();
}
uint32_t __cdecl stu_3060_Init() { lab::rec(0x00402A50, nullptr); return lab::ret32(); }
uint32_t __fastcall stu_3060_Cut(void* s, void*) {
    const uint32_t k = lab::ret32() % 0x18u;
    lab::rec(0x00402A10, nullptr, stu_3060_strHash((uint32_t)(uintptr_t)s), k);
    return (uint32_t)(uintptr_t)s + k;
}
uint32_t __cdecl stu_3060_Strchr(uint32_t s, uint32_t ch) {
    lab::rec(0x005A0ED0, nullptr, s, ch);
    if ((lab::ret32() % 24u) == 0) return 0;
    return (uint32_t)(uintptr_t)strchr((const char*)(uintptr_t)s, (int)(ch & 0xFF));
}
uint32_t __cdecl stu_3060_TailH(uint32_t eaxIn) {
    lab::rec(0x00402C70, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stu_3060_Tail() {
    __asm {
        push eax
        call stu_3060_TailH
        add  esp, 4
        ret
    }
}
// calls the original with ECX = addr, EDX = n
__declspec(naked) uint32_t __stdcall stu_3060_CallOrig(uint32_t /*addr*/, uint32_t /*n*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, 0x00403060
        call eax
        ret  8
    }
}
} // namespace

LAB_TEST(0x00403060, 731, FUN_00403060) {
    stu_3060_Patch p0(0x0063B1A0, (void*)&stu_3060_CreateFile);
    stu_3060_Patch p1(0x0063B04C, (void*)&stu_3060_GetFileSize);
    stu_3060_Patch p2(0x0063B048, (void*)&stu_3060_GetProcessHeap);
    stu_3060_Patch p3(0x0063B044, (void*)&stu_3060_HeapAlloc);
    stu_3060_Patch p4(0x0063B03C, (void*)&stu_3060_ReadFile);
    stu_3060_Patch p5(0x0063B038, (void*)&stu_3060_HeapFree);
    stu_3060_Patch p6(0x0063B1A4, (void*)&stu_3060_CloseHandle);
    stu_3060_Patch p7(0x0063B194, (void*)&stu_3060_GetModuleFileName);
    stu_3060_Patch p8(0x0063B270, (void*)&stu_3060_Wsprintf);
    lab::CallMocks cm;
    cm.mock(0x00402A40, (void*)&stu_3060_Log);
    cm.mock(0x00402A50, (void*)&stu_3060_Init);
    cm.mock(0x00402A10, (void*)&stu_3060_Cut);
    cm.mock(0x005A0ED0, (void*)&stu_3060_Strchr);
    cm.mock(0x00402C70, (void*)&stu_3060_Tail);
    cm.sites({0x00403073, 0x0040307B, 0x004031A4, 0x00403267, 0x0040328F, 0x004032A7, 0x004032F2, 0x0040332B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t text[0x210], path1[0x20], path2[0x20];
    stu_3060_text = text; stu_3060_path1 = path1; stu_3060_path2 = path2;
    lab::Scene sc;
    sc.add(text, sizeof text);
    sc.add(path1, sizeof path1);
    sc.add(path2, sizeof path2);
    sc.global(0x006A5418, 4);
    sc.global(0x006A584C, 4);
    sc.global(0x006A5378, 4);
    static const char* const p2s[] = {"src/engine/x.cpp", "a\\b.cpp", "x.cpp", "Z:/code/startup/_ps2/startup.cpp", "\\\\", "/", "ab/"};

    for (int i = 0; i < 3000; ++i) {
        // the "file": 0..24 lines of 0..9 chars ending in "\r\n" or "\n", NUL-terminated
        memset(text, 0, sizeof text);
        {
            uint32_t o = 0;
            const uint32_t lines = c.rng.below(25);
            if (c.rng.below(4) == 0) text[o++] = '\r';
            for (uint32_t l = 0; l < lines && o < 0x1F0; ++l) {
                const uint32_t w = c.rng.below(10);
                for (uint32_t k = 0; k < w; ++k) text[o++] = (uint8_t)('a' + (l + k) % 26);
                if (c.rng.coin()) text[o++] = '\r';
                text[o++] = '\n';
            }
        }
        memset(path1, 0, sizeof path1);
        memcpy(path1, "Z:/code/f.cpp", 13);
        memset(path2, 0, sizeof path2);
        { const char* s = p2s[c.rng.below(7)]; memcpy(path2, s, strlen(s)); }
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A5418, (uint32_t)(uintptr_t)&stu_3060_Sym);
        const uint32_t addr = c.rng.u32();
        const uint32_t n = c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { stu_3060_symCalls = 0; return stu_3060_CallOrig(addr, n); },
                  [&] { stu_3060_symCalls = 0; return h2::impl::FUN_00403060(addr, n); });
    }
}
