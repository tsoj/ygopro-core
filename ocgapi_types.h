/*
 * Copyright (c) 2019-2025, Edoardo Lolletti (edo9300) <edoardo762@gmail.com>
 *
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */
#ifndef OCGAPI_TYPES_H
#define OCGAPI_TYPES_H
#include <stdint.h>

#define OCG_VERSION_MAJOR 11
#define OCG_VERSION_MINOR 0

typedef enum OCG_LogTypes {
	OCG_LOG_TYPE_ERROR,
	OCG_LOG_TYPE_FROM_SCRIPT,
	OCG_LOG_TYPE_FOR_DEBUG,
	OCG_LOG_TYPE_UNDEFINED
}OCG_LogTypes;

typedef enum OCG_DuelCreationStatus {
	OCG_DUEL_CREATION_SUCCESS,
	OCG_DUEL_CREATION_NO_OUTPUT,
	OCG_DUEL_CREATION_NOT_CREATED,
	OCG_DUEL_CREATION_NULL_DATA_READER,
	OCG_DUEL_CREATION_NULL_SCRIPT_READER,
	OCG_DUEL_CREATION_INCOMPATIBLE_LUA_API,
	OCG_DUEL_CREATION_NULL_RNG_SEED
}OCG_DuelCreationStatus;

typedef enum OCG_DuelStatus {
	OCG_DUEL_STATUS_END,
	OCG_DUEL_STATUS_AWAITING,
	OCG_DUEL_STATUS_CONTINUE
}OCG_DuelStatus;

typedef void* OCG_Duel;

/* Purpose tag for each random draw, passed to OCG_RNGHook so a host can
 * distinguish private randomness (deck/hand/set-card shuffles — never exposed
 * to players) from public randomness (coin, dice, random-select, scripted
 * Duel.GetRandomNumber — observable in real time by both players). */
typedef enum OCG_RNGPurpose {
	OCG_RNG_PURPOSE_SHUFFLE,        /* private: deck/hand/extra/set-card shuffle */
	OCG_RNG_PURPOSE_COIN,           /* public:  TossCoin */
	OCG_RNG_PURPOSE_DICE,           /* public:  TossDice */
	OCG_RNG_PURPOSE_RANDOM_SELECT,  /* public:  Group.RandomSelect / random pick */
	OCG_RNG_PURPOSE_SCRIPT          /* public:  Duel.GetRandomNumber */
}OCG_RNGPurpose;

/* Optional host hook over the duel's uniform-integer RNG. When set on
 * OCG_DuelOptions, every random draw is delegated here instead of the internal
 * PRNG; the hook must return a uniformly-distributed integer in [low, high].
 * When null, the internal Xoshiro256** seeded from OCG_DuelOptions.seed is used
 * (default, unchanged behavior). */
typedef int32_t (*OCG_RNGHook)(void* payload, int purpose, int32_t low, int32_t high);

typedef struct OCG_CardData {
	uint32_t code;
	uint32_t alias;
	uint16_t* setcodes;
	uint32_t type;
	uint32_t level;
	uint32_t attribute;
	uint64_t race;
	int32_t attack;
	int32_t defense;
	uint32_t lscale;
	uint32_t rscale;
	uint32_t link_marker;
}OCG_CardData;

typedef struct OCG_Player {
	uint32_t startingLP;
	uint32_t startingDrawCount;
	uint32_t drawCountPerTurn;
}OCG_Player;

typedef void (*OCG_DataReader)(void* payload, uint32_t code, OCG_CardData* data);
typedef void (*OCG_DataReaderDone)(void* payload, OCG_CardData* data);
typedef int (*OCG_ScriptReader)(void* payload, OCG_Duel duel, const char* name);
typedef void (*OCG_LogHandler)(void* payload, const char* string, int type);

typedef struct OCG_DuelOptions {
	uint64_t seed[4];
	uint64_t flags;
	OCG_Player team1;
	OCG_Player team2;
	OCG_DataReader cardReader;
	void* payload1; /* relayed to cardReader */
	OCG_ScriptReader scriptReader;
	void* payload2; /* relayed to scriptReader */
	OCG_LogHandler logHandler;
	void* payload3; /* relayed to errorHandler */
	OCG_DataReaderDone cardReaderDone;
	void* payload4; /* relayed to cardReaderDone */
	uint8_t enableUnsafeLibraries;
	OCG_RNGHook rngHook; /* optional; if null, the internal PRNG is used */
	void* rngPayload; /* relayed to rngHook */
}OCG_DuelOptions;

typedef struct OCG_NewCardInfo {
	uint8_t team; /* either 0 or 1 */
	uint8_t duelist; /* index of original owner */
	uint32_t code;
	uint8_t con;
	uint32_t loc;
	uint32_t seq;
	uint32_t pos;
}OCG_NewCardInfo;

typedef struct OCG_QueryInfo {
	uint32_t flags;
	uint8_t con;
	uint32_t loc;
	uint32_t seq;
	uint32_t overlay_seq;
}OCG_QueryInfo;

#endif /* OCGAPI_TYPES_H */
