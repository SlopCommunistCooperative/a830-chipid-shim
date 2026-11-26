#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdarg.h>
#include <stdint.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>

#define DRM_MAJOR                  226U
#define DRM_IOCTL_MSM_GET_PARAM_24 0xc0186440UL
#define DRM_IOCTL_MSM_GET_PARAM_16 0xc0106440UL
#define MSM_PARAM_CHIP_ID          0x03U
#define A830_TB522FU_CHIP_ID       0xe844050001ULL
#define A830_UPSTREAM_CHIP_ID      0x0044050001ULL

struct drm_msm_param_hdr {
    uint32_t pipe;
    uint32_t param;
    uint64_t value;
};

typedef int (*ioctl_fn)(int, unsigned long, ...);
static ioctl_fn real_ioctl;

__attribute__((constructor))
static void init_real_ioctl(void) {
    __atomic_store_n(&real_ioctl, (ioctl_fn)dlsym(RTLD_NEXT, "ioctl"), __ATOMIC_RELEASE);
}

int ioctl(int fd, unsigned long request, ...) {
    ioctl_fn fn = __atomic_load_n(&real_ioctl, __ATOMIC_ACQUIRE);
    if (__builtin_expect(!fn, 0)) {
        fn = (ioctl_fn)dlsym(RTLD_NEXT, "ioctl");
        __atomic_store_n(&real_ioctl, fn, __ATOMIC_RELEASE);
    }

    va_list ap;
    va_start(ap, request);
    void *arg = va_arg(ap, void *);
    va_end(ap);

    int ret = fn(fd, request, arg);
    if (__builtin_expect(
            ret == 0 && arg != 0 &&
            (request == DRM_IOCTL_MSM_GET_PARAM_24 || request == DRM_IOCTL_MSM_GET_PARAM_16),
            0)) {
        struct drm_msm_param_hdr *p = (struct drm_msm_param_hdr *)arg;
        if (p->param == MSM_PARAM_CHIP_ID && p->value == A830_TB522FU_CHIP_ID) {
            int saved_errno = errno;
            struct stat st;
            if (fstat(fd, &st) == 0 && S_ISCHR(st.st_mode) && major(st.st_rdev) == DRM_MAJOR) {
                p->value = A830_UPSTREAM_CHIP_ID;
            }
            errno = saved_errno;
        }
    }
    return ret;
}
