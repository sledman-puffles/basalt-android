#pragma once
#include <stdarg.h>

#ifndef PRISM_DEV_BRIDGE
#define PRISM_DEV_BRIDGE 0
#endif

// The scheduler/editor path uses the 2.742 child-thread dispatch. Set to 0 to
// restrict the client to direct execution only.
#ifndef PRISM_SCHEDULER_ENABLED
#define PRISM_SCHEDULER_ENABLED 1
#endif

#if !PRISM_DEV_BRIDGE && defined(PRISM_ENABLE_SECURITY_PROBE)
#error "Memory diagnostics cannot be enabled in a release build"
#endif

#if PRISM_DEV_BRIDGE && defined(PRISM_LINUX)
#include <stdio.h>
#include <stdlib.h>
static inline void prism_linux_log(const char* level, const char* format, ...)
{
    const char* path = getenv("PRISM_LOG_FILE");
    if (!path || !path[0]) path = "/tmp/prism-linux.log";
    FILE* file = fopen(path, "a");
    if (!file) return;
    va_list args;
    va_start(args, format);
    fprintf(file, "%s ", level);
    vfprintf(file, format, args);
    fputc('\n', file);
    fclose(file);
    va_end(args);
}
#define LOGI(...) prism_linux_log("I", __VA_ARGS__)
#define LOGE(...) prism_linux_log("E", __VA_ARGS__)
#elif PRISM_DEV_BRIDGE
#include <android/log.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "prism", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "prism", __VA_ARGS__)
#else
#define LOGI(...) ((void)0)
#define LOGE(...) ((void)0)
#endif
