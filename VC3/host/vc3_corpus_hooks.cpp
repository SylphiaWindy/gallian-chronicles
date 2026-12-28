// See vc3_corpus_hooks.hpp: the program's side, the table itself.

#include "vc3_corpus_hooks.hpp"

#define VC3_HOOK_DECLARE(result, name, parameters, arguments) extern "C" result name parameters noexcept;
VC3_CORPUS_HOOKS(VC3_HOOK_DECLARE)
#undef VC3_HOOK_DECLARE

#if defined(_WIN32)
#define VC3_HOOKS_EXPORT __declspec(dllexport)
#else
#define VC3_HOOKS_EXPORT __attribute__((visibility("default")))
#endif

extern "C" VC3_HOOKS_EXPORT const portablekit::vc3::CorpusHooks *vc3_corpus_hooks() {
    using portablekit::vc3::CorpusHooks;
    static const CorpusHooks hooks = {
        portablekit::vc3::kCorpusHooksVersion,
        static_cast<std::uint32_t>(sizeof(CorpusHooks)),
#define VC3_HOOK_VALUE(result, name, parameters, arguments) &name,
        VC3_CORPUS_HOOKS(VC3_HOOK_VALUE)
#undef VC3_HOOK_VALUE
    };
    return &hooks;
}
