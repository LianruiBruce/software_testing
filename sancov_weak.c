/* Weak no-op versions of every coverage hook used by bin_x86/target.
** Link this next to your own sancov.c; your definitions take precedence. */
#include <stdint.h>
__attribute__((weak)) void __sanitizer_cov_trace_pc_guard_init(uint32_t *a, uint32_t *b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_pc_guard(uint32_t *g){ (void)g; }
__attribute__((weak)) void __sanitizer_cov_trace_cmp1(uint8_t a, uint8_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_cmp2(uint16_t a, uint16_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_cmp4(uint32_t a, uint32_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_cmp8(uint64_t a, uint64_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_const_cmp1(uint8_t a, uint8_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_const_cmp2(uint16_t a, uint16_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_const_cmp4(uint32_t a, uint32_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_const_cmp8(uint64_t a, uint64_t b){ (void)a; (void)b; }
__attribute__((weak)) void __sanitizer_cov_trace_switch(uint64_t v, uint64_t *c){ (void)v; (void)c; }
