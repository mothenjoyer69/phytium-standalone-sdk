#ifndef LLBENCH_H
#define LLBENCH_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Prototypes */

extern void flushall(int);
extern void timer_start(void);
extern void timer_stop(void);
extern double timer_elapsed(void);
extern unsigned int alarm(unsigned int seconds);
extern int timer_init(void);
extern void wdt_handler(int32_t vector, void *param);

typedef void (*sighandler_t)(int32_t vector, void *param);
sighandler_t m_signal(int signum, sighandler_t handler);

/* Macros */

#define FLUSHALL(a) if (!noflush) flushall(a) 
#define TIMER_START timer_start()
#define TIMER_STOP timer_stop()
#define TIMER_ELAPSED timer_elapsed()

#ifdef INLINE
#undef INLINE
#define INLINE inline
#else
#define INLINE
#endif

#ifdef REGISTER
#undef REGISTER
#define REGISTER register
#else
#define REGISTER
#endif

/* #ifndef DEBUG
#define DEBUG
#endif */

#ifdef DEBUG
#define DBG(a) a;
#else
#define DBG(a)
#endif

#ifdef __cplusplus
}
#endif

#endif