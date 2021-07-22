<<<<<<< HEAD
/*
 * Copyright 2013, 2017, Jernej Kovacic
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software. If you wish to use our Amazon
 * FreeRTOS name, please do so in a fair use way that does not cause confusion.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

/**
 * @file
 * A collection of stdlib "clones", required by FreeRTOS.
 *
 * If the standard C library is going to be linked to the application,
 * do not link this file!
 *
 * @author Jernej Kovacic
 */

#include <stddef.h>

/* A convenience macro that defines the upper limit of 'size_t' */
#define SIZE_T_MAX ((size_t)(-1))

/*
 * @param x - first value
 * @param y - second value
 *
 * @return smaller of both input values
 */
static inline size_t minval(size_t x, size_t y)
{
    return (x <= y ? x : y);
}

/**
 * Fill block of memory.
 *
 * Sets the first 'num' bytes of the block of memory pointed by 'ptr' to the
 * specified 'value' (interpreted as an unsigned char).
 *
 * @param ptr - pointer to the block of memory to fill
 * @param value - value to be set, passed as an int and converted to unsigned char
 * @param num - number of bytes to be set to the 'value'.
 *
 * @return 'ptr' is returned
 */
void *memset(void *ptr, int value, size_t num)
{
    unsigned char *p = (unsigned char *)ptr;
    size_t n = num;

    /* sanity check */
    if (NULL == p)
    {
        goto endf;
    }

    /*
     * If destination block exceeds the range of 'size_t',
     * decrease 'num' accordingly.
     */
    if (num > (size_t)((unsigned char *)SIZE_T_MAX - p))
    {
        n = (unsigned char *)SIZE_T_MAX - p;
        /* TODO or maybe just goto endf???? */
    }

    /* Set 'value' to each byte of the block: */
    while (n--)
    {
        *(p++) = (unsigned char)value;
    }

endf:
    return ptr;
}

/**
 * Copy block of memory.
 *
 * Copies the values of 'num' bytes from the location pointed by 'source'
 * directly to the memory block pointed by 'destination'.
 *
 * The underlying type of the objects pointed by both the 'source' and
 * 'destination' pointers are irrelevant for this function; The result is
 * a binary copy of the data.
 *
 * The function does not check for any terminating null character in 'source' -
 * it always copies exactly 'num' bytes.
 *
 * If any block exceeds range of 'size_t', 'num' is decreased accordingly.
 *
 * The function copies the source block correctly even if both blocks overlap.
 *
 * @param destination - pointer to the destination array where the content is to be copied
 * @param source - pointer to the source of data to be copied
 * @param num - number of bytes to copy
 *
 * @return 'destination' is returned or NULL if any parameter equals NULL
 */
void *memcpy(void *destination, const void *source, size_t num)
{
    unsigned char *srcptr = (unsigned char *)source;
    unsigned char *destptr = (unsigned char *)destination;
    size_t n = num;

    /* sanity check */
    if (NULL == srcptr || NULL == destptr)
    {
        return NULL;
    }

    /* Nothing to do if attempting to copy to itself: */
    if (srcptr == destptr)
    {
        return destination;
    }

    /*
     * If any block exceeds the range of 'size_t',
     * decrease 'num' accordingly.
     */
    if (num > (size_t)((unsigned char *)SIZE_T_MAX - destptr) ||
        num > (size_t)((unsigned char *)SIZE_T_MAX - srcptr))
    {
        n = minval((unsigned char *)SIZE_T_MAX - destptr,
                   (unsigned char *)SIZE_T_MAX - srcptr);
        /* TODO or maybe just return destination? */
    }

    if (destptr < srcptr || destptr >= (srcptr + n))
    {
        /*
         * If blocks do not overlap or or backwards copy is requested,
         * it is safe to copy the source block from begin to end.
         */
        while (n--)
        {
            *destptr++ = *srcptr++;
        }
    }
    else
    {
        /*
         * If forward copy is requested and blocks overlap, forward copy
         * (from block's begin to end) would cause a corruption.
         * Hence backward copy (from end to begin) is performed.
         */
        srcptr += n - 1;
        destptr += n - 1;

        while (n--)
        {
            *destptr-- = *srcptr--;
        }
    }

    return destination;
}

/**
 * Copy string.
 *
 * Copies the C string pointed by 'source' into the array pointed by
 * 'destination', including the terminating null character (and stopping
 * at that point).
 *
 * To avoid overflows, the size of the array pointed by destination shall be
 * long enough to contain the same C string as source (including the
 * terminating null character), and should not overlap in memory with source.
 *
 * @param destination - pointer to the destination array where the content is to be copied
 * @param source - C string to be copied
 *
 * @return 'destination' is returned or NULL if any parameter equals NULL
 */
char *strcpy(char *destination, const char *source)
{
    const char *srcptr = source;
    char *destptr = destination;

    /* sanity check */
    if (NULL == destptr || NULL == srcptr)
    {
        return NULL;
    }

    while ('\0' != *srcptr)
    {
        *destptr++ = *srcptr++;
    }

    /* Do not forget to append a '\0' at the end of destination! */
    *destptr = '\0';

    return destination;
}

/****************************************************************/
long unsigned int strlen(const char *str)
{
    char *s = (char *)str;
    long unsigned int len = 0;

    if (s == NULL)
        return 0;

    while (*s++ != '\0')
        ++len;

    return len;
}

/**
 * The  strnlen()  function  returns the number of characters in the
 * string pointed to by s, excluding the terminating null byte ('\0'),
 * but at most maxlen.  In doing this, strnlen() looks only at the
 * first maxlen characters in the string pointed to by s and never
 * beyond s+maxlen.
 *
 * @param s the string
 * @param maxlen the max size
 * @return the length of string
 */
unsigned long strnlen(const char *s, unsigned long maxlen)
{
    const char *sc;

    for (sc = s; *sc != '\0' && (unsigned long)(sc - s) < maxlen; ++sc) /* nothing */
        ;

    return sc - s;
}

int memcmp(const void *cs, const void *ct, unsigned long count)
{
    const unsigned char *su1, *su2;
    int res = 0;

    for (su1 = (const unsigned char *)cs, su2 = (const unsigned char *)ct; 0 < count; ++su1, ++su2, count--)
        if ((res = *su1 - *su2) != 0)
            break;

    return res;
}

/**
 * This function will move memory content from source address to destination
 * address.
 *
 * @param dest the address of destination memory
 * @param src  the address of source memory
 * @param n the copied length
 *
 * @return the address of destination memory
 */
void *memmove(void *dest, const void *src, unsigned long n)
{
    char *tmp = (char *)dest, *s = (char *)src;

    if (s < tmp && tmp < s + n)
    {
        tmp += n;
        s += n;

        while (n--)
            *(--tmp) = *(--s);
    }
    else
    {
        while (n--)
            *tmp++ = *s++;
    }

    return dest;
}
=======
/*
 * Copyright 2013, 2017, Jernej Kovacic
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software. If you wish to use our Amazon
 * FreeRTOS name, please do so in a fair use way that does not cause confusion.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

/**
 * @file
 * A collection of stdlib "clones", required by FreeRTOS.
 *
 * If the standard C library is going to be linked to the application,
 * do not link this file!
 *
 * @author Jernej Kovacic
 */

#include <stddef.h>

/* A convenience macro that defines the upper limit of 'size_t' */
#define SIZE_T_MAX ((size_t)(-1))

/*
 * @param x - first value
 * @param y - second value
 *
 * @return smaller of both input values
 */
static inline size_t minval(size_t x, size_t y)
{
    return (x <= y ? x : y);
}

/**
 * Fill block of memory.
 *
 * Sets the first 'num' bytes of the block of memory pointed by 'ptr' to the
 * specified 'value' (interpreted as an unsigned char).
 *
 * @param ptr - pointer to the block of memory to fill
 * @param value - value to be set, passed as an int and converted to unsigned char
 * @param num - number of bytes to be set to the 'value'.
 *
 * @return 'ptr' is returned
 */
void *memset(void *ptr, int value, size_t num)
{
    unsigned char *p = (unsigned char *)ptr;
    size_t n = num;

    /* sanity check */
    if (NULL == p)
    {
        goto endf;
    }

    /*
     * If destination block exceeds the range of 'size_t',
     * decrease 'num' accordingly.
     */
    if (num > (size_t)((unsigned char *)SIZE_T_MAX - p))
    {
        n = (unsigned char *)SIZE_T_MAX - p;
        /* TODO or maybe just goto endf???? */
    }

    /* Set 'value' to each byte of the block: */
    while (n--)
    {
        *(p++) = (unsigned char)value;
    }

endf:
    return ptr;
}

/**
 * Copy block of memory.
 *
 * Copies the values of 'num' bytes from the location pointed by 'source'
 * directly to the memory block pointed by 'destination'.
 *
 * The underlying type of the objects pointed by both the 'source' and
 * 'destination' pointers are irrelevant for this function; The result is
 * a binary copy of the data.
 *
 * The function does not check for any terminating null character in 'source' -
 * it always copies exactly 'num' bytes.
 *
 * If any block exceeds range of 'size_t', 'num' is decreased accordingly.
 *
 * The function copies the source block correctly even if both blocks overlap.
 *
 * @param destination - pointer to the destination array where the content is to be copied
 * @param source - pointer to the source of data to be copied
 * @param num - number of bytes to copy
 *
 * @return 'destination' is returned or NULL if any parameter equals NULL
 */
void *memcpy(void *destination, const void *source, size_t num)
{
    unsigned char *srcptr = (unsigned char *)source;
    unsigned char *destptr = (unsigned char *)destination;
    size_t n = num;

    /* sanity check */
    if (NULL == srcptr || NULL == destptr)
    {
        return NULL;
    }

    /* Nothing to do if attempting to copy to itself: */
    if (srcptr == destptr)
    {
        return destination;
    }

    /*
     * If any block exceeds the range of 'size_t',
     * decrease 'num' accordingly.
     */
    if (num > (size_t)((unsigned char *)SIZE_T_MAX - destptr) ||
        num > (size_t)((unsigned char *)SIZE_T_MAX - srcptr))
    {
        n = minval((unsigned char *)SIZE_T_MAX - destptr,
                   (unsigned char *)SIZE_T_MAX - srcptr);
        /* TODO or maybe just return destination? */
    }

    if (destptr < srcptr || destptr >= (srcptr + n))
    {
        /*
         * If blocks do not overlap or or backwards copy is requested,
         * it is safe to copy the source block from begin to end.
         */
        while (n--)
        {
            *destptr++ = *srcptr++;
        }
    }
    else
    {
        /*
         * If forward copy is requested and blocks overlap, forward copy
         * (from block's begin to end) would cause a corruption.
         * Hence backward copy (from end to begin) is performed.
         */
        srcptr += n - 1;
        destptr += n - 1;

        while (n--)
        {
            *destptr-- = *srcptr--;
        }
    }

    return destination;
}

/**
 * Copy string.
 *
 * Copies the C string pointed by 'source' into the array pointed by
 * 'destination', including the terminating null character (and stopping
 * at that point).
 *
 * To avoid overflows, the size of the array pointed by destination shall be
 * long enough to contain the same C string as source (including the
 * terminating null character), and should not overlap in memory with source.
 *
 * @param destination - pointer to the destination array where the content is to be copied
 * @param source - C string to be copied
 *
 * @return 'destination' is returned or NULL if any parameter equals NULL
 */
char *strcpy(char *destination, const char *source)
{
    const char *srcptr = source;
    char *destptr = destination;

    /* sanity check */
    if (NULL == destptr || NULL == srcptr)
    {
        return NULL;
    }

    while ('\0' != *srcptr)
    {
        *destptr++ = *srcptr++;
    }

    /* Do not forget to append a '\0' at the end of destination! */
    *destptr = '\0';

    return destination;
}

/****************************************************************/
long unsigned int strlen(const char *str)
{
    char *s = (char *)str;
    long unsigned int len = 0;

    if (s == NULL)
        return 0;

    while (*s++ != '\0')
        ++len;

    return len;
}

/**
 * The  strnlen()  function  returns the number of characters in the
 * string pointed to by s, excluding the terminating null byte ('\0'),
 * but at most maxlen.  In doing this, strnlen() looks only at the
 * first maxlen characters in the string pointed to by s and never
 * beyond s+maxlen.
 *
 * @param s the string
 * @param maxlen the max size
 * @return the length of string
 */
unsigned long strnlen(const char *s, unsigned long maxlen)
{
    const char *sc;

    for (sc = s; *sc != '\0' && (unsigned long)(sc - s) < maxlen; ++sc) /* nothing */
        ;

    return sc - s;
}

int memcmp(const void *cs, const void *ct, unsigned long count)
{
    const unsigned char *su1, *su2;
    int res = 0;

    for (su1 = (const unsigned char *)cs, su2 = (const unsigned char *)ct; 0 < count; ++su1, ++su2, count--)
        if ((res = *su1 - *su2) != 0)
            break;

    return res;
}

/**
 * This function will move memory content from source address to destination
 * address.
 *
 * @param dest the address of destination memory
 * @param src  the address of source memory
 * @param n the copied length
 *
 * @return the address of destination memory
 */
void *memmove(void *dest, const void *src, unsigned long n)
{
    char *tmp = (char *)dest, *s = (char *)src;

    if (s < tmp && tmp < s + n)
    {
        tmp += n;
        s += n;

        while (n--)
            *(--tmp) = *(--s);
    }
    else
    {
        while (n--)
            *tmp++ = *s++;
    }

    return dest;
}
>>>>>>> 4776a074321a99ac83b64b98583272e23e73bd4d
