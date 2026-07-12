// ============================================================================
// Project: SOLIS_LIB
//
// Special macro implementations
//
// Author    Meltwin (github@meltwin.fr)
// Date      08/06/2026 (created 08/06/2026)
// Version   1.0.0
// Copyright Solis Forge | 2026
//           Distributed under MIT License (https://opensource.org/licenses/MIT)
// ============================================================================

// ============================================================================
// For-each macros
//
// Taken from: https://www.scs.stanford.edu/~dm/blog/va-opt.html
// ============================================================================
#define PARENS ()

// Recursive macros calling
// Recursion of 256
#define EXPAND(...) EXPAND4(EXPAND4(EXPAND4(EXPAND4(__VA_ARGS__))))
// Recursion of 64
#define EXPAND4(...) EXPAND3(EXPAND3(EXPAND3(EXPAND3(__VA_ARGS__))))
// Recursion of 16
#define EXPAND3(...) EXPAND2(EXPAND2(EXPAND2(EXPAND2(__VA_ARGS__))))
// Recursion of 4
#define EXPAND2(...) EXPAND1(EXPAND1(EXPAND1(EXPAND1(__VA_ARGS__))))
// Recursion of 1
#define EXPAND1(...) __VA_ARGS__

// ----------------------------------------------------------------------------
// For each implementation (1 arg)
// ----------------------------------------------------------------------------
#define FOR_EACH(macro, ...)                                                   \
  __VA_OPT__(EXPAND(FOR_EACH_HELPER(macro, __VA_ARGS__)))
#define FOR_EACH_HELPER(macro, a1, ...)                                        \
  macro(a1) __VA_OPT__(FOR_EACH_AGAIN PARENS(macro, __VA_ARGS__))
#define FOR_EACH_AGAIN() FOR_EACH_HELPER

// ----------------------------------------------------------------------------
// For each implementation (2 arg)
// ----------------------------------------------------------------------------
#define FOR_EACH2(macro, fixed, ...)                                           \
  __VA_OPT__(EXPAND(FOR_EACH2_HELPER(macro, fixed, __VA_ARGS__)))
#define FOR_EACH2_HELPER(macro, fixed, var, ...)                               \
  macro(fixed, var)                                                            \
      __VA_OPT__(FOR_EACH2_AGAIN PARENS(macro, fixed, __VA_ARGS__))
#define FOR_EACH2_AGAIN() FOR_EACH2_HELPER