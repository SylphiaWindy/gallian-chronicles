// See vc3_corpus_hooks.hpp: the corpus library's side. Compiled into each
// edition's corpus library, never into the program: every hook the generated
// code calls, passed on to the program that loaded the library.

#include "vc3_corpus_hooks.hpp"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#endif

namespace {

using portablekit::vc3::CorpusHooks;

const CorpusHooks *g_hooks = nullptr;

bool find_hooks() {
    using namespace portablekit::vc3;
#if defined(_WIN32)
    const auto function = reinterpret_cast<CorpusHooksFunction>(
        reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(nullptr), kCorpusHooksSymbol)));
#else
    const auto function = reinterpret_cast<CorpusHooksFunction>(dlsym(RTLD_DEFAULT, kCorpusHooksSymbol));
#endif
    const CorpusHooks *hooks = function != nullptr ? function() : nullptr;
    if (hooks == nullptr || hooks->version != kCorpusHooksVersion || hooks->size != sizeof(CorpusHooks)) return false;
    g_hooks = hooks;
    return true;
}

}  // namespace

// Without the table (a program of another version) the library must not run.
#if defined(_WIN32)
BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    return reason != DLL_PROCESS_ATTACH || find_hooks() ? TRUE : FALSE;  // FALSE: LoadLibrary fails, and says so
}
#else
__attribute__((constructor)) static void require_hooks() {
    if (find_hooks()) return;
    std::fputs("This corpus library was built for another version of the program.\n", stderr);
    std::abort();
}
#endif

#define VC3_HOOK_FORWARD(result, name, parameters, arguments) \
    extern "C" result name parameters noexcept { return g_hooks->name arguments; }
VC3_CORPUS_HOOKS(VC3_HOOK_FORWARD)
#undef VC3_HOOK_FORWARD
