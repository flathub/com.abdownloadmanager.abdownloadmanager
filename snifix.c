#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct sd_bus sd_bus;

#define SNI_PREFIX "org.kde.StatusNotifierItem-"

static const char *rewrite(const char *name, char *buf, size_t len) {
    const char *sni_id = getenv("SNI_ID");

    if (!name || strncmp(name, SNI_PREFIX, strlen(SNI_PREFIX)) || !sni_id || !*sni_id || strnlen(sni_id, 11) > 10) return name;

    snprintf(buf, len, SNI_PREFIX "%s%s", sni_id, strrchr(name, '-'));
    return buf;
}

static void *real_symbol(const char *symbol) {
    static void *lib;    
    if (!lib) lib = dlopen("libsystemd.so.0", RTLD_NOW);
    return lib ? dlsym(lib, symbol) : NULL;
}

int sd_bus_request_name(sd_bus *bus, const char *name, uint64_t flags) {
    int (*real)(sd_bus *, const char *, uint64_t) = real_symbol("sd_bus_request_name");
    if (!real) return -ENOSYS;

    char buf[42];    
    return real(bus, rewrite(name, buf, sizeof(buf)), flags);
}

int sd_bus_release_name(sd_bus *bus, const char *name) {
    int (*real)(sd_bus *, const char *) = real_symbol("sd_bus_release_name");
    if (!real) return -ENOSYS;

    char buf[42];    
    return real(bus, rewrite(name, buf, sizeof(buf)));
}