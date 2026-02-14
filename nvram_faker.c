#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/shm.h>
#include <sys/syscall.h>

struct nv_item {
    const char *key;
    const char *val;
};

struct nv_item fake_nvram[] = {
    {"upnp_turn_on", "PLACEHOLDER_ON"},
    {"lan_ipaddr", "PLACEHOLDER_IP"},
    {"upnpd_debug_level", "PLACEHOLDER_DBG"},
    {"upnp_duration", "PLACEHOLDER_DURATION"},
    {"upnp_advert_period", "PLACEHOLDER_ADV"},
    {"enable_ap_mode", "PLACEHOLDER_AP"},
    {"enable_extender_mode", "PLACEHOLDER_EXT"},
    {"enable_app_system", "PLACEHOLDER_APP"},
    {"friendly_name", "PLACEHOLDER_DEVICE"},
    {NULL, NULL}
};
char *acosNvramConfig_get(const char *key) {
    if (!key) return NULL;
    for (int i = 0; fake_nvram[i].key != NULL; i++) {
        if (strcmp(fake_nvram[i].key, key) == 0)
            return (char *)fake_nvram[i].val;
    }
    return "";
}

int acosNvramConfig_match(const char *key, const char *val) {
    char *real = acosNvramConfig_get(key);
    return (real && val && strcmp(real, val) == 0);
}

int acosNvramConfig_set(const char *key, const char *val) { return 0; }
char* nvram_get(const char *key) { return acosNvramConfig_get(key); }
int nvram_match(const char *key, const char *val) { return acosNvramConfig_match(key, val); }
char* nvram_bufget(const char *key) { return acosNvramConfig_get(key); }
int daemon(int a, int b) {
    printf("daemon blocked\n");
    return 0;
}
int shmget(key_t k, size_t s, int f) { return 1337; }
void *shmat(int i, const void *a, int f) { return calloc(1, 1024*1024); }
int shmdt(const void *a) { return 0; }

int setsockopt(int fd, int lvl, int opt, const void *val, socklen_t len) {
    if (lvl == IPPROTO_IP && opt == IP_ADD_MEMBERSHIP)
        return 0;

    return syscall(__NR_setsockopt, fd, lvl, opt, val, len);
}

int bind(int fd, const struct sockaddr *addr, socklen_t len) {
    struct sockaddr_in tmp;
    unsigned char *src = (unsigned char *)addr;
    unsigned char *dst = (unsigned char *)&tmp;

    for (int i = 0; i < sizeof(struct sockaddr_in); i++)
        dst[i] = src[i];
    if (tmp.sin_family == AF_INET) {
        printf("bind to 0.0.0.0\n");
        tmp.sin_addr.s_addr = INADDR_ANY;
    }
    return syscall(__NR_bind, fd, (struct sockaddr *)&tmp, len);
}
