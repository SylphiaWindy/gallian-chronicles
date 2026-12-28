// The host functions that cmake/vc3_sites.cmake calls from the generated code,
// for an edition whose corpus is a library of its own (generated-variants/).
// Such a library references no symbol of the program that loads it, so it asks
// the program for this table once, when it is loaded (vc3_corpus_shim.cpp).
//
// A hook added to vc3_sites.cmake goes here as well: X(result, name,
// parameters, arguments). Bump kCorpusHooksVersion with every change.

#pragma once

#include <cstdint>

#define VC3_CORPUS_HOOKS(X)                                                                                          \
    X(std::uint32_t, vc3_step_trunc, (std::uint32_t pc, float value), (pc, value))                                   \
    X(float, vc3_frame_scale, (std::uint32_t pc, float value), (pc, value))                                          \
    X(std::uint32_t, vc3_frame_count, (std::uint32_t pc, std::uint32_t amount), (pc, amount))                        \
    X(std::uint32_t, vc3_morale_step, (std::uint32_t amount, std::uint32_t position, std::uint32_t morale),          \
      (amount, position, morale))                                                                                    \
    X(std::uint32_t, vc3_pause_steps, (std::uint32_t object, std::uint32_t whole), (object, whole))                  \
    X(std::uint32_t, vc3_attack_ready, (std::uint32_t state, std::uint32_t ready), (state, ready))                   \
    X(bool, vc3_manager_hold, (), ())                                                                                \
    X(void, vc3_manager_done, (), ())                                                                                \
    X(bool, vc3_attack_hold, (std::uint32_t state), (state))                                                         \
    X(void, vc3_attack_done, (), ())                                                                                 \
    X(void, vc3_sound_played, (std::uint32_t id, std::uint32_t caller), (id, caller))                                \
    X(std::uint32_t, vc3_flight_step, (std::uint32_t object, std::uint32_t time, std::uint32_t whole),               \
      (object, time, whole))                                                                                         \
    X(float, vc3_flight_time, (std::uint32_t object, float time), (object, time))                                    \
    X(float, vc3_lod_distance, (std::uint32_t address, float value), (address, value))                               \
    X(void, vc3_lod_params_begin, (std::uint32_t destination), (destination))                                        \
    X(void, vc3_lod_params_end, (), ())                                                                              \
    X(void, vc3_camera_begin, (std::uint32_t unit), (unit))                                                          \
    X(void, vc3_camera_turn, (std::uint32_t unit), (unit))                                                           \
    X(void, vc3_aim_stick, (std::uint32_t sp, std::uint32_t obj), (sp, obj))                                         \
    X(void, vc3_aim_target, (float *x, float *y, float step), (x, y, step))                                          \
    X(void, vc3_aim_nub, (std::uint32_t sp), (sp))                                                                   \
    X(void, vc3_aim_fine, (std::uint32_t sp), (sp))                                                                  \
    X(std::uint32_t, vc3_preview_arrived, (std::uint32_t arrived, float distance, std::uint32_t mover),              \
      (arrived, distance, mover))                                                                                    \
    X(void, vc3_audio_options_closed, (), ())                                                                        \
    X(void, vc3_audio_options_default, (), ())                                                                       \
    X(std::uint32_t, vc3_title_choice, (std::uint32_t index), (index))                                               \
    X(std::uint32_t, vc3_options_rows, (std::uint32_t rows), (rows))                                                 \
    X(void, vc3_glyph_begin, (std::uint32_t font, std::uint32_t flags, std::uint32_t code, std::uint32_t table),     \
      (font, flags, code, table))                                                                                    \
    X(void, vc3_glyph_end, (std::uint32_t font), (font))                                                             \
    X(bool, vc3_intro_skip, (std::uint32_t site), (site))                                                            \
    X(bool, vc3_continue_direct, (std::uint32_t site), (site))                                                       \
    X(std::uint32_t, vc3_continue_newest, (), ())                                                                    \
    X(float, vc3_scope_fade_step, (std::uint32_t object, float step, std::uint32_t which), (object, step, which))

namespace portablekit::vc3 {

inline constexpr std::uint32_t kCorpusHooksVersion = 1u;

struct CorpusHooks {
    std::uint32_t version;
    std::uint32_t size;
#define VC3_HOOK_FIELD(result, name, parameters, arguments) result (*name) parameters noexcept;
    VC3_CORPUS_HOOKS(VC3_HOOK_FIELD)
#undef VC3_HOOK_FIELD
};

using CorpusHooksFunction = const CorpusHooks *(*)();
inline constexpr char kCorpusHooksSymbol[] = "vc3_corpus_hooks";

}  // namespace portablekit::vc3
