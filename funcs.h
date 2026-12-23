#ifndef FUNCS_H
#define FUNCS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static int (*printf)(const char * restrict format, ...) = (void *)PRINTF;
// static __attribute__((noreturn)) int (*platform_reset)(int) = (void *)PLATFORM_RESET; // unused
static void * (*memset)(void* dest, int val, size_t len) = (void *)MEMSET;
static void (*arm_clean_caches)() = (void *)ARM_CLEAN_CACHES;
// static int (*env_set)(const char *name, const char *val, uint32_t flags) = (void *)ENV_SET; // unused
// static int (*fs_mount)(const char *dev, const char *fs_name, const char *mountpoint) = (void *)FS_MOUNT; // unused
// static int (*fs_load_file)(const char *path, void *addr, size_t *size) = (void *)FS_LOAD_FILE; // unused
// static void (*enter_critical_section)() = (void *)ENTER_CRITICAL_SECTION; // unused
// static void (*exit_critical_section)() = (void *)EXIT_CRITICAL_SECTION; // unused
static void (*disable_interrupts)() = (void *)DISABLE_INTERRUPTS;
static void (*platform_init)() = (void *)PLATFORM_INIT;
static int (*find_boot_images)() = (void *)FIND_BOOT_IMAGES;
static int (*image_load_type)(uint32_t *addr, uint32_t *size, uint32_t type) = (void *)IMAGE_LOAD_TYPE;
static void (*prepare_and_jump)(uint32_t boot, void *entry, uint32_t arg) = (void *)PREPARE_AND_JUMP;

#endif
