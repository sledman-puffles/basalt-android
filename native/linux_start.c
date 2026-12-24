// Linux preload entry point. The preload library is loaded into every process
// in the sandbox; it waits until libroblox.so is mapped, then patches the
// 2.750.2046 x86_64 engine and starts the channel/executor.
#include "engine.h"
#include "build_config.h"

#include <link.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

extern int x86_executor_start(void);

static int library_present(void)
{
    return engine_library_ready();
}

static void* watcher(void* ignored)
{
    (void)ignored;
    LOGI("Linux watcher thread started");
    int attempts = 0;
    while (!library_present()) usleep(2000);
    LOGI("libroblox.so detected; initializing engine");
    for (;;) {
        if (engine_init() == 0) break;
        if (++attempts > 5000) {
            LOGE("libroblox.so found but engine_init did not match 2.750.2046");
            return NULL;
        }
        usleep(2000);
    }
    LOGI("libroblox.so mapped; starting Linux executor");
    if (x86_executor_start() != 0) LOGE("x86 executor start failed");
    return NULL;
}

__attribute__((constructor(101)))
static void basalt_linux_preload(void)
{
    LOGI("Linux preload constructor called");
    pthread_t thread;
    if (pthread_create(&thread, NULL, watcher, NULL) == 0) pthread_detach(thread);
    else { LOGI("pthread_create failed; running watcher inline"); watcher(NULL); }
}
