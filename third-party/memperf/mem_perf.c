/*
 * Copyright (c) 2020 SummerGift (summergift2019@gmail.com)
 *
 * MIT License
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-11-27     SummerGift   first version
 * 2020-11-28     SummerGift   optimize cmd
 */

#include <stdio.h>
#include <stdlib.h>
#include "strto.h"

#include "kernel.h"

#include "portme.h"

#define __version__ "1.0.0"

#if (__aarch64__)
#define LDR_PLUS(src)  __asm volatile ("ldr x0, [%0]\n" \
                          ::"r"(src++): "x0")

#define LDRH_PLUS(src)  __asm volatile ("ldrh w0, [%0]\n" \
                          ::"r"(src++): "w0")

#define LDRB_PLUS(src)  __asm volatile ("ldrb w0, [%0]\n" \
                          ::"r"(src++): "w0")

#define LDR(src)  __asm volatile ("ldr x0, [%0]\n" \
                          ::"r"(src): "x0")

#define LDRH(src)  __asm volatile ("ldrh w0, [%0]\n" \
                          ::"r"(src): "w0")

#define LDRB(src)  __asm volatile ("ldrb w0, [%0]\n" \
                          ::"r"(src): "w0")
#elif (__arm__)

#define LDR_PLUS(src)  __asm volatile ("ldr r0, [%0]\n" \
                          ::"r"(src++): "r0")

#define LDRH_PLUS(src)  __asm volatile ("ldrh r0, [%0]\n" \
                          ::"r"(src++): "r0")

#define LDRB_PLUS(src)  __asm volatile ("ldrb r0, [%0]\n" \
                          ::"r"(src++): "r0")

#define LDR(src)  __asm volatile ("ldr r0, [%0]\n" \
                          ::"r"(src): "r0")

#define LDRH(src)  __asm volatile ("ldrh r0, [%0]\n" \
                          ::"r"(src): "r0")

#define LDRB(src)  __asm volatile ("ldrb r0, [%0]\n" \
                          ::"r"(src): "r0")
#else
#error "Platform not support !!!"
#endif

static unsigned long iterations = 200;
static unsigned long data_len;

static void memory_perf_8bit(void *addr, unsigned long len)
{
    volatile mp_u8 *read_addr;
    mp_f32 seconds, speed;


    printf("--------------------------------------\n");
    printf("8-bit write speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i+=8)
        {
            read_addr = (mp_u8 *) (addr + i);
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
        }
    }
    stop_time_mp();

    seconds = (unsigned int) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("8-bit write speed: %f M/s.\n", speed / 1000000);

    printf("8-bit read speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i+=8)
        {
            read_addr = (mp_u8 *) (addr + i);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB_PLUS(read_addr);
            LDRB(read_addr);
        }
    }
    stop_time_mp();

    seconds = (unsigned int) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("8-bit Read speed: %f M/s.\n", speed / 1000000);
}

static void memory_perf_16bit(void *addr, unsigned long len)
{
    volatile mp_u16 *read_addr;
    mp_f32 seconds, speed;

    printf("--------------------------------------\n");
    printf("16-bit write speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i += 16)
        {
            read_addr = (mp_u16 *) (addr + i);
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
        }
    }
    stop_time_mp();

    seconds = (unsigned int) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("16-bit write speed: %f M/s.\n", speed / 1000000);

    printf("16-bit read speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i += 16)
        {
            read_addr = (mp_u16 *) (addr + i);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH_PLUS(read_addr);
            LDRH(read_addr);
        }
    }
    stop_time_mp();

    seconds = (unsigned int) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("16-bit Read speed: %f M/s.\n", speed / 1000000);
}

static void memory_perf_32bit(void *addr, unsigned long len)
{
    volatile mp_u32 *read_addr;
    mp_f32 seconds, speed;

    printf("--------------------------------------\n");
    printf("32-bit write speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i += 32)
        {
            read_addr = (mp_u32 *) (addr + i);
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
            *read_addr++ = 0x55;
        }
    }
    stop_time_mp();

    seconds = (unsigned int) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("32-bit Write speed: %f M/s.\n", speed / 1000000);

    printf("32-bit read speed test begin.\n");

    start_time_mp();
    for(unsigned long i = 0; i < iterations; i++)
    {
        for(unsigned long i = 0; i < len; i += 32)
        {
            read_addr = (mp_u32 *) (addr + i);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR_PLUS(read_addr);
            LDR(read_addr);            
        }
    }
    stop_time_mp();

    seconds = (mp_u32) get_time_mp() / (NSECS_PER_SEC * 1.0);
    speed = data_len / seconds;

    printf("Spend time : %f s.\n", seconds);
    printf("32-bit Read speed: %f M/s.\n", speed / 1000000);
}

void memory_perf(int argc, char** argv)
{
    printf("\nMemoryPerf version " __version__ " \n");
    printf("Copyright (c) 2020 SummerGift (summergift2019@gmail.com)\n");
    printf("Licensed under the MIT License version.\n\n");

    if (argc != 3)
    {
        printf("Please set test iterations and length correctly.\n");
        printf("memoryperf <iteration> <pre-iteration-buf-MB>\n");
        printf("e.g <memoryperf 200 50>\n");
        return;
    }

    /* each loop length, num of iterationa  */
    iterations = (unsigned long)simple_strtoul(argv[1], NULL, 10);
    unsigned long len_mb = (unsigned long)simple_strtoul(argv[2], NULL, 0);
    unsigned long len = len_mb * SZ_1M;

    if ((iterations > 300) || (len_mb > 50))
    {
        printf("iterations %d (<= 300) or length %d Mb (<= 50) not satifised \r\n", 
                iterations, len_mb);
        return;
    }

    data_len = iterations * len;
    printf("num of iter: %d, each buf len: %d MB total buf len: %d MB\r\n", 
            iterations, len_mb, len_mb * iterations);
    printf("tick freq: %d MHz\r\n", GenericTimerFrequecy() / (1000 * 1000));

    void *address =  malloc(len);
    if (NULL == address)
    {
        printf("Allocate memory failed !!! \n");
        return;
    }

    printf("Memory performance testing start...\n");
    printf("address: %p, length: 0x%x, iterations: %d\n", address, len, iterations);
    printf("Data length : %u MB.\n", data_len / 1000000);

    GenericTimerStart();

    memory_perf_8bit(address, len);
    memory_perf_16bit(address, len);
    memory_perf_32bit(address, len);

    GenericTimerStop();

    printf("Memory performance completed.\n");

    if (NULL != address)
    {
        free(address);
    }

    return;
}
