/* K94AP (iPad 2,2), iOS 5.0.1 9A405, iBoot-1219.43.32 */

#ifndef CONFIG_H
#define CONFIG_H

#define CACHELINE_SIZE                 (0x40)

#define STAGE1_STACK                   (0x9FF47000)
#define STAGE1_HFS_CONTEXT             (0x9FF3EB80)
#define STAGE1_HFS_WRAPPER             (0x9FF13B21)

#define PRINTF                         (0x9FF2E9A0 + 1)
#define MEMSET                         (0x9FF2F010)
#define ARM_CLEAN_CACHES               (0x9FF1B084)
#define DISABLE_INTERRUPTS             (0x9FF00778)
#define PLATFORM_INIT                  (0x9FF187D0 + 1)
#define FIND_BOOT_IMAGES               (0x9FF00B58 + 1)
#define IMAGE_LOAD_TYPE                (0x9FF1DDFC + 1)
#define PREPARE_AND_JUMP               (0x9FF1977C + 1)

#define HEAP_METADATA                  (0x9FF3F0A0)
#define HEAP_BLOCKSIZE_SHIFT           0x5
#define HEAP_CHUNKS                    {0x9FF41680, 0x8C000000}

#define IMAGE3_PATCH                   (0x9FF14EE4)
#define IMAGE_LIST_PRINT               (0x9FF14AE4)

// #define DO_UPGRADE_ADDR                (0x9FF01248 + 1) 
// #define UPGRADE_PARTITION_PTR          (0x9FF012B8) (do_upgrade path)
// #define STRING_PARTITION_0             (0x9FF2FB29) (do_upgrade path)

#define IMAGE3_TYPE_IBOB               (0x69626F62)
#define IBOB_LOAD_ADDR                 (0x80000000)
#define IBOB_MAX_SIZE                  (0x00100000)
#define BOOT_IBOOT                     (2)

#endif
