#if !defined(CEN_INCLUDED_ABPI_H)
    #define CEN_INCLUDED_ABPI_H

    #include <stddef.h>
    #include <stdarg.h>
    #include <limits.h>

    #if !defined(ABPI_ARCHITECTURE)
        #if defined(__x86_64__) || defined(__aarch64__) || defined(_M_X64)
            #define ABPI_ARCHITECTURE 64
        #elif defined(__i386__) || defined(__arm__) || defined(_M_IX86) /* __x86_64__ || __aarch64__ || _M_X64 */
            #define ABPI_ARCHITECTURE 32
        #else /* __i386__ || __arm__ || _M_IX86 */
            #error "PROVIDE ARCHITECTURE DETAILS"
        #endif /* you have to implement details about your architecture */
    #endif /* !ABPI_ARCHITECTURE */

    #if defined(_WIN32) || defined(_WIN64)
        #define ABPI_PLATFORM_STRING "Windows"
        #define ABPI_PLATFORM_WINDOWS 1
        #define ABPI_PLATFORM_UNIX 0
        #define ABPI_PLATFORM_LINUX 0
        #define ABPI_PLATFORM_ANDROID 0
        #define ABPI_PLATFORM_FREEBSD 0
    #elif defined(__ANDROID__) /* _WIN32 || _WIN64 */
        #define ABPI_PLATFORM_STRING "Android"
        #define ABPI_PLATFORM_ANDROID 1
        #define ABPI_PLATFORM_LINUX 1
        #define ABPI_PLATFORM_UNIX 1
        #define ABPI_PLATFORM_WINDOWS 0
        #define ABPI_PLATFORM_FREEBSD 0
    #elif defined(__linux__) /* __ANDROID__ */
        #define ABPI_PLATFORM_STRING "Linux"
        #define ABPI_PLATFORM_LINUX 1
        #define ABPI_PLATFORM_WINDOWS 0
        #define ABPI_PLATFORM_ANDROID 0
        #define ABPI_PLATFORM_UNIX 1
        #define ABPI_PLATFORM_FREEBSD 0
    #elif defined(__FreeBSD__) /* __linux__ */
        #define ABPI_PLATFORM_STRING "FreeBSD"
        #define ABPI_PLATFORM_FREEBSD 1
        #define ABPI_PLATFORM_UNIX 1
        #define ABPI_PLATFORM_WINDOWS 0
        #define ABPI_PLATFORM_LINUX 0
        #define ABPI_PLATFORM_ANDROID 0
    #else /* __FreeBSD__ */
        #error "PROVIDE PLATFORM DETAILS"
    #endif /* you have to implement details about your platform */

    #if defined(__clang__)
        #define ABPI_COMPILER_CLANG 1
        #define ABPI_COMPILER_GCC 1
        #define ABPI_COMPILER_MSVC 0
        #define ABPI_COMPILER_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100)
        #define ABPI_COMPILER_ATLEAST(MAJOR, MINOR, EXTRA) \
            (((MAJOR) * 10000 + (MINOR) * 100) <= (__GNUC__ * 10000 + __GNUC_MINOR__ * 100))
    #elif defined(__GNUC__) /* __clang__ */
        #define ABPI_COMPILER_GCC 1
        #define ABPI_COMPILER_CLANG 0
        #define ABPI_COMPILER_MSVC 0
        #define ABPI_COMPILER_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100)
        #define ABPI_COMPILER_ATLEAST(MAJOR, MINOR, EXTRA) \
            (((MAJOR) * 10000 + (MINOR) * 100) <= (__GNUC__ * 10000 + __GNUC_MINOR__ * 100))
    #elif defined(_MSC_VER) /* __GNUC__ */
        #define ABPI_COMPILER_MSVC 1
        #define ABPI_COMPILER_GCC 0
        #define ABPI_COMPILER_CLANG 0
        #define ABPI_COMPILER_VERSION _MSC_FULL_VER
        #define ABPI_COMPILER_ATLEAST(MAJOR, MINOR, EXTRA) \
            (((MAJOR) * 10000000 + (MINOR) * 1000000 + (EXTRA)) <= _MSC_FULL_VER)
    #else /* _MSC_VER */
        #error "PROVIDE COMPILER DETAILS"
    #endif /* you have to implement details about your compiler */

    #if !defined(ABPI_AVOID_COMPILER_OVERRIDE)
        #if (ABPI_COMPILER_GCC && !ABPI_COMPILER_ATLEAST(2, 95, 0))
            #undef __STDC_VERSION__
        #endif /* ABPI_COMPILER_GCC && GCC < 2.95 */
    #endif /* !ABPI_AVOID_COMPILER_OVERRIDE */


    #define abpi_expand(macro) macro
    #define _cdv0_stringify(macro) #macro
    #define abpi_stringify(macro) _cdv0_stringify(macro)
    #define _cdv0_concatenate(A, B) A##B
    #define abpi_concatenate(A, B) _cdv0_concatenate(A, B)
    #define abpi_assert_now(conditional, name) typedef char _cdv0_assert_##name[(conditional) ? 1 : -1];

    #if (ABPI_COMPILER_MSVC == 1)
        #define ABPI_FUNCTION_UNIT __FUNCTION__
        #define ABPI_TRANSLATION_UNIT __FILE__

        #define abpi_export __declspec(dllexport)
        #define abpi_import __declspec(dllimport)
        #define abpi_thread __declspec(thread)
        #define abpi_final __declspec(noreturn)
        #define abpi_irrelv_of(reason) __declspec(deprecated(reason))
        #define abpi_text __forceinline
        #define abpi_inline __inline
        #define abpi_call __declspec(noinline)
        #define abpi_restrict __restrict
        #define abpi_extension
        #define abpi_illegal_kill __halt()

        #define abpi_cdecl __cdecl
        #define abpi_stdcall __stdcall
        #define abpi_fastcall __fastcall
        #define abpi_thiscall __thiscall
        #define abpi_vectorcall __vectorcall
    #elif (ABPI_COMPILER_GCC == 1) /* ABPI_COMPILER_MSVC == 1 */
        #if (ABPI_PLATFORM_WINDOWS == 1)
            #if (ABPI_COMPILER_ATLEAST(2, 95, 0))
                #define ABPI_COMPILER_FEATURE_DSO 1
                #define abpi_export __declspec(dllexport)
                #define abpi_import __declspec(dllimport)
            #else /* GCC >= 2.95 */
                #define ABPI_COMPILER_FEATURE_DSO 0
                #define abpi_export __export
                #define abpi_import __import
            #endif /* GCC < 2.95 */
        #else /* ABPI_PLATFORM_WINDOWS == 1, or MinGW */
            #if (ABPI_COMPILER_ATLEAST(4, 0, 0))
                #define ABPI_COMPILER_FEATURE_DSO 1
                #define abpi_export __attribute__((visibility("default")))
                #define abpi_import
            #else /* GCC >= 4.0 */
                #define ABPI_COMPILER_FEATURE_DSO 0
                #define abpi_export
                #define abpi_import
            #endif /* GCC < 4.0 */
        #endif /* ABPI_PLATFORM_WINDOWS != 1, or No MinGW */

        #if (ABPI_COMPILER_ATLEAST(3, 3, 0))
            #define ABPI_COMPILER_FEATURE_THREAD 1
            #define abpi_thread __thread
        #else /* GCC >= 3.3 */
            #define ABPI_COMPILER_FEATURE_THREAD 0
            #define abpi_thread
        #endif /* GCC < 3.3 */

        #if (ABPI_COMPILER_ATLEAST(2, 95, 0))
            #define ABPI_COMPILER_FEATURE_FINAL 1
            #define abpi_final __attribute__((noreturn))
        #else /* GCC >= 2.5 */
            #define ABPI_COMPILER_FEATURE_FINAL 1
            #define abpi_final volatile
        #endif /* GCC < 2.5 */

        #if (ABPI_COMPILER_ATLEAST(4, 5, 0))
            #define ABPI_COMPILER_FEATURE_IRRELEVANT 2
            #define abpi_irrelv_of(reason) __attribute__((deprecated(reason)))
        #elif (ABPI_COMPILER_ATLEAST(3, 1, 0)) /* GCC >= 4.5 */
            #define ABPI_COMPILER_FEATURE_IRRELEVANT 1
            #define abpi_irrelv_of(reason) __attribute__((deprecated))
        #else /* GCC >= 3.1 */
            #define ABPI_COMPILER_FEATURE_IRRELEVANT 0
            #define abpi_irrelv_of(reason)
        #endif /* GCC < 3.1 */

        #if (ABPI_COMPILER_ATLEAST(3, 1, 0))
            #define ABPI_COMPILER_FEATURE_ALWAYS_INLINE 1
            #define abpi_text __attribute__((always_inline))
        #else /* GCC >= 3.1 */
            #define ABPI_COMPILER_FEATURE_ALWAYS_INLINE 0
            #define abpi_text
        #endif /* GCC < 3.1 */

        #if (ABPI_COMPILER_ATLEAST(2, 95, 0))
            #define ABPI_COMPILER_FEATURE_INLINE 1
            #define abpi_inline __inline__
        #else /* GCC >= 2.95 */
            #define ABPI_COMPILER_FEATURE_INLINE 0
            #define abpi_inline
        #endif /* GCC < 2.95 */

        #if (ABPI_COMPILER_ATLEAST(3, 1, 0))
            #define ABPI_COMPILER_FEATURE_NO_INLINE 1
            #define abpi_call __attribute__((noinline))
        #else /* GCC >= 3.1 */
            #define ABPI_COMPILER_FEATURE_NO_INLINE 0
            #define abpi_call
        #endif /* GCC < 3.1 */

        #if (ABPI_COMPILER_ATLEAST(3, 1, 0))
            #define ABPI_COMPILER_FEATURE_RESTRICT 1
            #define abpi_restrict __restrict__
        #else /* GCC >= 3.1 */
            #define ABPI_COMPILER_FEATURE_RESTRICT 0
            #define abpi_restrict
        #endif /* GCC < 3.1 */

        #if (ABPI_COMPILER_ATLEAST(2, 0, 0))
            #define ABPI_COMPILER_FEATURE_EXTENSION 1
            #define abpi_extension __extension__
        #else /* GCC >= 2.0 */
            #define ABPI_COMPILER_FEATURE_EXTENSION 0
            #define abpi_extension
        #endif /* GCC < 2.0 */

        #if (ABPI_COMPILER_ATLEAST(3, 3, 0))
            #define ABPI_COMPILER_FEATURE_ILLEGAL_TRAP 1
            #define abpi_illegal_kill __builtin_trap()
        #else /* GCC >= 3.3 */
            #define ABPI_COMPILER_FEATURE_ILLEGAL_TRAP 0
            #define abpi_illegal_kill ((int*)0) = 15
        #endif /* GCC < 3.3 */

        #if (ABPI_ARCHITECTURE == 32 && ABPI_COMPILER_ATLEAST(2, 7, 0))
            #define ABPI_COMPILER_FEATURE_CONV_CDECL 1
            #define abpi_cdecl __attribute__((cdecl))
        #else /* 32 bit && GCC >= 2.7 */
            #define ABPI_COMPILER_FEATURE_CONV_CDECL 0
            #define abpi_cdecl
        #endif /* !32 bit || GCC < 2.7 */

        #if (ABPI_ARCHITECTURE == 32 && ABPI_COMPILER_ATLEAST(2, 7, 0) && ABPI_PLATFORM_WINDOWS == 1)
            #define ABPI_COMPILER_FEATURE_CONV_STDCALL 1
            #define abpi_stdcall __attribute__((stdcall))
        #else /* 32 bit && GCC >= 2.7 && for Windows */
            #define ABPI_COMPILER_FEATURE_CONV_STDCALL 0
            #define abpi_stdcall
        #endif /* !32 bit || GCC < 2.7 */

        #if (ABPI_ARCHITECTURE == 32 && ABPI_COMPILER_ATLEAST(3, 4, 0))
            #define ABPI_COMPILER_FEATURE_CONV_FASTCALL 1
            #define abpi_fastcall __attribute__((fastcall))
        #else /* 32 bit || GCC >= 3.4 */
            #define ABPI_COMPILER_FEATURE_CONV_FASTCALL 0
            #define abpi_fastcall
        #endif /* !32 bit || GCC < 3.4 */

        #if (ABPI_ARCHITECTURE == 32 && ABPI_COMPILER_ATLEAST(4, 7, 0))
            #define ABPI_COMPILER_FEATURE_CONV_THISCALL 1
            #define abpi_thiscall __attribute__((thiscall))
        #else /* 32 bit || GCC >= 4.7 */
            #define ABPI_COMPILER_FEATURE_CONV_THISCALL 0
            #define abpi_thiscall
        #endif /* !32 bit || GCC < 4.7 */

        #if (ABPI_COMPILER_ATLEAST(12, 1, 0))
            #define ABPI_COMPILER_FEATURE_CONV_VECTORCALL 1
            #define abpi_vectorcall __attribute__((vectorcall))
        #else /* GCC >= 12.1 */
            #define ABPI_COMPILER_FEATURE_CONV_VECTORCALL 0
            #define abpi_vectorcall
        #endif /* GCC < 4.7 */

        #if defined(__FILE_NAME__)
            #define ABPI_TRANSLATION_UNIT __FILE_NAME__
        #else /* !__FILE_NAME__ */
            #define ABPI_TRANSLATION_UNIT __FILE__
        #endif /* __FILE_NAME__ */
        #define ABPI_FUNCTION_UNIT abpi_extension __FUNCTION__
    #else /* ABPI_COMPILER_GCC == 1 */
        #error "c89/apbi.h: please, implement me with your macroinstructions"
    #endif /* unspecified macroinstructions of compiler */

    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 19901L)
        #include <stdint.h>
        #include <inttypes.h>

        #define FMTu8 PRIu8
        #define FMTd8 PRId8
        #define FMTu16 PRIu16
        #define FMTd16 PRId16
        #define FMTu32 PRIu32
        #define FMTd32 PRId32
        #define FMTu64 PRIu64
        #define FMTd64 PRId64
        #define FMTuPTR PRIuPTR
        #define FMTdPTR PRIdPTR
        #define FMTSIZE PRIuPTR
    #elif !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L) /* __STDC_VERSION__ >= C99 */
        #if (CHAR_BIT != 8)
            #error "c89/abpi.h: your platform does not support 8 bits per byte"
        #endif /* byte == 8 bits */

        #if (ABPI_PLATFORM_UNIX == 1)
            #include <sys/types.h>

            #if !defined(_SYS_INTTYPES_H_) && !defined(_cdv0_type_n8_declared)
                typedef u_int8_t uint8_t;
                typedef u_int16_t uint16_t;
                typedef u_int32_t uint32_t;
                typedef u_int64_t uint64_t;
                #define _cdv0_type_n8_declared
                #define _cdv0_type_n16_declared
                #define _cdv0_type_n32_declared
                #define _cdv0_type_n64_declared
            #endif /* not defined yet and no sys/inttypes.h included */

            #if defined(_SYS_INTTYPES_H_)
                #define _cdv0_type_n8_declared
                #define _cdv0_type_n16_declared
                #define _cdv0_type_n32_declared
                #define _cdv0_type_n64_declared
                #define ABPI_TYPE_PTR
            #endif /* avoid declaring types next if sys/inttypes.h */
        #endif /* ABPI_PLATFORM_UNIX == 1 */

        #if !defined(_cdv0_format_n8_declared)
            #if defined(ABPI_PROVIDE_FORMAT_UINT8) && defined(ABPI_PROVIDE_FORMAT_INT8)
                #define FMTu16 ABPI_PROVIDE_FORMAT_UINT8
                #define FMTd16 ABPI_PROVIDE_FORMAT_INT8
                #define _cdv0_format_n8_declared
            #elif (UCHAR_MAX == 0xFFu) /* ABPI_PROVIDE_FORMAT_UINT8 && ABPI_PROVIDED_FORMAT_INT8 */
                #define FMTu8 "u"
                #define FMTd8 "d"
                #define _cdv0_format_n8_declared
            #else /* char is 1 byte */
                #error "c89lib/abpi.h: please, implement (u)int8_t format for your platform"
            #endif /* unsupported dw8 format yet */
        #endif /* not defined dw8 format yet */
        #if !defined(_cdv0_format_n16_declared) /* _cdv0_format_n8_declared */
            #if defined(ABPI_PROVIDE_FORMAT_UINT16) && defined(ABPI_PROVIDE_FORMAT_INT16)
                #define FMTu16 ABPI_PROVIDE_FORMAT_UINT16
                #define FMTd16 ABPI_PROVIDE_FORMAT_INT16
                #define _cdv0_format_n16_declared
            #elif (USHRT_MAX == 0xFFFFu) /* ABPI_PROVIDE_FORMAT_UINT16 && ABPI_PROVIDED_FORMAT_INT16 */
                #define FMTu16 "u"
                #define FMTd16 "d"
                #define _cdv0_format_n16_declared
            #elif (UINT_MAX == 0xFFFFu) /* short is 2 byte */
                #define FMTu16 "u"
                #define FMTd16 "d"
                #define _cdv0_format_n16_declared
            #elif (ULONG_MAX == 0xFFFFu) /* int is 2 byte */
                #define FMTu16 "lu"
                #define FMTd16 "ld"
                #define _cdv0_format_n16_declared
            #else /* long is 2 byte */
                #error "c89lib/abpi.h: please, implement (u)int16_t format for your platform"
            #endif /* unsupported dw16 format yet */
        #endif /* not defined dw16 format yet */
        #if !defined(_cdv0_format_n32_declared)
            #if defined(ABPI_PROVIDE_FORMAT_INT32) && defined(ABPI_PROVIDE_FORMAT_UINT32)
                #define FMTu32 ABPI_PROVIDE_FORMAT_UINT32
                #define FMTd32 ABPI_PROVIDE_FORMAT_INT32
                #define _cdv0_format_n32_declared
            #elif (UINT_MAX == 0xFFFFFFFFu) /* ABPI_PROVIDE_FORMAT_INT32 && ABPI_PROVIDE_FORMAT_UINT32 */
                #define FMTu32 "u"
                #define FMTd32 "d"
                #define _cdv0_format_n32_declared
            #elif (ULONG_MAX == 0xFFFFFFFFu) /* int is 4 byte */
                #define FMTu32 "lu"
                #define FMTd32 "ld"
                #define _cdv0_format_n32_declared
            #elif (USHRT_MAX == 0xFFFFFFFFu) /* long is 4 byte */
                #define FMTu32 "u"
                #define FMTd32 "d"
                #define _cdv0_format_n32_declared
            #else /* short is 4 byte */
                #error "c89lib/abpi.h: please, implement (u)int32_t format for your platform"
            #endif /* unsupported dw32 format yet */
        #endif /* not defined dw32 format yet */
        #if !defined(_cdv0_format_n64_declared)
            #if defined(ABPI_PROVIDE_FORMAT_UINT64) && defined(ABPI_PROVIDE_FORMAT_INT64)
                #define FMTu64 ABPI_PROVIDE_FORMAT_UINT64
                #define FMTd64 ABPI_PROVIDE_FORMAT_INT64
                #define _cdv0_format_n64_declared
            #elif (ABPI_COMPILER_GCC == 1) /* ABPI_PROVIDE_FORMAT_UINT64 && ABPI_PROVIDE_FORMAT_INT64 */
                #define FMTu64 "llu"
                #define FMTd64 "lld"
                #define _cdv0_format_n64_declared
            #elif (ABPI_COMPILER_MSVC == 1) /* ABPI_COMPILER_GCC == 1 */
                #define FMTu64 "I64u"
                #define FMTd64 "I64d"
                #define _cdv0_format_n64_declared
            #else /* ABPI_COMPILER_MSVC == 1 */
                #error "c89lib/abpi.h: please, implement (u)int64_t format for your platform"
            #endif /* unsupported dw64 format yet */
        #endif /* not defined dw64 format yet */
        #if !defined(_cdv0_format_misc_declared)
            #if defined(ABPI_PLATFORM_PROVIDE_INTPTR) && defined(ABPI_PLATFORM_PROVIDE_UINTPTR) && \
                defined(ABPI_PLATFORM_PROVIDE_SIZE)
                #define FMTdPTR ABPI_PLATFORM_PROVIDE_INTPTR
                #define FMTuPTR ABPI_PLATFORM_PROVIDE_UINTPTR
                #define FMTSIZE ABPI_PLATFORM_PROVIDE_SIZE
                #define _cdv0_format_misc_declared
            #elif (ABPI_ARCHITECTURE == 8) /* ABPI_PLATFORM_PROVIDE_INTPTR && ABPI_PLATFORM_PROVIDE_UINTPTR */
                #define FMTdPTR FMTd8
                #define FMTuPTR FMTu8
                #define FMTSIZE FMTu8
                #define _cdv0_format_misc_declared
            #elif (ABPI_ARCHITECTURE == 16) /* ABPI_ARCHITECTURE == 8 */
                #define FMTdPTR FMTd16
                #define FMTuPTR FMTu16
                #define FMTSIZE FMTu16
                #define _cdv0_format_misc_declared
            #elif (ABPI_ARCHITECTURE == 32) /* ABPI_ARCHITECTURE == 16 */
                #define FMTdPTR FMTd32
                #define FMTuPTR FMTu32
                #define FMTSIZE FMTu32
                #define _cdv0_format_misc_declared
            #elif (ABPI_ARCHITECTURE == 64) /* ABPI_ARCHITECTURE == 32 */
                #define FMTdPTR FMTd64
                #define FMTuPTR FMTu64
                #define FMTSIZE FMTu64
                #define _cdv0_format_misc_declared
            #else /* ABPI_ARCHITECTURE == 64 */
                #error "c89/ldbg.h: please, implement my misc formats for your platform"
            #endif /* unsupported format misc yet */
        #endif /* not defined misc. format yet */


        #if !defined(_cdv0_type_n8_declared)
            #if defined(ABPI_PROVIDE_TYPE_INT8) && defined(ABPI_PROVIDE_TYPE_UINT8)
                typedef ABPI_PROVIDE_TYPE_UINT8 uint8_t;
                typedef ABPI_PROVIDE_TYPE_INT8 int8_t;
                #define _cdv0_type_n8_declared
            #elif (UCHAR_MAX == 0xFFu) /* ABPI_PROVIDE_TYPE_UINT8 && ABPI_PROVIDE_TYPE_INT8 */
                typedef unsigned char uint8_t;
                typedef signed char int8_t;
                #define _cdv0_type_n8_declared
            #else /* char is 1 byte */
                #error "c89/abpi.h: your platform does not support exactly 8 bits type"
            #endif /* not found 1 byte type */
        #endif /* we have not defined yet */

        #if !defined(_cdv0_type_n16_declared)
            #if defined(ABPI_PROVIDE_TYPE_INT16) && defined(ABPI_PROVIDE_TYPE_UINT16)
                typedef ABPI_PROVIDE_TYPE_UINT16 uint16_t;
                typedef ABPI_PROVIDE_TYPE_INT16 int16_t;
                #define _cdv0_type_n16_declared
            #elif (USHRT_MAX == 0xFFFFu) /* ABPI_PROVIDE_TYPE_INT16 && ABPI_PROVIDE_TYPE_UINT16 */
                typedef unsigned short uint16_t;
                typedef signed short int16_t;
                #define _cdv0_type_n16_declared
            #elif (UINT_MAX == 0xFFFFu) /* short is 2 bytes */
                typedef unsigned int uint16_t;
                typedef signed int int16_t;
                #define _cdv0_type_n16_declared
            #elif (ULONG_MAX == 0xFFFFu) /* int is 2 bytes */
                typedef unsigned long uint16_t;
                typedef signed long int16_t;
                #define _cdv0_type_n16_declared
            #else /* long is 2 bytes */
                #error "c89/abpi.h: your platform does not support exactly 16 bits type"
            #endif /* not found 2 bytes type */
        #endif /* we have not defined yet */

        #if !defined(_cdv0_type_n32_declared)
            #if defined(ABPI_PROVIDE_TYPE_INT32) && defined(ABPI_PROVIDE_TYPE_UINT32)
                typedef ABPI_PROVIDE_TYPE_UINT32 uint32_t;
                typedef ABPI_PROVIDE_TYPE_INT32 int32_t;
                #define _cdv0_type_n32_declared
            #elif (UINT_MAX == 0xFFFFFFFFu) /* ABPI_PROVIDE_TYPE_INT32 && ABPI_PROVIDE_TYPE_UINT32 */
                typedef unsigned int uint32_t;
                typedef signed int int32_t;
                #define _cdv0_type_n32_declared
            #elif (ULONG_MAX == 0xFFFFFFFFu) /* int is 4 bytes */
                typedef unsigned long uint32_t;
                typedef signed long int32_t;
                #define _cdv0_type_n32_declared
            #elif (USHRT_MAX == 0xFFFFFFFFu) /* long 4 bytes */
                typedef unsigned short uint32_t;
                typedef signed short int32_t;
                #define _cdv0_type_n32_declared
            #else /* short is 4 bytes */
                #error "c89/abpi.h: your platform does not support exactly 32 bits type"
            #endif /* not found 4 bytes type */
        #endif /* we have not defined yet */

        #if !defined(_cdv0_type_n64_declared)
            #if defined(ABPI_PROVIDE_TYPE_INT64) && defined(ABPI_PROVIDE_TYPE_UINT64)
                typedef ABPI_PROVIDE_TYPE_UINT64 uint64_t;
                typedef ABPI_PROVIDE_TYPE_INT64 int64_t;
                #define _cdv0_type_n64_declared
            #elif (ABPI_COMPILER_GCC == 1)
                abpi_extension typedef unsigned long long uint64_t;
                abpi_extension typedef signed long long int64_t;
                #define _cdv0_type_n64_declared
                #define _cdv0_long_long_used 1
            #endif /* long long and ull exists */
            #if !defined(_cdv0_long_long_used)
                #if (ABPI_COMPILER_MSVC == 1)
                    typedef unsigned __int64 uint64_t;
                    typedef __int64 int64_t;
                    #define _cdv0_type_n64_declared
                #else /* ABPI_COMPILER_MSVC == 1 */
                    #error "c89/abpi.h: your platform does not support exactly 64 bits type"
                #endif /* not found 8 bytes type */
            #else /* long long was not used */
                #undef _cdv0_long_long_used
            #endif /* long long was used */
        #endif /* we have not defined yet */

        #if !defined(ABPI_TYPE_PTR)
            #if defined(ABPI_PROVIDE_TYPE_UINTPTR) && defined(ABPI_PROVIDE_TYPE_INTPTR)
                typedef ABPI_PROVIDE_TYPE_UINTPTR uintptr_t;
                typedef ABPI_PROVIDE_TYPE_INTPTR intptr_t;
                #define ABPI_TYPE_PTR
            #elif (ABPI_ARCHITECTURE == 8) /* ABPI_PROVIDE_TYPE_UINTPTR && ABPI_PROVIDE_TYPE_INTPTR */
                typedef uint8_t uintptr_t;
                typedef int8_t intptr_t;
                #define ABPI_TYPE_PTR
            #elif (ABPI_ARCHITECTURE == 16) /* ABPI_ARCHITECTURE == 8 */
                typedef uint16_t uintptr_t;
                typedef int16_t intptr_t;
                #define ABPI_TYPE_PTR
            #elif (ABPI_ARCHITECTURE == 32) /* ABPI_ARCHITECTURE == 16 */
                typedef uint32_t uintptr_t;
                typedef int32_t intptr_t;
                #define ABPI_TYPE_PTR
            #elif (ABPI_ARCHITECTURE == 64) /* ABPI_ARCHITECTURE == 32 */
                typedef uint64_t uintptr_t;
                typedef int64_t intptr_t;
                #define ABPI_TYPE_PTR
            #else /* ABPI_ARCHITECTURE == 64 */
                #error "c89/ldbg.h: please, implement my misc. types with the support of your architecture"
            #endif /* unsupported yet architecture */
        #endif /* we have not defined yet */

        abpi_assert_now((sizeof(uint8_t) * CHAR_BIT) == 8, abpi_u8_valid)
        abpi_assert_now((sizeof(uint16_t) * CHAR_BIT) == 16, abpi_u16_valid)
        abpi_assert_now((sizeof(uint32_t) * CHAR_BIT) == 32, abpi_u32_valid)
        abpi_assert_now((sizeof(uint64_t) * CHAR_BIT) == 64, abpi_u64_valid)

        abpi_assert_now((sizeof(size_t) * CHAR_BIT) == ABPI_ARCHITECTURE, abpi_sz_valid)
        abpi_assert_now((sizeof(intptr_t) * CHAR_BIT) == ABPI_ARCHITECTURE, abpi_uptr_valid)
        abpi_assert_now((sizeof(uintptr_t) * CHAR_BIT) == ABPI_ARCHITECTURE, abpi_dptr_valid)
    #endif /* __STDC_VERSION__ < C99 */

    #if !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L)
        #define inline abpi_inline
    #endif /* __STDC_VERSION__ < C99 */
#endif /* CEN_INCLUDED_ABPI_H */
