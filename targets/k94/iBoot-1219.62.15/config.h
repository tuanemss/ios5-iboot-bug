/* K94AP (iPad 2,2), iOS 5.1.1 9B206, iBoot-1219.62.15 */

#ifndef CONFIG_H
#define CONFIG_H

#define CACHELINE_SIZE                 (0x20)

#define STAGE1_STACK                   (0x9FF47000)
#define STAGE1_HFS_CONTEXT             (0x9FF40BE0)
#define STAGE1_HFS_WRAPPER             (0x9FF151C1)

#define PRINTF                         (0x9FF30538 + 1)
// #define PLATFORM_RESET                 (0x9FF1AC74 + 1)
#define MEMSET                         (0x9FF30BA8)
#define ARM_CLEAN_CACHES               (0x9FF1C730)
#define DISABLE_INTERRUPTS             (0x9FF00778)
#define PLATFORM_INIT                  (0x9FF19E7C + 1)
#define FIND_BOOT_IMAGES               (0x9FF00B58 + 1)
#define IMAGE_LOAD_TYPE                (0x9FF1F4C0 + 1)
// #define ENV_SET                        (0x9FF13C68 + 1) 
// #define FS_MOUNT                       (0x9FF1F174 + 1) 
// #define FS_LOAD_FILE                   (0x9FF1F2F4 + 1) 
#define PREPARE_AND_JUMP               (0x9FF1AE28 + 1)

// #define ENTER_CRITICAL_SECTION         (0x9FF1B244 + 1) 
// #define EXIT_CRITICAL_SECTION          (0x9FF1B340 + 1) 

#define HEAP_METADATA                  (0x9FF41100)
#define HEAP_BLOCKSIZE_SHIFT           0x5
#define HEAP_CHUNKS                    {0x9FF43720, 0x8C000000}

#define IMAGE3_PATCH                   (0x9FF1658C)
#define IMAGE_LIST_PRINT               (0x9FF1618C)

#define IMAGE3_TYPE_IBOB               (0x69626F62)
#define IBOB_LOAD_ADDR                 (0x80000000)
#define IBOB_MAX_SIZE                  (0x00100000)
#define BOOT_IBOOT                     (2)

/*
#define DEBUG_ENABLED_PATCH_ADDR1      (0x9FF16B8C)
#define DEBUG_ENABLED_PATCH_ADDR2      (0x9FF16B8E)
#define SECURITY_CHECK_RANGE           (0x9FF1BEC4)
#define SECURITY_FLAG                  (0x9FF41B06)
*/

// #define DO_UPGRADE_ADDR                (0x9FF01248 + 1)
// #define UPGRADE_PARTITION_PTR          (0x9FF012B8) (do_upgrade path)
// #define STRING_PARTITION_0             (0x9FF316C1) (do_upgrade path)

#endif
