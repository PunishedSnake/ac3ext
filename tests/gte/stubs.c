#include <stdint.h>
void rt_log(const char *fmt, ...) { (void)fmt; }
uint32_t prof_now(void) { return 0; }
void prof_add(int b, uint32_t s) { (void)b; (void)s; }
