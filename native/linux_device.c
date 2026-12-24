// Linux replacement for the Android JNI device helpers used by http_bridge.
#include "device_http.h"

#include <stdio.h>

int device_http_request(const char* request, size_t length, char** response,
                        size_t* response_length, char* error, size_t error_size)
{
    (void)request;
    (void)length;
    if (response) *response = NULL;
    if (response_length) *response_length = 0;
    if (error && error_size) snprintf(error, error_size, "HTTP transport unavailable on Linux");
    return -1;
}

/* Keep the library loadable in the Flatpak runtime (glibc 2.42). Host glibc
   2.44 adds versioned cosh/sinh symbols that the bundled Luau compiler
   references; simple local equivalents avoid the GLIBC_2.44 dependency. */
double cosh(double x) { double e = __builtin_exp(x); return 0.5 * (e + 1.0 / e); }
double sinh(double x) { double e = __builtin_exp(x); return 0.5 * (e - 1.0 / e); }
