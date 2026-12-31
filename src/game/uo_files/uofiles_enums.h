/**
* @file uofiles_enums.h
*
*/

#ifndef _INC_UOFILES_ENUMS_H
#define _INC_UOFILES_ENUMS_H

/*
* @brief Movement type for ships
* From packet 0xBF.0x32: 0 = Stop Movement, 1 = One Tile Movement, 2 = Normal Movement
*/
enum ShipMovementType : int
{
    SMT_STOP,   // No movement
    SMT_SLOW,   // 1 tile movement
    SMT_NORMAL  // normal movement
};

/*
* @Speed type for ships
* this has to sync with the outgoing 0xF6 packet
*/
enum ShipMovementSpeed : int
{
    SMS_STOP,    // 0x0 = no movement
    SMS_NORMAL,  // 0x01 = one tile
    SMS_ROWBOAT, // 0x02 = rowboat
    SMS_SLOW,    // 0x03 = slow
    SMS_FAST     // 0x04 = fast
};

// 20 colors of 10 hues and 5 brightnesses, which gives us 1000 colors.
//  plus black, and default.
// Skin color is similar, except there are 7 basic colors of 8 hues.
// For hair there are 7 colors of 7 hues.

enum HUE_CODE
{
    HUE_DEFAULT			= 0x0000,

    HUE_BLUE_LOW		= 0x0002,	// lowest dyeable color.
    HUE_BLUE_NAVY		= 0x0003,
    HUE_RED_DARK		= 0x0020,
    HUE_RED				= 0x0022,
    HUE_ORANGE			= 0x002b,
    HUE_YELLOW			= 0x0035,
    HUE_GREEN_LIGHT		= 0x0040,

    HUE_BLUE_DARK		= 0x0061,
    HUE_BLUE			= 0x0062,
    HUE_BLUE_LIGHT		= 0x0063,

    HUE_GRAY_DARK		= 0x0386,	// gray range.
    HUE_GRAY			= 0x0387,
    HUE_GRAY_LIGHT		= 0x0388,

    HUE_TEXT_DEF		= 0x03b2,	// NPC speech default: light gray color.
	HUE_SAY_DEF			= 0x0034,	// Player speech default: yellow
	HUE_EMOTE_DEF		= 0x0022,	// Default emote color.

    HUE_DYE_HIGH		= 0x03e9,	// highest dyeable color = 1001

    HUE_SKIN_LOW		= 0x03EA,
    HUE_SKIN_HIGH		= 0x0422,

    // Strange mixed colors.
    HUE_HAIR_LOW		= 0x044e,	// valorite
    HUE_WHITE			= 0x0481,	// white....yup! a REAL white...
    HUE_STONE			= 0x0482,	// kinda like rock when you do it to a monster.....mabey for the Stone Harpy?
    HUE_HAIR_HIGH		= 0x04ad,

    HUE_GARGSKIN_LOW	= 0x06DB,	// lowest gargoyle skin color
    HUE_GARGSKIN_HIGH	= 0x06F3,	// highest

    HUE_MASK_LO			= 0x07FF,	// mask for items. (not really a valid thing to do i know)

    HUE_QTY				= 3000,		// 0x0bb8 Number of valid colors in hue table.
    HUE_MASK_HI			= 0x0FFF,

    HUE_TRANSLUCENT		= 0x4000,	// almost invis. may crash if not equipped ?
    HUE_UNDERWEAR		= 0x8000	// Only can be used on humans.
};


enum SOUND_CODE
{
    SOUND_NONE			= 0,
    SOUND_ANVIL			= 0x2A,
	SOUND_DROP_GOLD1	= 0x32,
	SOUND_DROP_GOLD2	= 0x37,
	SOUND_HAMMER		= 0x42,
	SOUND_LEATHER		= 0x48,
	SOUND_RUSTLE		= 0x4F,
	SOUND_TURN_PAGE		= 0x55,		// open spellbook
	SOUND_USE_CLOTH		= 0x57,
	SOUND_SPELL_FIZZLE	= 0x5C,
	SOUND_OPEN_METAL	= 0x0EC,	// open bank box.
	SOUND_SFX6			= 0xF9,
    SOUND_HOOF_MARBLE_1	= 0x121,	// marble echoing sound. (horse)
    SOUND_HOOF_MARBLE_2	= 0x122,
    SOUND_HOOF_BRIDGE_1 = 0x123,
    SOUND_HOOF_BRIDGE_2 = 0x124,
    SOUND_HOOF_DIRT_1	= 0x125,
    SOUND_HOOF_DIRT_2	= 0x126,
    SOUND_HOOF_QUIET_1	= 0x129,	// quiet
    SOUND_HOOF_QUIET_2	= 0x12a,	// quiet, horse run on grass.
    SOUND_FEET_STONE_1	= 0x12b,	// on stone (default)
    SOUND_FEET_STONE_2	= 0x12c,
    SOUND_FEET_GRASS_1	= 0x12d,
    SOUND_FEET_GRASS_2	= 0x12e,
    SOUND_FEET_PAVE_1	= 0x12f,	// on slate sound
    SOUND_FEET_PAVE_2	= 0x130,
    SOUND_HIT_10		= 0x13e,
	SOUND_TELEPORT		= 0x1FE,
	SOUND_FLAMESTRIKE	= 0x208,
	SOUND_FLAME5		= 0x227,
    SOUND_GHOST_1		= 382,
    SOUND_GHOST_2       = 383,
    SOUND_GHOST_3       = 384,
    SOUND_GHOST_4       = 385,
    SOUND_GHOST_5       = 386,
    SOUND_SWORD_1		= 0x23b,
    SOUND_SWORD_7		= 0x23c,
    SOUND_SNIP			= 0x248,
	SOUND_SCRIBE		= 0x249,
	SOUND_SPIRITSPEAK	= 0x24A,
	SOUND_CROSSBOW		= 0x2B1,
	SOUND_DROP_MONEY1	= 0x2E4,
	SOUND_DROP_MONEY2	= 0x2E5,
	SOUND_DROP_MONEY3	= 0x2E6,
	SOUND_GLASS_BREAK4	= 0x390,

	// Special sounds: they are internally converted to the right sound.
	//	These are used because some creatures do not have sound IDs sequentially ordered in the sound file
	//	(or they do not have a sound, so we mix different sounds).
	SOUND_SPECIAL_HUMAN	= 0x900
};


enum ANIM_TYPE	// not all creatures animate the same for some reason.
{
    ANIM_WALK_UNARM		= 0x00,	// Walk (unarmed)

    // human anim. (supported by all humans)
    ANIM_WALK_ARM			= 0x01,	// Walk (armed) (but not war mode)
    ANIM_RUN_UNARM			= 0x02,	// Run (unarmed)
    ANIM_RUN_ARMED			= 0x03,	// Run (armed)
    ANIM_STAND				= 0x04,	// armed or unarmed.
    ANIM_FIDGET1			= 0x05,	// Look around
    ANIM_FIDGET_YAWN		= 0x06,	// Fidget, Yawn
    ANIM_STAND_WAR_1H		= 0x07,	// Stand for 1 hand attack.
    ANIM_STAND_WAR_2H		= 0x08,	// Stand for 2 hand attack.
    ANIM_ATTACK_WEAPON		= 0x09,	// 1H generic melee swing, any weapon.
    ANIM_ATTACK_1H_SLASH	= 0x09,
    ANIM_ATTACK_1H_PIERCE	= 0x0a,
    ANIM_ATTACK_1H_BASH		= 0x0b,
    ANIM_ATTACK_2H_BASH		= 0x0c,
    ANIM_ATTACK_2H_SLASH	= 0x0d,
    ANIM_ATTACK_2H_PIERCE	= 0x0e,
    ANIM_WALK_WAR			= 0x0f,	// Walk (warmode)
    ANIM_CAST_DIR			= 0x10,	// Directional spellcast
    ANIM_CAST_AREA			= 0x11,	// Area-effect spellcast
    ANIM_ATTACK_BOW			= 0x12,	// Bow attack / Mounted bow attack
    ANIM_ATTACK_XBOW		= 0x13,	// Crossbow attack
    ANIM_GET_HIT			= 0x14,	// Take a hit
    ANIM_DIE_BACK			= 0x15,	// (Die onto back)
    ANIM_DIE_FORWARD		= 0x16,	// (Die onto face)
    ANIM_BLOCK				= 0x1e,	// Dodge, Shield Block
    ANIM_ATTACK_WRESTLE		= 0x1f,	// Punch - attack while walking ?
    ANIM_BOW				= 0x20, // =32
    ANIM_SALUTE				= 0x21,
    ANIM_EAT				= 0x22,

    // don't use these directly these are just for translation.
    // Human on horseback
    ANIM_HORSE_RIDE_SLOW	= 0x17,
    ANIM_HORSE_RIDE_FAST	= 0x18,
    ANIM_HORSE_STAND		= 0x19,
    ANIM_HORSE_ATTACK		= 0x1a,
    ANIM_HORSE_ATTACK_BOW	= 0x1b,
    ANIM_HORSE_ATTACK_XBOW	= 0x1c,
    ANIM_HORSE_SLAP			= 0x1d,

    ANIM_QTY_MAN			= 35,	// 0x23

    ANIM_MAN_SIT			= 35,

    // monster anim	- (not all anims are supported for each creature)
    ANIM_MON_WALK 			= 0x00,
    ANIM_MON_STAND			= 0x01,
    ANIM_MON_DIE1			= 0x02,	// back
    ANIM_MON_DIE2			= 0x03, // fore or side.
    ANIM_MON_ATTACK1		= 0x04,	// ALL creatures have at least this attack.
    ANIM_MON_ATTACK2		= 0x05,	// swimming monsteers don't have this.
    ANIM_MON_ATTACK3		= 0x06,
    ANIM_MON_AttackBow		= 0x07, // air/fire elem = flail arms.
    ANIM_MON_AttackXBow		= 0x08,	// Misc Roll over,
    ANIM_MON_AttackThrow    = 0x09,
    ANIM_MON_GETHIT 		= 0x0a,
    ANIM_MON_PILLAGE		= 0x0b,	// 11 = Misc, Stomp, slap ground, lich conjure.
    ANIM_MON_Stomp			= 0x0c,	// Misc Cast, breath fire, elem creation.
    ANIM_MON_Cast2			= 0x0d,	// 13 = Trolls don't have this.
    ANIM_MON_Cast3          = 0x0e,
    ANIM_MON_BlockRight		= 0x0f,
    ANIM_MON_BlockLeft		= 0x10,
    ANIM_MON_FIDGET1		= 0x11,	// 17=Idle
    ANIM_MON_FIDGET2		= 0x12,	// 18
    ANIM_MON_FLY			= 0x13,
    ANIM_MON_LAND			= 0x14,	// TakeOff
    ANIM_MON_DIE_FLIGHT		= 0x15,	// GetHitInAir

    ANIM_QTY_MON			= 22,

    // animals. (Most All animals have all anims)
    ANIM_ANI_WALK			= 0x00,
    ANIM_ANI_RUN			= 0x01,
    ANIM_ANI_STAND			= 0x02,
    ANIM_ANI_EAT			= 0x03,
    ANIM_ANI_ALERT			= 0x04, // not all have this.
    ANIM_ANI_ATTACK1		= 0x05,
    ANIM_ANI_ATTACK2		= 0x06,
    ANIM_ANI_GETHIT 		= 0x07,
    ANIM_ANI_DIE1 			= 0x08,
    ANIM_ANI_FIDGET1		= 0x09,	// Idle
    ANIM_ANI_FIDGET2		= 0x0a,
    ANIM_ANI_SLEEP			= 0x0b,	// lie down (not all have this)
    ANIM_ANI_DIE2			= 0x0c,

    ANIM_QTY_ANI            = 13,

    //UOP anims
    ANIM_UOP_WALK_COMBAT    = 0,
    ANIM_UOP_STAND_COMBAT   = 1,
    ANIM_UOP_DIE_BACKWARD   = 2,
    ANIM_UOP_DIE_FORWARD    = 3,
    ANIM_UOP_ATTACK_1       = 4,
    ANIM_UOP_ATTACK_2       = 5,

    ANIM_UOP_GETHIT         = 10,
    ANIM_UOP_PILLAGE        = 11,
    ANIM_UOP_CAST_1         = 12,
    ANIM_UOP_CAST_2         = 13,

    ANIM_UOP_BLOCK          = 15,

    ANIM_UOP_FLY            = 19,

    ANIM_UOP_WALK           = 22,
    ANIM_UOP_SPECIAL        = 23,
    ANIM_UOP_RUN            = 24,
    ANIM_UOP_STAND          = 25,
    ANIM_UOP_FIDGET         = 26,
    ANIM_UOP_ROAR           = 27,
    ANIM_UOP_PEACE_TO_COMBAT = 28,
    ANIM_UOP_WALK_MOUNTED   = 29, //Or Boss Special 1
    ANIM_UOP_RUN_MOUNTED    = 30, //Or Boss Special 2
    ANIM_UOP_STAND_MOUNTED  = 31,

    //Missing actions
    ANIM_ALERT              = 35,
    ANIM_THROW              = 36,
    ANIM_PILLAGE            = 37,
    ANIM_STOMP              = 38,
    ANIM_FLY                = 39,
    ANIM_LAND               = 40,
    ANIM_GETHIT_AIR         = 41,
    ANIM_SUMMON             = 42,
    ANIM_SPECIAL            = 43,   //UOP anims
    ANIM_BOSS_SPECIAL_1     = 44,   //Only few UOP anims: Order Variant, Chaos Variant, Stygian Dragon, Scalis
    ANIM_BOSS_SPECIAL_2     = 45,   //Only few UOP anims: Order Variant, Chaos Variant, Stygian Dragon, Scalis

    ANIM_QTY		= 0x32,
    ANIM_MASK_MAX   = 64    // CCharBase::m_Anims bitmask can hold a maximum of 64 values (1 << 63)
};


enum ANIM_TYPE_NEW	// not all creatures animate the same for some reason. http://img546.imageshack.us/img546/5439/uonewanimstable2.png
{
    NANIM_ATTACK		= 0x00,		// 8 SUB ANIMATIONS, VARIATION 0-*
    NANIM_BLOCK			= 0x01,		// VARIATION 0-1
    NANIM_BLOCK2		= 0x02,		// MONSTERS, VARIATION 0-1
    NANIM_DEATH			= 0x03,		// VARIATION 0-1
    NANIM_GETHIT		= 0x04,		// VARIATION 0-*
    NANIM_IDLE			= 0x05,
    NANIM_EAT			= 0x06,
    NANIM_EMOTE			= 0x07,		// 2 SUB ANIMATIONS
    NANIM_ANGER			= 0x08,
    NANIM_TAKEOFF		= 0x09,
    NANIM_LANDING		= 0x0a,
    NANIM_SPELL			= 0x0b,		// 2 SUB ANIMATIONS
    NANIM_UNKNOWN1		= 0x0c,		// According to RUOSI now this is StartCombat
    NANIM_UNKNOWN2		= 0x0d,		// and this one EndCombat (Maybe only for EC?)
    NANIM_PILLAGE		= 0x0e,		// Human/Animal (eat), Monster (pillage)
    NANIM_RISE			= 0x0f,		// Used on character creation (Only EC)

    NANIM_QTY = 16,

    NANIM_ATTACK_WRESTLING	= 0x00,
    NANIM_ATTACK_BOW		= 0x01,
    NANIM_ATTACK_CROSSBOW	= 0x02,
    NANIM_ATTACK_1H_BASH	= 0x03,
    NANIM_ATTACK_1H_SLASH	= 0x04,
    NANIM_ATTACK_1H_PIERCE	= 0x05,
    NANIM_ATTACK_2H_BASH	= 0x06,
    NANIM_ATTACK_2H_SLASH	= 0x07,
    NANIM_ATTACK_2H_PIERCE	= 0x08,
    NANIM_ATTACK_THROWING	= 0x09,

    NANIM_ATTACK_QTY = 10,

    NANIM_EMOTE_BOW		= 0x00,
    NANIM_EMOTE_SALUTE	= 0x01,

    NANIM_EMOTE_QTY = 2,

    NANIM_SPELL_NORMAL	= 0x00,
    NANIM_SPELL_SUMMON	= 0x01,

    NANIM_SPELL_QTY = 2,

};

enum ANIM_TYPE_FLAGS
{
    //Mobtypes.txt
    ATFLAG_None                             = 0x00000,
    ATFLAG_Use10IfHittedWhileFlying         = 0x00001,
    ATFLAG_Use2IfHittedWhileRunning         = 0x00002,
    ATFLAG_IdleAt8Frame                     = 0x00004,
    ATFLAG_CanFlying                        = 0x00008,
    ATFLAG_Unknown10                        = 0x00010, //HUMAN 10, Unknown
    ATFLAG_CalculateOffsetLowGroupExtended  = 0x00020, //Animal in Monster Slot
    ATFLAG_CalculateOffsetByLowGroup        = 0x00040, //Monster in Animal slot
    ATFLAG_ReplaceAttack1With2              = 0x00080,
    ATFLAG_ReplaceGetHitBlockPillage        = 0x00100,
    ATFLAG_ReplaceFlyAction                 = 0x00200,
    ATFLAG_CalculateOffsetByPeopleGroup     = 0x00400,  //Animal or Monster in People slot: doesn't seems to be used
    ATFLAG_Unknown800                       = 0x00800, //MONSTER 800, unknown: Corpser, Gazer, Reaper
    ATFLAG_StompAction                      = 0x01000,
    ATFLAG_Unknown2000                      = 0x02000,   //Used for UOP but unknown
    ATFLAG_Unknown4000                      = 0x04000,   //ANIMAL 4000, Unknown (Open Animal Backpack?) Polar Bear, HIRYU, Ridgeback, Savage Ridgeback, Giant Beetle
    ATFLAG_Unknown8000                      = 0x08000,   //HUMAN 8000, Unknown
    ATFLAG_UseUopAnimation                  = 0x10000,
    ATFLAG_HumanPaperdoll                   = 0x20000,  //Let Open Paperdoll in Standard Client
    ATFLAG_Unknown40000                     = 0x40000,  //Unused
    ATFLAG_Unknown80000                     = 0x80000,   //Unused

    //Custom in monster script ANIM=
    //The default configuration is with this actions:
    // 0 (Walk), 1 (Stand), 2 (Die1), 3 (Die2),
    // 4 (Attack1), 5 (Attack2), 6 (Attack3),
    // 10 (GetHit), 11 (Pillage), 15 (Block Right), 16 (Block Left),
    // 17 (Idle), 18 (Fidget)
    AFLAG_CUST_MON_NO_DIE2                  = 0x01,
    AFLAG_CUST_MON_NO_ATTACK1               = 0x02,
    AFLAG_CUST_MON_NO_ATTACK2               = 0x04,
    AFLAG_CUST_MON_NO_ATTACK3               = 0x08,
    AFLAG_CUST_MON_NO_GETHIT                = 0x10,
    AFLAG_CUST_MON_NO_PILLAGE               = 0x20,
    AFLAG_CUST_MON_STOMP                    = 0x40,
    AFLAG_CUST_MON_CAST2                    = 0x80,
    AFLAG_CUST_MON_CAST3                    = 0x100,
    AFLAG_CUST_MON_NO_BLOCKR                = 0x200,
    AFLAG_CUST_MON_NO_BLOCKL                = 0x400,
    AFLAG_CUST_MON_NO_FIDGET1               = 0x800,
    AFLAG_CUST_MON_NO_FIDGET2               = 0x1000,
    AFLAG_CUST_MON_FLY                      = 0x2000,
    AFLAG_CUST_MON_ATTACKSFROM9             = 0x10000,

    //Custom in animal script ANIM=
    //The default configuration is with all actions: 1 - 12
    AFLAG_CUST_ANI_NO_EAT                   = 0x01,
    AFLAG_CUST_ANI_NO_ALERT                 = 0x02,
    AFLAG_CUST_ANI_NO_ATTACK2               = 0x04,
    AFLAG_CUST_ANI_NO_GETHIT                = 0x08,
    AFLAG_CUST_ANI_NO_FIDGET1               = 0x10,
    AFLAG_CUST_ANI_NO_FIDGET2               = 0x20,
    AFLAG_CUST_ANI_NO_LIEDOWN               = 0x40,
    AFLAG_CUST_ANI_NO_DIE2                  = 0x80
};


enum CRESND_TYPE	// Placeholders (not real sound IDs): the SoundChar method chooses the best sound for each creature
{
	CRESND_RAND = -1,	// pick up randomly CRESND_IDLE or CRESND_NOTICE
    CRESND_IDLE = 0,	// just random noise. or default "no" response
    CRESND_NOTICE = 1,			// just random noise. or default "yes" response

	CRESND_HIT = 2,
    CRESND_GETHIT = 3,
    CRESND_DIE = 4
};


enum FONT_TYPE : unsigned short
{
    FONT_BOLD,		// 0 - Bold Text = Large plain filled block letters.
    FONT_SHAD,		// 1 - Text with shadow = small gray
    FONT_BOLD_SHAD,	// 2 - Bold+Shadow = Large Gray block letters.
    FONT_NORMAL,	// 3 - Normal (default) = Filled block letters.
    FONT_GOTH,		// 4 - Gothic = Very large blue letters.
    FONT_ITAL,		// 5 - Italic Script
    FONT_SM_DARK,	// 6 - Small Dark Letters = small Blue
    FONT_COLOR,		// 7 - Colorful Font (Buggy?) = small Gray (hazy)
    FONT_RUNE,		// 8 - Rune font (Only use capital letters with this!)
    FONT_SM_LITE,	// 9 - Small Light Letters = small roman gray font.
    FONT_QTY
};


enum AFFIX_TYPE
{
    AFFIX_APPEND  = 0x0,	// 0 - Append affix to end of message
    AFFIX_PREPEND = 0x1,	// 1 - Prepend affix to front of message
    AFFIX_SYSTEM  = 0x2		// 2 - Message is displayed as a system message
};


enum DIR_TYPE	// Walking directions. m_dir
{
    DIR_INVALID = -1,

    DIR_N = 0,
    DIR_NE = 1,
    DIR_E = 2,
    DIR_SE = 3,
    DIR_S = 4,
    DIR_SW = 5,
    DIR_W = 6,
    DIR_NW = 7,
    DIR_QTY = 8,		// Also means "Center"

    DIR_ANIM_QTY = 5,	// Seems we only need 5 pics for an anim, assume ALL bi-symetrical creatures
    DIR_MASK_RUNNING = 0x80
};


/**
* @enum    STAT_TYPE
*
* @brief   Character stats.
*/
enum STAT_TYPE
{
    STAT_NONE = -1,
    STAT_STR = 0,
    STAT_INT = 1,
    STAT_DEX = 2,
    STAT_BASE_QTY = 3,
    STAT_FOOD = 3,      // just used as a regen rate. (as karma does not decay)
    STAT_QTY
    // MaxHits  (4)
    // MaxMana  (5)
    // MaxStam  (6)
    // MaxFood  (7)
};

enum SKILL_TYPE	: int // List of skill numbers (things that can be done at a given time)
{
    SKILL_NONE = -1,

    SKILL_ALCHEMY = 0,
    SKILL_ANATOMY = 1,
    SKILL_ANIMALLORE = 2,
    SKILL_ITEMID = 3,
    SKILL_ARMSLORE = 4,
    SKILL_PARRYING = 5,
    SKILL_BEGGING = 6,
    SKILL_BLACKSMITHING = 7,
    SKILL_BOWCRAFT = 8,
    SKILL_PEACEMAKING = 9,
    SKILL_CAMPING = 10,
    SKILL_CARPENTRY = 11,
    SKILL_CARTOGRAPHY = 12,
    SKILL_COOKING = 13,
    SKILL_DETECTINGHIDDEN = 14,
    SKILL_ENTICEMENT = 15,
    SKILL_EVALINT = 16,
    SKILL_HEALING = 17,
    SKILL_FISHING = 18,
    SKILL_FORENSICS = 19,
    SKILL_HERDING = 20,
    SKILL_HIDING = 21,
    SKILL_PROVOCATION = 22,
    SKILL_INSCRIPTION = 23,
    SKILL_LOCKPICKING = 24,
    SKILL_MAGERY = 25,
    SKILL_MAGICRESISTANCE = 26,
    SKILL_TACTICS = 27,
    SKILL_SNOOPING = 28,
    SKILL_MUSICIANSHIP = 29,
    SKILL_POISONING = 30,
    SKILL_ARCHERY = 31,
    SKILL_SPIRITSPEAK = 32,
    SKILL_STEALING = 33,
    SKILL_TAILORING = 34,
    SKILL_TAMING = 35,
    SKILL_TASTEID = 36,
    SKILL_TINKERING = 37,
    SKILL_TRACKING = 38,
    SKILL_VETERINARY = 39,
    SKILL_SWORDSMANSHIP = 40,
    SKILL_MACEFIGHTING = 41,
    SKILL_FENCING = 42,
    SKILL_WRESTLING = 43,
    SKILL_LUMBERJACKING = 44,
    SKILL_MINING = 45,
    SKILL_MEDITATION = 46,
    SKILL_STEALTH = 47,
    SKILL_REMOVETRAP = 48,
    //AOS
    SKILL_NECROMANCY = 49,
    SKILL_FOCUS = 50,
    SKILL_CHIVALRY = 51,
    //SE
    SKILL_BUSHIDO = 52,
    SKILL_NINJITSU = 53,
    //ML
    SKILL_SPELLWEAVING = 54,
    //SA
    SKILL_MYSTICISM = 55,
    SKILL_IMBUING = 56,
    SKILL_THROWING = 57,

    /**
     * Skill level limit. Should not be used directly, most cases are covered by g_Cfg.m_iMaxSkill instead
    */
    SKILL_QTY = 99,

    // Actions a npc will perform. (no need to track skill level for these)
    NPCACT_FOLLOW_TARG = 100,	// following a char.
    NPCACT_STAY = 101,
    NPCACT_GOTO = 102,			// Go to a location x,y. Pet command
    NPCACT_WANDER = 103,		// Wander aimlessly.
    NPCACT_LOOKING = 104,		// just look around intently (UNUSED?).
    NPCACT_FLEE = 105,			// Run away from target. m_Act_UID
    NPCACT_TALK = 106,			// Talking to my target. m_Act_UID
    NPCACT_TALK_FOLLOW = 107,	// m_Act_UID / m_Fight_Targ_UID.
    NPCACT_GUARD_TARG = 108,	// Guard a targetted object. m_Act_UID
    NPCACT_GO_HOME = 109,
    NPCACT_BREATH = 110,		// Using breath weapon. on m_Fight_Targ_UID.
    NPCACT_RIDDEN = 111,		// Being ridden or shrunk as figurine.
    NPCACT_THROWING = 112,		// Throwing a stone at m_Fight_Targ_UID.
    NPCACT_TRAINING = 113,		// using a training dummy etc.
    NPCACT_NAPPING = 114,		// just snoozong a little bit, but not sleeping.
    NPCACT_FOOD = 115,			// Searching for food
    NPCACT_RUNTO = 116,			// Run to a location x,y.
    NPCACT_QTY = 117
};


enum LAYER_TYPE	: unsigned char	// defined by UO. Only one item can be in a slot.
{
    LAYER_NONE = 0,	// spells that are layed on the CChar ?
    LAYER_HAND1,	// 1 = spellbook or weapon.
    LAYER_HAND2,	// 2 = other hand or 2 handed thing. = shield
    LAYER_SHOES,	// 3
    LAYER_PANTS,	// 4 = bone legs + pants.
    LAYER_SHIRT,
    LAYER_HELM,		// 6
    LAYER_GLOVES,	// 7
    LAYER_RING,
    LAYER_TALISMAN,	// 9 = talisman item (it was _LIGHT)
    LAYER_COLLAR,	// 10 = gorget or necklace.
    LAYER_HAIR,		// 11 = 0x0b =
    LAYER_HALF_APRON,// 12 = 0x0c =
    LAYER_CHEST,	// 13 = 0x0d = armor chest
    LAYER_WRIST,	// 14 = 0x0e = watch
    LAYER_FACE,		// 15 = character face style on enhanced clients (can be also used for light halo 'ITEMID_LIGHT_SRC')
    LAYER_BEARD,	// 16 = try to have only men have this.
    LAYER_TUNIC,	// 17 = jester suit or full apron.
    LAYER_EARS,		// 18 = earrings
    LAYER_ARMS,		// 19 = armor
    LAYER_CAPE,		// 20 = cape
    LAYER_PACK,		// 21 = 0x15 = only used by ITEMID_BACKPACK
    LAYER_ROBE,		// 22 = robe over all.
    LAYER_SKIRT,	// 23 = skirt or kilt.
    LAYER_LEGS,		// 24= 0x18 = plate legs.
    LAYER_EQUIP_QTY = LAYER_LEGS,   // Equipment layers.

    // These are not part of the paper doll (but get sent to the client)
    LAYER_HORSE,		// 25 = 0x19 = ride this object. (horse objects are strange?)
    LAYER_VENDOR_STOCK,	// 26 = 0x1a = the stuff the vendor will restock and sell to the players
    LAYER_VENDOR_EXTRA,	// 27 = 0x1b = the stuff the vendor will resell to players but is not restocked. (bought from players)
    LAYER_VENDOR_BUYS,	// 28 = 0x1c = the stuff the vendor can buy from players but does not stock.
    LAYER_BANKBOX,		// 29 = 0x1d = contents of my bank box.

    // Internally used layers - Don't bother sending these to client.
    LAYER_SPECIAL,		// 30 =	Can be multiple of these. memories
    LAYER_DRAGGING,

    // Spells that are effecting us go here.
    LAYER_SPELL_STATS,			// 32 = Stats effecting spell. These cancel each other out.
    LAYER_SPELL_Reactive,		// 33 =
    LAYER_SPELL_Night_Sight,
    LAYER_SPELL_Protection,		// 35
    LAYER_SPELL_Incognito,
    LAYER_SPELL_Magic_Reflect,
    LAYER_SPELL_Paralyze,		// or turned to stone.
    LAYER_SPELL_Invis,
    LAYER_SPELL_Polymorph,		// 40
    LAYER_SPELL_Summon,			// 41 = magical summoned creature.

    LAYER_FLAG_Poison,			// 42
    LAYER_FLAG_Criminal,		// criminal or murderer ? decay over time
    LAYER_FLAG_Potion,			// Some magic type effect done by a potion. (they cannot be dispelled)
    LAYER_FLAG_SpiritSpeak,		// 45
    LAYER_FLAG_Wool,			// regrowing wool.
    LAYER_FLAG_Drunk,			// Booze effect.
    LAYER_FLAG_ClientLinger,	// 48
    LAYER_FLAG_Hallucination,	// shrooms etc.
    LAYER_FLAG_PotionUsed,		// 50 = track the time till we can use a potion again.
    LAYER_FLAG_Stuck,			// In a trap or web.
    LAYER_FLAG_Murders,			// How many murders do we have ? decay over time
    LAYER_FLAG_Bandage,			// 53 = Bandages go here for healing

    LAYER_AUCTION,				// Auction layer

    //Necro
    LAYER_SPELL_Blood_Oath,
    LAYER_SPELL_Curse_Weapon,
    LAYER_SPELL_Corpse_Skin,
    LAYER_SPELL_Evil_Omen,
    LAYER_SPELL_Pain_Spike,
    LAYER_SPELL_Mind_Rot,
    LAYER_SPELL_Strangle,

    //Ninjitsu
    //LAYER_SPELL_Surprise_Attack,

    //Chivalry
    LAYER_SPELL_Consecrate_Weapon,
    LAYER_SPELL_Divine_Fury,
    LAYER_SPELL_Enemy_Of_One,

    //SpellWeaving
    LAYER_SPELL_Attunement,
    LAYER_SPELL_Gift_Of_Renewal,
    LAYER_SPELL_Immolating_Weapon,
    LAYER_SPELL_Thunderstorm,
    LAYER_SPELL_Arcane_Empowerment,
    LAYER_SPELL_Ethereal_Voyage,
    LAYER_SPELL_Gift_Of_Life,
    LAYER_SPELL_Dryad_Allure,
    LAYER_SPELL_Essence_Of_Wind,

    //Mysticism
    LAYER_SPELL_Enchant,
    LAYER_SPELL_Sleep,
    LAYER_SPELL_Bombard,
    LAYER_SPELL_Spell_Plague,
    LAYER_SPELL_Nether_Cyclone,

    //Individual Spell Layers
    LAYER_SPELL_Mana_Drain,
    LAYER_SPELL_Explosion,

    LAYER_STORAGE, // New Storage layer, can equip t_container and t_container_locked.
    LAYER_STABLE,  // New stable layer, now stabled pets will be stored in this layer of the player instead of npc's itself.
    LAYER_QTY
};


enum SPELL_TYPE	// List of spell numbers in spell book.
{
    SPELL_NONE = 0,

    // Magery
    SPELL_Clumsy = 1,		// 1st circle
    SPELL_Create_Food = 2,
    SPELL_Feeblemind = 3,
    SPELL_Heal = 4,
    SPELL_Magic_Arrow = 5,
    SPELL_Night_Sight = 6,
    SPELL_Reactive_Armor = 7,
    SPELL_Weaken = 8,
    SPELL_Agility = 9,			// 2nd circle
    SPELL_Cunning = 10,
    SPELL_Cure = 11,
    SPELL_Harm = 12,
    SPELL_Magic_Trap = 13,
    SPELL_Magic_Untrap = 14,
    SPELL_Protection = 15,
    SPELL_Strength = 16,
    SPELL_Bless = 17,			// 3rd circle
    SPELL_Fireball = 18,
    SPELL_Magic_Lock = 19,
    SPELL_Poison = 20,
    SPELL_Telekin = 21,
    SPELL_Teleport = 22,
    SPELL_Unlock = 23,
    SPELL_Wall_of_Stone = 24,
    SPELL_Arch_Cure = 25,		// 4th circle
    SPELL_Arch_Prot = 26,
    SPELL_Curse = 27,
    SPELL_Fire_Field = 28,
    SPELL_Great_Heal = 29,
    SPELL_Lightning = 30,
    SPELL_Mana_Drain = 31,
    SPELL_Recall = 32,
    SPELL_Blade_Spirit = 33,		// 5th circle
    SPELL_Dispel_Field = 34,
    SPELL_Incognito = 35,
    SPELL_Magic_Reflect = 36,
    SPELL_Mind_Blast = 37,
    SPELL_Paralyze = 38,
    SPELL_Poison_Field = 39,
    SPELL_Summon = 40,
    SPELL_Dispel = 41,			// 6th circle
    SPELL_Energy_Bolt = 42,
    SPELL_Explosion = 43,
    SPELL_Invis = 44,
    SPELL_Mark = 45,
    SPELL_Mass_Curse = 46,
    SPELL_Paralyze_Field = 47,
    SPELL_Reveal = 48,
    SPELL_Chain_Lightning = 49,	// 7th circle
    SPELL_Energy_Field = 50,
    SPELL_Flame_Strike = 51,
    SPELL_Gate_Travel = 52,
    SPELL_Mana_Vamp = 53,
    SPELL_Mass_Dispel = 54,
    SPELL_Meteor_Swarm = 55,
    SPELL_Polymorph = 56,
    SPELL_Earthquake = 57,		// 8th circle
    SPELL_Vortex = 58,
    SPELL_Resurrection = 59,
    SPELL_Air_Elem = 60,
    SPELL_Daemon = 61,
    SPELL_Earth_Elem = 62,
    SPELL_Fire_Elem = 63,
    SPELL_Water_Elem = 64,
    SPELL_MAGERY_QTY = SPELL_Water_Elem,

    // Necromancy (AOS)
    SPELL_Animate_Dead_AOS = 101,
    SPELL_Blood_Oath = 102,
    SPELL_Corpse_Skin = 103,
    SPELL_Curse_Weapon = 104,
    SPELL_Evil_Omen = 105,
    SPELL_Horrific_Beast = 106,
    SPELL_Lich_Form = 107,
    SPELL_Mind_Rot = 108,
    SPELL_Pain_Spike = 109,
    SPELL_Poison_Strike = 110,
    SPELL_Strangle = 111,
    SPELL_Summon_Familiar = 112,
    SPELL_Vampiric_Embrace = 113,
    SPELL_Vengeful_Spirit = 114,
    SPELL_Wither = 115,
    SPELL_Wraith_Form = 116,
    SPELL_Exorcism = 117,
    SPELL_NECROMANCY_QTY = SPELL_Exorcism,

    // Chivalry (AOS)
    SPELL_Cleanse_by_Fire = 201,
    SPELL_Close_Wounds = 202,
    SPELL_Consecrate_Weapon = 203,
    SPELL_Dispel_Evil = 204,
    SPELL_Divine_Fury = 205,
    SPELL_Enemy_of_One = 206,
    SPELL_Holy_Light = 207,
    SPELL_Noble_Sacrifice = 208,
    SPELL_Remove_Curse = 209,
    SPELL_Sacred_Journey = 210,
    SPELL_CHIVALRY_QTY = SPELL_Sacred_Journey,

    // Bushido (SE)
    SPELL_Honorable_Execution = 401,
    SPELL_Confidence = 402,
    SPELL_Evasion = 403,
    SPELL_Counter_Attack = 404,
    SPELL_Lightning_Strike = 405,
    SPELL_Momentum_Strike = 406,
    SPELL_BUSHIDO_QTY = SPELL_Momentum_Strike,

    // Ninjitsu (SE)
    SPELL_Focus_Attack = 501,
    SPELL_Death_Strike = 502,
    SPELL_Animal_Form = 503,
    SPELL_Ki_Attack = 504,
    SPELL_Surprise_Attack = 505,
    SPELL_Backstab = 506,
    SPELL_Shadowjump = 507,
    SPELL_Mirror_Image = 508,
    SPELL_NINJITSU_QTY = SPELL_Mirror_Image,

    // Spellweaving (ML)
    SPELL_Arcane_Circle = 601,
    SPELL_Gift_of_Renewal = 602,
    SPELL_Immolating_Weapon = 603,
    SPELL_Attunement = 604,
    SPELL_Thunderstorm = 605,
    SPELL_Natures_Fury = 606,
    SPELL_Summon_Fey = 607,
    SPELL_Summon_Fiend = 608,
    SPELL_Reaper_Form = 609,
    SPELL_Wildfire = 610,
    SPELL_Essence_of_Wind = 611,
    SPELL_Dryad_Allure = 612,
    SPELL_Ethereal_Voyage = 613,
    SPELL_Word_of_Death = 614,
    SPELL_Gift_of_Life = 615,
    SPELL_Arcane_Empowerment = 616,
    SPELL_SPELLWEAVING_QTY = SPELL_Arcane_Empowerment,

    // Mysticism (SA)
    SPELL_Nether_Bolt = 678,
    SPELL_Healing_Stone = 679,
    SPELL_Purge_Magic = 680,
    SPELL_Enchant_Weapon = 681,
    SPELL_Sleep = 682,
    SPELL_Eagle_Strike = 683,
    SPELL_Animated_Weapon = 684,
    SPELL_Stone_Form = 685,
    SPELL_Spell_Trigger = 686,
    SPELL_Mass_Sleep = 687,
    SPELL_Cleansing_Winds = 688,
    SPELL_Bombard = 689,
    SPELL_Spell_Plague = 690,
    SPELL_Hail_Storm = 691,
    SPELL_Nether_Cyclone = 692,
    SPELL_Rising_Colossus = 693,
    SPELL_MYSTICISM_QTY = SPELL_Rising_Colossus,

    // Bard Masteries (SA)
    SPELL_Inspire = 701,
    SPELL_Invigorate = 702,
    SPELL_Resilience = 703,
    SPELL_Perseverance = 704,
    SPELL_Tribulation = 705,
    SPELL_Despair = 706,
    SPELL_BARDMASTERIES_QTY = SPELL_Despair,

    // Skill Masteries (TOL)
	SPELL_Death_Ray = 707,
	SPELL_Ethereal_Burst = 708,
	SPELL_Nether_Blast = 709,
	SPELL_Mystic_Weapon = 710,
	SPELL_Command_Undead = 711,
	SPELL_Conduit = 712,
	SPELL_Mana_Shield = 713,
	SPELL_Summon_Reaper = 714,
	SPELL_Enchanted_Summoning = 715,	// Passive
	SPELL_Anticipate_Hit = 716,		// Passive
	SPELL_Warcry = 717,
	SPELL_Intuition = 718,			// Passive
	SPELL_Rejuvinate = 719,
	SPELL_Holy_Fist = 720,
	SPELL_Shadow = 721,
	SPELL_White_Tiger_Form = 722,
	SPELL_Flaming_Shot = 723,
	SPELL_Playing_The_Odds = 724,
	SPELL_Thrust = 725,
	SPELL_Pierce = 726,
	SPELL_Stagger = 727,
	SPELL_Toughness = 728,
	SPELL_Onslaught = 729,
	SPELL_Focused_Eye = 730,
	SPELL_Elemental_Fury = 731,
	SPELL_Called_Shot = 732,
    SPELL_Warriors_Gifts = 733,		// Passive (previously known as Saving Throw)
	SPELL_Shield_Bash = 734,
	SPELL_Body_Guard = 735,
	SPELL_Heightened_Senses = 736,
	SPELL_Tolerance = 737,
	SPELL_Injected_Strike = 738,
	SPELL_Potency = 739,				// Passive
	SPELL_Rampage = 740,
	SPELL_Fists_Of_Fury = 741,
	SPELL_Knockout = 742,				// Passive
	SPELL_Whispering = 743,
	SPELL_Combat_Training = 744,
	SPELL_Boarding = 745,				// Passive
	SPELL_SKILLMASTERIES_QTY = SPELL_Boarding,

    // Custom Sphere spells (used by some monsters)
    SPELL_Summon_Undead = 1000,
    SPELL_Animate_Dead = 1001,
    SPELL_Bone_Armor = 1002,
    SPELL_Light = 1003,
    SPELL_Fire_Bolt = 1004,
    SPELL_Hallucination = 1005,
    SPELL_CUSTOM_QTY = SPELL_Hallucination,

    // Custom extra special spells (can be used as potion effects as well). Commented value = old index.
    SPELL_Stone = 1006,			// 71 = Turn to stone (permanent).
    SPELL_Shrink = 1007,		// 72 = turn pet into icon.
    SPELL_Refresh = 1008,		// 73 = stamina
    SPELL_Restore = 1009,		// 74 = This potion increases both your hit points and your stamina.
    SPELL_Mana = 1010,			// 75 = restone mana
    SPELL_Sustenance = 1011,	// 76 = serves to fill you up. (Remember, healing rate depends on how well fed you are!)
    SPELL_Chameleon = 1012,		// 77 = makes your skin match the colors of whatever is behind you.
    SPELL_BeastForm = 1013,		// 78 = polymorphs you into an animal for a while.
    SPELL_Monster_Form = 1014,	// 79 = polymorphs you into a monster for a while.
    SPELL_Gender_Swap = 1015,	// 81 = permanently changes your gender.
    SPELL_Trance = 1016,		// 82 = temporarily increases your meditation skill.
    SPELL_Particle_Form = 1017,	// 83 = turns you into an immobile, but untargetable particle system for a while.
    SPELL_Shield = 1018,		// 84 = erects a temporary force field around you. Nobody approaching will be able to get within 1 tile of you, though you can move close to them if you wish.
    SPELL_Steelskin = 1019,		// 85 = turns your skin into steel, giving a boost to your AR.
    SPELL_Stoneskin = 1020,		// 86 = turns your skin into stone, giving a boost to your AR.
    SPELL_Regenerate = 1021,	// 87 = regen hit points at a fast rate.
    SPELL_Enchant = 1022,		// 88 = Enchant an item (weapon or armor)
    SPELL_Forget = 1023,		// 89 = only existed in sphere_spells.scp before
    SPELL_Ale = 1024,			// 90 = drunkenness ?
    SPELL_Wine = 1025,			// 91 = mild drunkenness ?
    SPELL_Liquor = 1026,		// 92 = extreme drunkenness ?
    SPELL_QTY = SPELL_Liquor
};


enum LIGHT_PATTERN	// What pattern (m_light_pattern) does the light source (CAN_LIGHT) take.
{
    LIGHT_LARGE = 1,
    // ... etc
    // Colored light is in here some place as well.
    LIGHT_QTY = 56	// This makes it go black.
};


enum GUMP_TYPE	// The gumps. (most of these are not useful to the server.)
{
    GUMP_NONE							= 0x0,
    GUMP_RESERVED						= 0x1,
	GUMP_SCROLL							= 0x7,
    GUMP_CORPSE							= 0x09,
    GUMP_VENDOR_RECT					= 0x30,	// Big blue rectangle for vendor mask.
    GUMP_BACKPACK						= 0x3C,	// Open backpack
    GUMP_BAG							= 0x3D,	// Leather Bag
    GUMP_BARREL							= 0x3E,	// Barrel
    GUMP_BASKET_SQUARE					= 0x3F,	// Square picknick Basket
    GUMP_BOX_WOOD						= 0x40,	// Small wood box with a lock
    GUMP_BASKET_ROUND					= 0x41,	// Round Basket
    GUMP_CHEST_METAL_GOLD				= 0x42,	// Gold and Silver Chest.
    GUMP_BOX_WOOD_ORNATE				= 0x43,	// Small wood box (ornate)(no lock)
    GUMP_CRATE							= 0x44,	// Wood Crate
	GUMP_LEATHER						= 0x47,
    GUMP_DRAWER_DARK					= 0x48,
    GUMP_CHEST_WOOD						= 0x49,	// Wood with gold trim
    GUMP_CHEST_METAL					= 0x4A,	// Silver chest
    GUMP_BOX_METAL						= 0x4B,	// Gold/Brass box with a lock
    GUMP_SHIP_HATCH						= 0x4C,
    GUMP_BOOK_SHELF						= 0x4D,
    GUMP_CABINET_DARK					= 0x4E,
    GUMP_CABINET_LIGHT					= 0x4F,
    GUMP_DRAWER_LIGHT					= 0x51,
	GUMP_SIGN_BRASS						= 0x64,
	GUMP_GRAVESTONE_ROUNDED				= 0x65,
	GUMP_GRAVESTONE_SQUARE				= 0x66,
	GUMP_SIGN_WOODEN					= 0x67,
    GUMP_GIFT_BOX						= 0x102,
	GUMP_STOCKING						= 0x103,
	GUMP_ARMOIRE_ELVEN					= 0x104,
    GUMP_ARMOIRE_RED					= 0x105,
    GUMP_ARMOIRE_MAPLE					= 0x106,
    GUMP_ARMOIRE_CHERRY					= 0x107,
    GUMP_BASKET_TALL					= 0x108,
    GUMP_CHEST_WOOD_PLAIN				= 0x109,
    GUMP_CHEST_WOOD_GILDED				= 0x10A,
    GUMP_CHEST_WOOD_ORNATE				= 0x10B,
    GUMP_TALL_CABINET					= 0x10C,
    GUMP_CHEST_WOOD_FINISH				= 0x10D,
	GUMP_DRAWER_RED						= 0x10E,	// Might need to be renamed.
	GUMP_BLESSED_STATUE					= 0x116,
	GUMP_MAILBOX						= 0x11A,
    GUMP_GIFT_BOX_CUBE					= 0x11B,
    GUMP_GIFT_BOX_CYLINDER				= 0x11C,
    GUMP_GIFT_BOX_OCTOGON				= 0x11D,
    GUMP_GIFT_BOX_RECTANGLE				= 0x11E,
    GUMP_GIFT_BOX_ANGEL					= 0x11F,
    GUMP_GIFT_BOX_HEART_SHAPED			= 0x120,
	GUMP_GIFT_BOX_TALL					= 0x121,
    GUMP_GIFT_BOX_CHRISTMAS		        = 0x122,
    GUMP_WALL_SAFE				        = 0x123,
	GUMP_MAP_BRITANNIA_1				= 0x12B,
	GUMP_CHEST_HUGE                     = 0x3E8,
    GUMP_CHEST_PIRATE			        = 0x423,
    GUMP_FOUNTAIN_LIFE			        = 0x484,
	GUMP_COMBINATION_CHEST				= 0x58D,
	GUMP_COMBINATION_CHEST_OPEN			= 0x58E,
    GUMP_MAILBOX_DOLPHIN		        = 0x6D3,
    GUMP_MAILBOX_SQUIRREL		        = 0x6D4,
    GUMP_MAILBOX_BARREL			        = 0x6D5,
    GUMP_MAILBOX_LANTERN		        = 0x6D6,
    GUMP_WARDROBE_YELLOW                = 0x6E5,
    GUMP_WARDROBE_BROWN                 = 0x6E6,
    GUMP_DRAWER_YELLOW                  = 0x6E7,
    GUMP_DRAWER_BROWN                   = 0x6E8,
    GUMP_BARREL_SHORT                   = 0x6E9,
    GUMP_BOOKCASE_BROWN                 = 0x6EA,
    GUMP_SECURE_TRADE			        = 0x866,
    GUMP_VENDOR_1						= 0x870,
	GUMP_VENDOR_BILL					= 0x871,
	GUMP_VENDOR_INVENTORY				= 0x872,
	GUMP_VENDOR_OFFER					= 0x873,
	GUMP_SEED_BOX						= 0x87C,
    GUMP_SECURE_TRADE_TOL		        = 0x88A,
    GUMP_BOARD_CHECKER					= 0x91A,	// Chess or checker board.
    GUMP_BOARD_BACKGAMMON				= 0x92E,	// backgammon board.
    GUMP_MAP_2_NORTH					= 0x139D,
	GUMP_CHEST_WEDDING					= 0x266a,
	GUMP_STONE_BASE						= 0x266b,
	GUMP_BULLETIN_BOARD					= 0x1518,
	GUMP_MAP_BRITANNIA_2				= 0x1598,
	GUMP_MAP_REAL_WORLD					= 0x1599,
	GUMP_MAP_FELUCCA					= 0x15D9,
	GUMP_MAP_TRAMMEL					= 0x15DA,
	GUMP_MAP_ILSHENAR					= 0x15DB,
	GUMP_MAP_MALAS						= 0x15DC,
	GUMP_MAP_TOKUNO_ISLANDS				= 0x15DD,
	GUMP_MAP_STYGIAN_ABYSS				= 0x15DE,
	GUMP_PLAGUE_BEAST					= 0x2A63,	// Plague beast core
	GUMP_REGAL_CASE						= 0x4D0C,	// King's Collection Container
	GUMP_TAROT_CARD_DEATH				= 0x7725,
	GUMP_TAROT_CARD_FORTUNE				= 0x7726,
	GUMP_TAROT_CARD_JUSTICE				= 0x7727,
	GUMP_TAROT_CARD_FOOL				= 0x7728,
	GUMP_TAROT_CARD_HANGED_MAN			= 0x7729,
	GUMP_TAROT_CARD_PRIESTESS			= 0x772A,
	GUMP_TAROT_CARD_MAGE				= 0x772B,
	GUMP_TAROT_CARD_STAR				= 0x772C,
	GUMP_TAROT_CARD_TOWER				= 0x772D,
	GUMP_TAROT_CARD_WORLD				= 0x772E,
	GUMP_TAROT_CARD_DEATH_INVERSE		= 0x772F,
	GUMP_TAROT_CARD_FORTUNE_INVERSE		= 0x7730,
	GUMP_TAROT_CARD_JUSTICE_INVERSE		= 0x7731,
	GUMP_TAROT_CARD_FOOL_INVERSE		= 0x7732,
	GUMP_TAROT_CARD_HANGED_MAN_INVERSE	= 0x7733,
	GUMP_TAROT_CARD_PRIESTESS_INVERSE	= 0x7734,
	GUMP_TAROT_CARD_MAGE_INVERSE		= 0x7735,
	GUMP_TAROT_CARD_STAR_INVERSE		= 0x7736,
	GUMP_TAROT_CARD_TOWER_INVERSE		= 0x7737,
	GUMP_TAROT_CARD_WORLD_INVERSE		= 0x7738,
	GUMP_HEAD_ON_SPIKE_1				= 0x773A,
	GUMP_HEAD_ON_SPIKE_2				= 0x773B,
	GUMP_HEAD_ON_SPIKE_3				= 0x773C,
	GUMP_HEAD_ON_SPIKE_4				= 0x773D,
	GUMP_HEAD_ON_SPIKE_5				= 0x773E,
	GUMP_HEAD_ON_SPIKE_6				= 0x773F,
	GUMP_HEAD_ON_SPIKE_7				= 0x7740,
	GUMP_HEAD_ON_SPIKE_8				= 0x7741,
	GUMP_HEAD_ON_SPIKE_9				= 0x7742,
	GUMP_HEAD_ON_SPIKE_10				= 0x7743,
	GUMP_HEAD_ON_SPIKE_11				= 0x7744,
	GUMP_BACKPACK_SUEDE					= 0x775e,
	GUMP_BACKPACK_POLAR_BEAR			= 0x7760,
	GUMP_BACKPACK_GHOUL_SKIN			= 0x7762,
	GUMP_VICE_VS_VIRTUE					= 0x7766,
	GUMP_COLLECTORS_CARD_1				= 0x7767,	// Need to look into these more. Not noted anywhere.
	GUMP_COLLECTORS_CARD_2				= 0x7768,	// All 'Collectors Cards' are to be considered Experimental
	GUMP_COLLECTORS_CARD_3				= 0x7769,
	GUMP_COLLECTORS_CARD_4				= 0x776A,
	GUMP_COLLECTORS_CARD_5				= 0x776B,
	GUMP_COLLECTORS_CARD_6				= 0x776C,
	GUMP_COLLECTORS_CARD_7				= 0x776D,
	GUMP_COLLECTORS_CARD_8				= 0x776E,
	GUMP_COLLECTORS_CARD_9				= 0x776F,
	GUMP_COLLECTORS_CARD_10				= 0x7770,
	GUMP_COLLECTORS_CARD_11				= 0x7771,
	GUMP_COLLECTORS_CARD_12				= 0x7772,
	GUMP_COLLECTORS_CARD_13				= 0x7773,
	GUMP_COLLECTORS_CARD_14				= 0x7774,
	GUMP_COLLECTORS_CARD_15				= 0x7775,
	GUMP_COLLECTORS_CARD_16				= 0x7776,
	GUMP_GIFT_BOX_CHRISTMAS_2			= 0x777A,
	GUMP_SEMIDAR_CARD_DUPRE				= 0x9BE0,
	GUMP_SEMIDAR_CARD_NYSTUL			= 0x9BE1,
	GUMP_SEMIDAR_CARD_SHAMINO			= 0x9BE2,
	GUMP_SEMIDAR_CARD_JUONAR			= 0x9BE3,
	GUMP_SEMIDAR_CARD_TIMELORD			= 0x9BE4,	// This might be the Prof. Might change naming later.
	GUMP_SEMIDAR_CARD_MINAX				= 0x9BE5,	// Could be Katarina
	GUMP_WALL_SAFE_COMBINATION			= 0x9BF2,
	GUMP_RUNIC_ATLAS					= 0x9BF3,
	GUMP_SEMIDAR_CARD_BACK				= 0x9BF4,
	GUMP_CRATE_FLETCHING				= 0x9BFe,
	GUMP_DRAWER_ROYAL                   = 0x9CCA,
	GUMP_CHEST_WOODEN					= 0x9CD9,
	GUMP_PILLOW_HEART					= 0x9CDA,
    GUMP_CHEST_METAL_LARGE		        = 0x9cdb,
    GUMP_CHEST_METAL_GOLD_LARGE	        = 0x9cdd,
    GUMP_CHEST_WOOD_LARGE		        = 0x9cdf,
    GUMP_CHEST_CRATE_LARGE		        = 0x9ce3,
    GUMP_MINERS_SATCHEL			        = 0x9ce4,
    GUMP_LUMBERJACKS_SATCHEL	        = 0x9ce5,
    GUMP_MAILBOX_WOOD                   = 0x9D37,
    GUMP_MAILBOX_BIRD                   = 0x9D38,
    GUMP_MAULBOX_IRON                   = 0x9D39,
    GUMP_MAILBOX_GOLDEN                 = 0x9D3A,
	GUMP_CHEST_METAL2					= 0xEFE7,
	GUMP_MAP_EODON						= 0xC34F,
    GUMP_QTY							= 0xFFFE,
    GUMP_OPEN_SPELLBOOK					= 0xFFFF
};

enum TERRAINID_TYPE
{
    // Terrain samples
    TERRAIN_HOLE	= 0x0002,	// "NODRAW" we can pas thru this.

    TERRAIN_WATER1	= 0x00a8,
    TERRAIN_WATER2	= 0x00a9,
    TERRAIN_WATER3	= 0x00aa,
    TERRAIN_WATER4	= 0x00ab,
    TERRAIN_WATER5	= 0x0136,
    TERRAIN_WATER6	= 0x0137,

    TERRAIN_HOLE2	= 0x01db,	// "NODRAW" too: hidden terrain over the floor of the cave and dungeon entrances.

    TERRAIN_NULL	= 0x0244,	// impassible interdungeon

    TERRAIN_QTY     = 0x4000	// Terrain tile qty
};


/////////////////////////////////////////////////////////////////
// File blocks

enum VERFILE_TYPE		// skew list. (verdata.mul)
{
    VERFILE_ARTIDX		= 0x00,	// "artidx.mul" = Index to ART
    VERFILE_ART			= 0x01, // "art.mul" = Artwork such as ground, objects, etc.
    VERFILE_ANIMIDX		= 0x02,	// "anim.idx" = 2454ah animations.
    VERFILE_ANIM		= 0x03,	// "anim.mul" = Animations such as monsters, people, and armor.
    VERFILE_SOUNDIDX	= 0x04, // "soundidx.mul" = Index into SOUND
    VERFILE_SOUND		= 0x05, // "sound.mul" = Sampled sounds
    VERFILE_TEXIDX		= 0x06, // "texidx.mul" = Index into TEXMAPS
    VERFILE_TEXMAPS		= 0x07,	// "texmaps.mul" = Texture map data (the ground).
    VERFILE_GUMPIDX		= 0x08, // "gumpidx.mul" = Index to GUMPART
    VERFILE_GUMPART		= 0x09, // "gumpart.mul" = Gumps. Stationary controller bitmaps such as windows, buttons, paperdoll pieces, etc.
    VERFILE_MULTIIDX	= 0x0A,	// "multi.idx" = Index to MULTI
    VERFILE_MULTI		= 0x0B,	// "multi.mul" = Groups of art (houses, castles, etc)
    VERFILE_SKILLSIDX	= 0x0C, // "skills.idx" =
    VERFILE_SKILLS		= 0x0D, // "skills.mul" =
    VERFILE_VERDATA		= 0x0E, // ? "verdata.mul" = This version file.
    //	maps
    VERFILE_MAP			= 0x0F, // MAP*.mul(s)
    VERFILE_STAIDX		= 0x13, // STAIDX*.mul(s)
    VERFILE_STATICS		= 0x17,	// STATICS*.mul(s)
    // empty			= 0x10, // "map2.mul"
    // empty			= 0x11, // "map3.mul"
    // empty			= 0x12, // "map4.mul"
    // empty			= 0x14, // "staidx2.mul"
    // empty			= 0x15, // "staidx3.mul"
    // empty			= 0x16, // "staidx4.mul"
    // empty			= 0x18, // "statics2.mul"
    // empty			= 0x19, // "statics3.mul"
    // empty			= 0x1A, // "statics4.mul"
    // empty			= 0x1B space for new map
    // empty			= 0x1C space for new map
    // empty			= 0x1D space for new map

    VERFILE_TILEDATA	= 0x1E, // "tiledata.mul" = Data about tiles in ART. name and flags, etc
    VERFILE_ANIMDATA	= 0x1F, // "animdata.mul" = ? no idea, might be item animation ?.
    VERFILE_HUES		= 0x20, // ? "hues.mul"
    VERFILE_QTY					// NOTE: 021 is used for something ?!
};


enum VERFILE_FORMAT	// mul formats
{
    VERFORMAT_ORIGINAL = 0x01,	// original mul format
    VERFORMAT_HIGHSEAS = 0x02,	// high seas mul format
    VERFORMAT_QTY
};


#endif //_INC_UOFILES_ENUMS_H
