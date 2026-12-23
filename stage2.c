#include <sys/types.h>
#include "funcs.h"

#define THUMB_MOV_R0_1      (0x2001)
#define THUMB_MOV_R0_0      (0x2000)
#define THUMB_STR_R0_R3     (0x6018)
#define THUMB_BX_LR         (0x4770)

#define WRITE16(_addr, _val) *(volatile uint16_t *)(_addr) = (_val)
#define WRITE32(_addr, _val) *(volatile uint32_t *)(_addr) = (_val)

extern void heap_repair(void);

static void patches_apply(void) {
    /* RSA sigcheck patch */
    WRITE16(IMAGE3_PATCH, THUMB_MOV_R0_0);
    WRITE16(IMAGE3_PATCH + 2, THUMB_STR_R0_R3);

    /* Suppress find_boot_images() image-list dump */
    WRITE16(IMAGE_LIST_PRINT, THUMB_BX_LR);

    /* Patch do_upgrade partition: "2" -> "0" (nand0a - rootfs) */
    // WRITE32(UPGRADE_PARTITION_PTR, STRING_PARTITION_0); // unused (do_upgrade path)

    /* Enable debug */
    // WRITE16(DEBUG_ENABLED_PATCH_ADDR1, THUMB_MOV_R0_1);
    // WRITE16(DEBUG_ENABLED_PATCH_ADDR2, THUMB_MOV_R0_1);

    /* Bypass fs_load_file memory range permission check */
    // WRITE16(SECURITY_CHECK_RANGE, THUMB_MOV_R0_1);
    // WRITE16(SECURITY_CHECK_RANGE + 2, THUMB_BX_LR);
    // *(volatile uint8_t *)SECURITY_FLAG |= 1;

    arm_clean_caches();
}

void start(void) {
    uint32_t load_addr = IBOB_LOAD_ADDR;
    uint32_t load_size = IBOB_MAX_SIZE;

    /* Fix corrupted heap metadata */
    heap_repair();

    /* Apply iBoot runtime patches */
    patches_apply();

    disable_interrupts();
    platform_init();
    find_boot_images();

    int ret = image_load_type(&load_addr, &load_size, IMAGE3_TYPE_IBOB);
    if (ret != 0) {
        printf("[!] image_load_type(ibob) failed: %d\n", ret);
        while (1);
    }

    prepare_and_jump(BOOT_IBOOT, (void *)load_addr, 0);
    while (1);
}
