#pragma once

/// @brief The Pico Loader API version supported by this header file.
#define PICO_LOADER_API_VERSION     4

/// @brief Enum to specify the drive to boot from.
typedef enum
{
    /// @brief Flashcard through DLDI.
    PLOAD_BOOT_DRIVE_DLDI = 0,

    /// @brief DSi SD card.
    PLOAD_BOOT_DRIVE_DSI_SD = 1,

    /// @brief AGB semihosting on the IS-NITRO-EMULATOR.
    PLOAD_BOOT_DRIVE_AGB_SEMIHOSTING = 2,

    /// @brief Flag to indicate that a multiboot rom needs to be loaded that is already in memory.
    PLOAD_BOOT_DRIVE_MULTIBOOT_FLAG = 1u << 15
} PicoLoaderBootDrive;

/// @brief Enum to specify the language games see. Values match the DS/DSi firmware language numbering.
typedef enum
{
    PLOAD_GAME_LANGUAGE_JAPANESE = 0,
    PLOAD_GAME_LANGUAGE_ENGLISH  = 1,
    PLOAD_GAME_LANGUAGE_FRENCH   = 2,
    PLOAD_GAME_LANGUAGE_GERMAN   = 3,
    PLOAD_GAME_LANGUAGE_ITALIAN  = 4,
    PLOAD_GAME_LANGUAGE_SPANISH  = 5,
    PLOAD_GAME_LANGUAGE_CHINESE  = 6,
    PLOAD_GAME_LANGUAGE_KOREAN   = 7,
    PLOAD_GAME_LANGUAGE_AUTO     = 0xFF
} PicoLoaderGameLanguage;

/// @brief Struct containing the load params.
typedef struct
{
    /// @brief The path of the rom to load.
    char romPath[256];

    /// @brief The path to the save file to use.
    char savePath[256];

    /// @brief The actual length of the argv arguments buffer.
    u32 argumentsLength;

    /// @brief Argv arguments buffer.
    char arguments[256];
} pload_params_t;

/// @brief Struct representing the API version 2 part of the header of picoLoader7.bin.
typedef struct
{
    /// @brief The path of the rom to return to when exiting an application.
    ///        When this path is not set, no bootstub will be patched into homebrew applications.
    char launcherPath[256];
} pload_header7_v2_t;

/// @brief Struct representing a single Action Replay cheat opcode.
typedef struct
{
    u32 a;
    u32 b;
} pload_cheat_opcode_t;

/// @brief Struct representing a single Action Replay cheat.
typedef struct
{
    u32 length;
    pload_cheat_opcode_t opcodes[1];
} pload_cheat_t;

/// @brief Struct representing one or more cheats.
typedef struct
{
    u32 length;
    u32 numberOfCheats;
    pload_cheat_t firstCheat;
} pload_cheats_t;

/// @brief Struct representing the API version 3 part of the header of picoLoader7.bin.
typedef struct
{
    const pload_cheats_t* cheats;
} pload_header7_v3_t;

/// @brief Struct representing the API version 4 part of the header of picoLoader7.bin.
typedef struct
{
    u16 reserved;
    u16 gameLanguage;
} pload_header7_v4_t;

/// @brief Magic of the Pico Loader Enhanced part of the header ('PLE1').
#define PLOAD_ENHANCED_MAGIC    0x31454C50

/// @brief Struct representing the Pico Loader Enhanced part of the header of picoLoader7.bin.
typedef struct
{
    const u32 magic;
    u32 flags;
    u16 exitComboKeys;
    u16 reserved;
} pload_header7_enhanced_t;

/// @brief Struct representing the header of picoLoader7.bin.
typedef struct
{
    void* const entryPoint;
    void* dldiDriver;
    u16 bootDrive;
    const u16 apiVersion;
    pload_params_t loadParams;
    pload_header7_v2_t v2;
    pload_header7_v3_t v3;
    pload_header7_v4_t v4;
    u32 reservedForOfficialParts[26];
    pload_header7_enhanced_t enhanced;
} pload_header7_t;
