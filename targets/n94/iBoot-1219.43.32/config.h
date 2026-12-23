/*
  N94AP (iPhone 4,1), iOS 5.0.1 9A405, iBoot-1219.43.32
  chunk 0
 */

#ifndef CONFIG_H
#define CONFIG_H

#define CACHELINE_SIZE                 (0x20) 

#define STAGE1_STACK                   (0x9FF48780)
#define STAGE1_HFS_CONTEXT             (0x9FF395E0)
#define STAGE1_HFS_WRAPPER             (0x9FF137E8 + 1)

#define PRINTF                         (0x9FF2AE34 + 1)
#define MEMSET                         (0x9FF2B4A4)
#define ARM_CLEAN_CACHES               (0x9FF1AD00)
#define DISABLE_INTERRUPTS             (0x9FF00778)
#define PLATFORM_INIT                  (0x9FF182A0 + 1)
#define FIND_BOOT_IMAGES               (0x9FF00B58 + 1)
#define IMAGE_LOAD_TYPE                (0x9FF1D86C + 1)
#define PREPARE_AND_JUMP               (0x9FF1924C + 1)
#define FS_LOAD_FILE                   (0x9FF1D6A0 + 1)

#define HEAP_METADATA                  (0x9FF39B00)
#define HEAP_BLOCKSIZE_SHIFT           0x5
#define HEAP_CHUNKS                    {0x9FF39A20, 0x8C000000}

#define IMAGE3_PATCH                   (0x9FF14BAC)
#define IMAGE_LIST_PRINT               (0x9FF147AC)

// #define BOOT_PARTITION                 (0x9FF01249)
// #define UPGRADE_PARTITION_PTR          (0x9FF012B8)
// #define STRING_PARTITION_0             (0x9FF2BFB9)

#define IMAGE3_TYPE_IBOT               (0x69626F74)
#define IMAGE3_TYPE_IBOB               (0x69626F62)
#define IBOB_LOAD_ADDR                 (0x80000000)
#define IBOB_MAX_SIZE                  (0x00100000)
#define BOOT_IBOOT                     (2)

#endif
