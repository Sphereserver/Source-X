/**
* @file CItem.h
*
*/

#ifndef _INC_CITEM_H
#define _INC_CITEM_H

#include "../components/subcomponents/CFactionDef.h"
#include "../CServerTime.h"
#include "../CObjBase.h"
#include "../CObjBaseTemplate.h"
#include "../game_macros.h"
#include "../CServerConfig.h"
#include "CItemBase.h"


class CWorldTicker;
class CCSpawn;
class CFactionDef;


/**
* @enum    MEMORY_TYPE
*
* @brief   Values that represent memory types ( IT_EQ_MEMORY_OBJ ).
*
* Types of memory a CChar has about a game object. (m_wHue)
*/
enum MEMORY_TYPE : int
{
    MEMORY_NONE = 0,
    MEMORY_SAWCRIME = 0x0001,	// I saw them commit a crime or i was attacked criminally. I can call the guards on them. the crime may not have been against me.
    MEMORY_IPET = 0x0002,	// I am a pet. (this link is my master) (never time out)
    MEMORY_FIGHT = 0x0004,	// Active fight going on now. may not have done any damage. and they may not know they are fighting me.
    MEMORY_IAGGRESSOR = 0x0008,	// I was the agressor here. (good or evil)
    MEMORY_HARMEDBY = 0x0010,	// I was harmed by them. (but they may have been retaliating)
    MEMORY_IRRITATEDBY = 0x0020,	// I saw them snoop from me or someone, or i have been attacked, or someone used Provocation on me.
    MEMORY_SPEAK = 0x0040,	// We spoke about something at some point. (or was tamed) (NPC_MEM_ACT_TYPE)
    MEMORY_AGGREIVED = 0x0080,	// I was attacked and was the inocent party here !
    MEMORY_GUARD = 0x0100,	// Guard this item (never time out)
    MEMORY_LEGACY_ISPAWNED = 0x0200,	// UNUSED (but keep this for backwards compatibility). I am spawned from this item. (never time out)
    MEMORY_GUILD = 0x0400,	// This is my guild stone. (never time out) only have 1
    MEMORY_TOWN = 0x0800,	// This is my town stone. (never time out) only have 1
    MEMORY_UNUSED = 0x1000,	// UNUSED!!!! I am following this Object (never time out)
    MEMORY_UNUSED2 = 0x2000,	// UNUSED!!!! (MEMORY_WAR_TARG) This is one of my current war targets.
    MEMORY_FRIEND = 0x4000,	// They can command me but not release me. (not primary blame)
    MEMORY_UNUSED3 = 0x8000	// UNUSED!!!! Gump record memory (More1 = Context, More2 = Uid)
};

enum NPC_MEM_ACT_TYPE	// A simgle primary memory about the object.
{
    NPC_MEM_ACT_NONE = 0,       // we spoke about something non-specific,
    NPC_MEM_ACT_SPEAK_TRAIN,    // I am speaking about training. Waiting for money
    NPC_MEM_ACT_SPEAK_HIRE,     // I am speaking about being hired. Waiting for money
    NPC_MEM_ACT_FIRSTSPEAK,     // I attempted (or could have) to speak to player. but have had no response.
    NPC_MEM_ACT_TAMED,          // I was tamed by this person previously.
    NPC_MEM_ACT_IGNORE          // I looted or looked at and discarded this item (ignore it)
};

enum STONEALIGN_TYPE // Types of Guild/Town stones
{
    STONEALIGN_STANDARD = 0,
    STONEALIGN_ORDER,
    STONEALIGN_CHAOS
};


// Item Template commands
enum ITC_TYPE
{
    ITC_BREAK,
    ITC_BUY,
    ITC_CONTAINER,
    ITC_FULLINTERP,
    ITC_FUNC,
    ITC_ITEM,
    ITC_ITEMNEWBIE,
    ITC_NEWBIESWAP,
    ITC_SELL,
    ITC_QTY
};


class CItem : public CObjBase
{
	// RES_WORLDITEM

	friend class CWorldTicker;
	friend class CCSpawn;

public:
	static const char *m_sClassName;
	static lpctstr const sm_szLoadKeys[];
	static lpctstr const sm_szVerbKeys[];
	static lpctstr const sm_szRefKeys[];
	static lpctstr const sm_szTrigName[ITRIG_QTY+1];
	static lpctstr const sm_szTemplateTable[ITC_QTY+1];

protected:
	ITEMID_TYPE m_dwDispIndex;		// The current display type. ITEMID_TYPE
	word m_wAmount;		// Amount of items in pile. 64K max (or corpse type)
    word m_weight;
	IT_TYPE m_type;		// What does this item do when dclicked ? defines dynamic_cast type
	uint64	m_CanUse;		// Base attribute flags. can_u_all/male/female..
    uint64	m_Attr;
    uchar m_containedGridIndex;	// Which grid have i been placed in ? (when in a container)
    bool _fUnequipping;         // Being unequipped: @Unequip was fired, the item is still on the char but is leaving it.

public:
    byte m_speed;

// Attribute flags.
#define ATTR_IDENTIFIED			0x0001				// This is the identified name. ???
#define ATTR_DECAY				0x0002				// Timer currently set to decay.
#define ATTR_NEWBIE				0x0004				// Not lost on death or sellable ?
#define ATTR_MOVE_ALWAYS		0x0008				// Always movable (else Default as stored in client) (even if MUL says not movalble) NEVER DECAYS !
#define ATTR_MOVE_NEVER			0x0010				// Never movable (else Default as stored in client) NEVER DECAYS !
#define ATTR_MAGIC				0x0020				// DON'T SET THIS WHILE WORN! This item is magic as apposed to marked or markable.
#define ATTR_OWNED				0x0040				// This is owned by the town. You need to steal it. NEVER DECAYS !
#define ATTR_INVIS				0x0080				// Gray hidden item (to GM's or owners?)
#define ATTR_CURSED				0x0100              // Can not be insured. Will always fall to the corpse, even if somehow blessed or insured.
                                                    //  OSI: Cannot be blessed (with an Item Bless Deed, Personal Bless Deed, or Clothing Bless Deed and can't be sent to the bank with a Bag of Sending)
#define ATTR_CURSED2			0x0200				// cursed damned unholy
#define ATTR_BLESSED			0x0400              // Stay in your backpack when you die, Be placed into character's backpack upon resurrection if equipped before death,
                                                    //  Cannot be stolen by using the stealing skill, Cannot be insured
#define ATTR_BLESSED2			0x0800				// blessed sacred holy
#define ATTR_FORSALE			0x1000				// For sale on a vendor.
#define ATTR_STOLEN				0x2000				// The item is hot. m_uidLink = previous owner.
#define ATTR_CAN_DECAY			0x4000				// This item can decay. but it would seem that it would not (ATTR_MOVE_NEVER etc)
#define ATTR_STATIC				0x8000				// WorldForge merge marker. (used for statics saves)

// Not listed by AxisII
#define ATTR_EXCEPTIONAL		0x10000				// Is Exceptional
#define ATTR_ENCHANTED			0x20000				// Is Enchanted
#define ATTR_IMBUED				0x40000				// Is Imbued
#define ATTR_QUESTITEM			0x80000				// Is Quest Item
#define ATTR_INSURED			0x100000			// Is Insured
#define ATTR_NODROP				0x200000			// No-drop
#define ATTR_NOTRADE			0x400000			// No-trade
#define ATTR_ARTIFACT			0x800000			// Artifact
#define ATTR_LOCKEDDOWN			0x1000000			// Is Locked Down
#define ATTR_SECURE				0x2000000			// Is Secure
#define ATTR_REFORGED			0x4000000			// Is Runic Reforged.
#define ATTR_OPENED				0x8000000			// Is Door Opened.
#define ATTR_SHARDBOUND			0x10000000
#define ATTR_ACCOUNTBOUND  		0x20000000
#define ATTR_CHARACTERBOUND		0x40000000
#define ATTR_CANUSE_PARALYZED   0x80000000          // Can able to be used while paralyzed.

// TODO
#define ATTR_CANNOTREPAIR		0x400000000000		// No repair, no fortify
#define ATTR_FACTIONITEM		0x80000000000000	// ? Faction Item (Has cliloc)
#define ATTR_VVVITEM			0x100000000000000	// ? Vice vs Virtue Item (Has CliLoc)


	// NOTE: If this link is set but not valid -> then delete the whole object !
	CUID m_uidLink;		// Linked to this other object in the world. (owned, key, etc)

	// Type specific info. IT_TYPE
    union // 4(more1) + 4(more2) + 6(morep: (2 morex) (2 morey) (1 morez) (1 morem) ) = 14 bytes (+ 2 padding?)
	{
		// IT_NORMAL
		struct	// used only to save and restore all this junk.
		{
			dword m_more1;
			dword m_more2;
            CPointBase m_morep;
		} m_itNormal;

		// IT_CONTAINER
		// IT_CONTAINER_LOCKED
		// IT_DOOR
		// IT_DOOR_OPEN
		// IT_DOOR_LOCKED
		// IT_SHIP_SIDE
		// IT_SHIP_SIDE_LOCKED
		// IT_SHIP_HOLD
		// IT_SHIP_HOLD_LOCK
		struct	// IsTypeLockable()
		{
			CUID m_UIDLock;			// more1=the lock code. normally this is the same as the uid (magic lock=non UID)
			dword m_dwLockComplexity;	// more2=0-1000 = How hard to pick or magic unlock. (conflict with door ?)
		} m_itContainer;

		// IT_SHIP_TILLER
		// IT_KEY
		// IT_SIGN_GUMP
		struct
		{
			CUID m_UIDLock;			// more1 = the lock code. Normally this is the UID, except if uidLink is set.
		} m_itKey;

		// IT_EQ_BANK_BOX
		struct
		{
			dword m_Check_Amount;		// more1=Current amount of gold in account..
			dword m_Check_Restock;		// more2= amount to restock the bank account to
            CPointBase m_pntOpen;		// morep=point we are standing on when opened bank box.
		} m_itEqBankBox;

		// IT_EQ_VENDOR_BOX
		struct
		{
			dword m_junk1;
			dword m_junk2;
            CPointBase m_pntOpen;		// morep=point we are standing on when opened vendor box.
		} m_itEqVendorBox;

		// IT_GAME_BOARD
		struct
		{
			int32 m_GameType;           // more1=0=chess, 1=checkers, 2=backgammon, 3=no pieces.
		} m_itGameBoard;

		// IT_WAND
		// IT_WEAPON_*
		struct
		{
            word m_wHitsCur;		// more1l=eqiv to quality of the item (armor/weapon).
			word m_wHitsMax;		// more1h=can only be repaired up to this level.
			int32 m_spellcharges;	// more2=for a wand etc.
			word m_spell;			// morex=SPELL_TYPE = The magic spell cast on this. (daemons breath)(boots of strength) etc
			word m_spelllevel;		// morey=level of the spell. (0-1000)
			byte m_poison_skill;	// morez=0-100 = Is the weapon poisoned ?
			byte m_nonused;			// morem
		} m_itWeapon;

		// IT_ARMOR
		// IT_ARMOR_CHAIN
		// IT_ARMOR_LEATHER
		// IT_ARMOR_RING
		// IT_ARMOR_BONE
		// IT_SHIELD
		// IT_CLOTHING
		// IT_JEWELRY
		struct
		{
            word m_wHitsCur;		// more1l= eqiv to quality of the item (armor/weapon).
			word m_wHitsMax;		// more1h= can only be repaired up to this level.
			int32 m_spellcharges;	// more2 = ? spell charges ? not sure how used here..
			word m_spell;			// morex = SPELL_TYPE = The magic spell cast on this. (daemons breath)(boots of strength) etc
			word m_spelllevel;		// morey=level of the spell. (0-1000)
		} m_itArmor;

		// IT_SPELL = a magic spell effect. (might be equipped)
		// IT_FIRE
		// IT_SCROLL
		// IT_COMM_CRYSTAL
		// IT_CAMPFIRE
		// IT_LAVA
		struct
		{
			int16 m_PolyStr;	// more1l=polymorph effect (stat modifier) of this on strength.
			int16 m_PolyDex;	// more1h=polymorph effect (stat modifier) of this on dex.
			int32 m_spellcharges;// more2=not sure how used here..
			word m_spell;		// morex=SPELL_TYPE = The magic spell cast on this. (daemons breath)(boots of strength) etc
			word m_spelllevel;	// morey=0-1000=level of the spell.
			byte m_pattern;		// morez = light pattern - CAN_I_LIGHT LIGHT_QTY
		} m_itSpell;

		// IT_SPELLBOOK
		// IT_SPELLBOOK_NECRO
		// IT_SPELLBOOK_PALA
		// IT_SPELLBOOK_EXTRA
		// IT_SPELLBOOK_BUSHIDO
		// IT_SPELLBOOK_NINJITSU
		// IT_SPELLBOOK_ARCANIST
		// IT_SPELLBOOK_MYSTIC
		// IT_SPELLBOOK_MASTERY
		struct
		{
			dword m_spells1;	// more1=Mask of avail spells for spell book.
			dword m_spells2;	// more2=Mask of avail spells for spell book.
		} m_itSpellbook;

		// IT_POTION
		struct
		{
			SPELL_TYPE m_Type;		// more1 = potion effect type
			dword m_dwSkillQuality;	// more2 = 0-1000 Strength of the resulting spell.
			word m_tick;			// morex = countdown to explode purple.
			word m_junk4;
			byte m_ignited;
		} m_itPotion;

		// IT_MAP
		struct
		{
			word m_top;			// more1l=in world coords.
			word m_left;		// more1h=
			word m_bottom;		// more2l=
			word m_right;		// more2h=
			word m_junk3;
			word m_junk4;
			byte m_fPinsGlued;	// morez=pins are glued in place. Cannot be moved.
			byte m_map;			// morem=map
		} m_itMap;

		// IT_FRUIT
		// IT_FOOD
		// IT_FOOD_RAW
		// IT_MEAT_RAW
		struct
		{
            CResourceIDBase m_ridCook;	// more1=Cooks into this. (only if raw)
			CREID_TYPE m_MeatType;		// more2= Meat from what type of creature ?
			word m_spell;				// morex=SPELL_TYPE = The magic spell cast on this. ( effect of eating.)
			word m_spelllevel;			// morey=level of the spell. (0-1000)
			byte m_poison_skill;		// morez=0-100 = Is poisoned ?
			byte m_foodval;				// morem=food value to restore
		} m_itFood;

		// IT_DRINK
		struct
		{
            CResourceIDBase m_ridCook;	// more1=Cooks into this. (only if raw)
			CREID_TYPE m_MeatType;		// more2= Meat from what type of creature ?
			word m_spell;				// morex=SPELL_TYPE = The magic spell cast on this. ( effect of eating.)
			word m_spelllevel;			// morey=level of the spell. (0-1000)
			byte m_poison_skill;		// morez=0-100 = Is poisoned ?
			byte m_foodval;				// morem=food value to restore
		} m_itDrink;

		// IT_CORPSE
		struct	// might just be a sleeping person as well
		{
			dword			m_carved;		// more1 = Corpse is already carved? (0=not carved, 1=carved)
			CUID		m_uidKiller;	// more2 = Who killed this corpse, carved or looted it last. sleep=self.
			CREID_TYPE		m_BaseID;		// morex,morey = The true type of the creature who's corpse this is.
			DIR_TYPE		m_facing_dir;	// morez = Corpse dir. 0x80 = on face.
											// m_vcAmount = the body type.
											// m_uidLink = the creatures ghost.
		} m_itCorpse;

		// IT_LIGHT_LIT
		// IT_LIGHT_OUT
		// IT_WINDOW
		struct
		{
			// CAN_I_LIGHT may be set for others as well..ie.Moon gate conflict
			dword   m_junk1;
			dword	m_junk2;
			word	m_burned;	// morex = out of charges? (1=yes / 0=no)
			word	m_charges;	// morey = how long will the torch last ?
			byte	m_pattern;	// morez = light rotation pattern (LIGHT_PATTERN)
		} m_itLight;

		// IT_EQ_TRADE_WINDOW
		struct
		{
			dword	m_iGold;		// more1
			dword	m_iPlatinum;	// more2
			byte	m_bCheck;		// morex = Check box for trade window.
		} m_itEqTradeWindow;

		// IT_EXPLOSION
		struct
		{
			dword	m_junk1;
			dword	m_junk2;
			word	m_iDamage;		// morex = damage of the explosion
			word	m_wFlags;		// morey = DAMAGE_TYPE = fire,magic,etc
			byte	m_iDist;		// morez = distance range of damage.
		} m_itExplode;	// Make this asyncronous.

		// IT_BOOK
		// IT_MESSAGE
		struct
		{
            CResourceIDBase m_ResID;	// more1 = preconfigured book id from RES_BOOK or Time date stamp for the book/message creation. (if |0x80000000)
		} m_itBook;

		// IT_DEED
		struct
		{
			ITEMID_TYPE m_Type;			// more1 = deed for what multi, item or template ?
			dword		m_dwKeyCode;	// more2 = previous key code. (dry docked ship)
		} m_itDeed;

		// IT_CROPS
		// IT_FOLIAGE - the leaves of a tree normally.
		struct
		{
			int32 m_Respawn_Sec;				// more1 = plant respawn time in seconds. (for faster growth plants)
            CResourceIDBase m_ridFruitOverride;	// more2 = Override for TDATA2 = What is the fruit of this plant
            word m_ridAmount;                   // morex = amount of fruit.
		} m_itCrop;

		// IT_TREE
		// ? IT_ROCK
		// ? IT_WATER
		// ? IT_GRASS
		struct	// Natural resources. tend to be statics.
		{
			CResourceIDBase m_ridRes;	// more1 = base resource type. RES_REGIONRESOURCE
		} m_itResource;

		// IT_FIGURINE
		// IT_EQ_HORSE
		struct
		{
			CREID_TYPE m_ID;	// more1 = What sort of creature will this turn into.
			CUID m_UID;		// more2 = If stored by the stables. (offline creature)
		} m_itFigurine;

		// IT_RUNE
		struct
		{
			int32 m_Strength;			// more1 = How many uses til a rune will wear out ?
			dword m_junk2;
            CPointBase m_ptMark;		// morep = rune marked to a location or a teleport ?
		} m_itRune;

		// IT_TELEPAD
		// IT_MOONGATE
		struct
		{
			int32 m_fPlayerOnly;		// more1 = The gate is player only. (no npcs, xcept pets)
			int32 m_fQuiet;			// more2 = The gate/telepad makes no noise.
            CPointBase m_ptMark;		// morep = marked to a location or a teleport ?
		} m_itTelepad;

		// IT_EQ_MEMORY_OBJ
		struct
		{
			// m_vcAmount = memory type mask.
			word m_Action;		// more1l = NPC_MEM_ACT_TYPE What sort of action is this memory about ? (1=training, 2=hire, etc)
			word m_Skill;		// more1h = SKILL_TYPE = training a skill ?
			dword m_junk2;		// more2 = It was the start time of the memory, now it's in TIMESTAMP (for int64 support)
            CPointBase m_pt;    // morep = Location the memory occured.
								// m_uidLink = what is this memory linked to. (must be valid)
                                // TIMESTAMP = When did the fight start or action take place?
		} m_itEqMemory;

		// IT_MULTI
		// IT_MULTI_CUSTOM
		// IT_SHIP
		struct
		{
			CUID m_UIDCreator;	// more1 = who created this house or ship ?
            ShipMovementType _eMovementType;	// more2 & 0x000000FF. From packet 0xBF.0x32: 0 = Stop Movement, 1 = One Tile Movement, 2 = Normal Movement
			byte m_fAnchored;
			byte m_DirMove;			// DIR_TYPE
			byte m_DirFace;
			// uidLink = my IT_SHIP_TILLER or IT_SIGN_GUMP,
			CUID m_Pilot;
		} m_itShip;

		// IT_SHIP_PLANK
		struct
		{
			CUID m_UIDLock;			// more1 = the lock code. normally this is the same as the uid (magic lock=non UID)
			dword m_dwLockComplexity;	// more2=0-1000 = How hard to pick or magic unlock. (conflict with door ?)
			word m_wSideType;			// morex = type to become (IT_SHIP_SIDE or IT_SHIP_SIDE_LOCKED)
		} m_itShipPlank;

		// IT_PORTCULIS
		// IT_PORT_LOCKED
		struct
		{
			int32 m_z1;			// more1 = The down z height.
			int32 m_z2;			// more2 = The up z height.
		} m_itPortculis;

		// IT_BEE_HIVE
		struct
		{
			int32 m_iHoneyCount;		// more1 = How much honey has accumulated here.
		} m_itBeeHive;

		// IT_LOOM
		struct
		{
            CResourceIDBase m_ridCloth;	// more1 = the cloth type currenctly loaded here.
			int32 m_iClothQty;				// more2 = IS the loom loaded with cloth ?
		} m_itLoom;

		// IT_ARCHERY_BUTTE
		struct
		{
            CResourceIDBase m_ridAmmoType;	// more1 = arrow or bolt currently stuck in it.
			int32 m_iAmmoCount;				// more2 = how many arrows or bolts ?
		} m_itArcheryButte;

		// IT_CANNON_MUZZLE
		struct
		{
			dword m_junk1;
			dword m_Load;			// more2 = Is the cannon loaded ? Mask = 1=powder, 2=shot
		} m_itCannon;

		// IT_EQ_MURDER_COUNT
		struct
		{
			dword m_dwDecayBalance;	// more1 = For the murder flag, how much time is left ?
		} m_itEqMurderCount;

		// IT_ITEM_STONE
		struct
		{
			ITEMID_TYPE m_iItemID;	// more1= generate this item or template.
			int32 m_iPrice;			// more2= ??? gold to purchase / sellback. (vending machine)
			word m_wRegenTime;		// morex=regen time in seconds. 0 = no regen required.
			word m_wAmount;			// morey=Total amount to deliver. 0 = infinite, 0xFFFF=none left
		} m_itItemStone;

		// IT_EQ_STUCK
		struct
		{
			// LINK = what are we stuck to ?
		} m_itEqStuck;

		// IT_WEB
		struct
		{
            dword m_wHitsCur;	// more1 = how much damage the web can take.
		} m_itWeb;

		// IT_DREAM_GATE
		struct
		{
			int m_index;	// more1 = how much damage the web can take.
		} m_itDreamGate;

		// IT_TRAP
		// IT_TRAP_ACTIVE
		// IT_TRAP_INACTIVE
		struct
		{
			ITEMID_TYPE m_AnimID;	// more1 = What does a trap do when triggered. 0=just use the next id.
			int32 m_iDamage;			// more2 = Base damage for a trap.
			word  m_wAnimSec;		// morex = How long to animate as a dangerous trap.
			word  m_wResetSec;		// morey = How long to sit idle til reset.
			byte  m_bPeriodic;		// morez = Does the trap just cycle from active to inactive ?
		} m_itTrap;

		// IT_ANIM_ACTIVE
		struct
		{
			// NOTE: This is slightly dangerous to use as it will overwrite more1 and more2
			ITEMID_TYPE m_PrevID;	// more1 = What to turn back into after the animation.
			IT_TYPE m_PrevType;		// more2 = Any item that will animate.	??? Get rid of this !!
		} m_itAnim;

		// IT_SWITCH
		struct
		{
			ITEMID_TYPE m_SwitchID;	// more1 = the next state of this switch.
			dword		m_junk2;
			word		m_wStep;	// morex = can we just step on this to activate ?
			word		m_wDelay;	// morey = delay this how long before activation.
									// uidLink = the item to use when this item is thrown or used.
		} m_itSwitch;

		// IT_SOUND
		struct
		{
			dword	m_dwSound;	// more1 = SOUND_TYPE
			int32	m_iRepeat;	// more2 =
		} m_itSound;

		// IT_STONE_GUILD
		// IT_STONE_TOWN
		struct
		{
			STONEALIGN_TYPE m_iAlign;	// more1=Neutral, chaos, order.
			int m_iAccountGold;			// more2=How much gold has been dropped on me?
										// ATTR_OWNED = auto promote to member.
		} m_itStone;

		// IT_LEATHER
		// IT_FEATHER
		// IT_FUR
		// IT_WOOL
		// IT_BLOOD
		// IT_BONE
		struct
		{
			int m_junk1;
			CREID_TYPE m_creid;	// more2=the source creature id. (CREID_TYPE)
		} m_itSkin;

	};	// IT_QTY

protected:
	CItem( ITEMID_TYPE id, CItemBase * pItemDef );	// only created via CreateBase()
	bool SetBase(CItemBase* pItemDef);
public:
	virtual ~CItem() override;

	CItem(const CItem& copy) = delete;
	CItem& operator=(const CItem& other) = delete;

protected:
	virtual int FixWeirdness() override;
    virtual void DeletePrepare() override;
    void DeleteCleanup(bool fForce) NONVIRTUAL;
public:
	virtual bool NotifyDelete(); // overridden CItemContainer:: method
	virtual bool Delete(bool fForce = false) override;

protected:
	virtual void _GoAwake() override;
	virtual void _GoSleep() override;

	// On CItem, _OnTick is virtual also because we need to call the topmost superclass:
	//	a CItem can be the base class for CItemShip, CItemMessage...
public:
	virtual bool _OnTick() override;

    virtual bool _CanTick(bool fParentGoingToSleep) const override final;
	bool _CanHoldTimer() const;

    virtual void DupeCopy( const CObjBase * pItem ) override;

	static CItem * CreateBase( ITEMID_TYPE id, IT_TYPE type = IT_INVALID ); // If type == IT_INVALID, read the type from the def (default behaviour)
	static CItem * CreateHeader( tchar * pArg, CObjBase * pCont = nullptr, bool fDupeCheck = false, CChar * pSrc = nullptr );
	static CItem * CreateScript(ITEMID_TYPE id, CChar * pSrc = nullptr, IT_TYPE type = IT_INVALID); // If type == IT_INVALID, read the type from the def (default behaviour)
	CItem * GenerateScript(CChar * pSrc = nullptr);
	static CItem * CreateDupeItem( const CItem * pItem, CChar * pSrc = nullptr, bool fSetNew = false );
	static CItem * CreateTemplate( ITEMID_TYPE id, CObjBase* pCont = nullptr, CChar * pSrc = nullptr );

	static CItem * ReadTemplate( CResourceLock & s, CObjBase * pCont );

    CUID GetComponentOfMulti() const;
    CUID GetLockDownOfMulti() const;
    void SetComponentOfMulti(const CUID& uidMulti);
    void SetLockDownOfMulti(const CUID& uidMulti);

    bool CanHear() const noexcept;
	virtual void OnHear( lpctstr pszCmd, CChar * pSrc );

	CItemBase * Item_GetDef() const noexcept;

	ITEMID_TYPE GetID() const;
    virtual dword GetIDCommon() const override final; // The unique index id (will NOT be the same as artwork if outside artwork range).

	bool SetBaseID( ITEMID_TYPE id );
	bool SetID( ITEMID_TYPE id );

	bool IsSameDispID( ITEMID_TYPE id ) const;	// account for flipped types ?
	bool SetDispID( ITEMID_TYPE id );
    inline ITEMID_TYPE GetDispID() const noexcept {
        // This is what the item looks like.
        // May not be the same as the item that defines it's type.
        return m_dwDispIndex;
    }

	void SetAnim( ITEMID_TYPE id, int64 iTicksTimeout); // time in ticks

	virtual int IsWeird() const override;
	char GetFixZ(CPointMap pt, uint64 uiBlockFlags = 0);

	byte GetSpeed() const;

    /**
    * @fn  byte GetRangeL() const;
    * @brief   Returns the RangeLow.
    * @return  Value.
    */
    byte GetRangeL() const;

    /**
    * @fn  byte GetRangeH() const;
    * @brief   Returns the RangeHigh.
    * @return  Value.
    */
    byte GetRangeH() const;

	/**
  * @fn  HUE_TYPE GetHueVisible () const;
  *
  * @brief   Gets the "fake" hue before sending the packet to client. The real hue of the item do not change.
  *
  * @return  The hue that the client will see the item.
  */
	HUE_TYPE GetHueVisible() const;

	void SetAttr(uint64 uiAttr) noexcept
	{
		m_Attr |= uiAttr;
	}
	void ClrAttr(uint64 uiAttr) noexcept
	{
		m_Attr &= ~uiAttr;
	}
    uint64 GetAttrRaw() const noexcept
    {
        return m_Attr;
    }
	bool IsAttr(uint64 uiAttr) const noexcept
	{
        // true even if only one flag among those passed is present
		return (m_Attr & uiAttr);
	}
	void SetCanUse(uint64 uiCanUse) noexcept
	{
		m_CanUse |= uiCanUse;
	}
	void ClrCanUse(uint64 uiCanUse) noexcept
	{
		m_CanUse &= ~uiCanUse;
	}
	bool IsCanUse(uint64 uiCanUse) const noexcept
	{
        // true even if only one flag among those passed is present
        return (m_CanUse & uiCanUse);

        // true only if m_CanUse has every one of the passed flags.
		//return ((m_CanUse & uiCanUse) == uiCanUse);
	}

	height_t GetHeight() const;

	int64  GetDecayTime() const;
	void SetDecayTime(int64 iMsecsTimeout, bool fOverrideAlways = false);
    void SetDecayTimeD(int64 iTenthsTimeout, bool fOverrideAlways = false)
    {
        SetDecayTime(iTenthsTimeout * MSECS_PER_TENTH, fOverrideAlways);
    }
    void SetDecayTimeS(int64 iSecondsTimeout, bool fOverrideAlways = false)
    {
        SetDecayTime(iSecondsTimeout * MSECS_PER_SEC, fOverrideAlways);
    }

	SOUND_TYPE GetDropSound( const CObjBase * pObjOn ) const;
	bool IsTopLevelMultiLocked() const;
	bool IsMovableType() const;
	bool IsMovable() const;

    [[nodiscard]]
    virtual int GetVisualRange() const override;

	bool IsStackableException() const;
	bool IsStackable( const CItem * pItem ) const;
	bool IsStackableType() const
	{
		return Can(CAN_I_PILE);
	}

	virtual bool IsSameType( const CObjBase * pObj ) const;
	bool Stack( CItem * pItem , bool fCheckOnly = false);
	word ConsumeAmount( word iQty = 1 );

	void SetAmount( word amount );
	word GetMaxAmount();
	bool SetMaxAmount( word amount );
	void SetAmountUpdate( word amount );
	word GetAmount() const noexcept
	{
		return m_wAmount;
	}
    bool CanSendAmount() const noexcept;

    CREID_TYPE GetCorpseType() const;
    void  SetCorpseType( CREID_TYPE id );

	virtual lpctstr GetName() const override;	// allowed to be default name.
	lpctstr GetNameFull( bool fIdentified ) const;
	virtual bool SetName( lpctstr pszName ) override;

	virtual int GetWeight(word amount = 0) const override;

protected:	virtual void _SetTimeout(int64 iMsecs) override final;

public:
	virtual void OnMoveFrom()   // Moving from current location.
    {
    }
	virtual bool MoveTo(const CPointMap& pt, bool fForceFix = false) override; // Put item on the ground here.
	bool MoveToUpdate(const CPointMap& pt, bool fForceFix = false);
	bool MoveToDecay(const CPointMap & pt, int64 iMsecsTimeout, bool fForceFix = false);
	bool MoveToCheck(const CPointMap & pt, CChar * pCharMover = nullptr );
	virtual bool MoveNearObj( const CObjBaseTemplate *pItem, ushort uiSteps = 0 ) override;

    [[nodiscard]] RETURNS_NOTNULL
        virtual CObjBaseTemplate* GetTopLevelObj() override;
    [[nodiscard]] RETURNS_NOTNULL
        virtual const CObjBaseTemplate* GetTopLevelObj() const override;

    CObjBase * GetContainer() const noexcept;
	CItem * GetTopContainer();
	const CItem* GetTopContainer() const;

	uchar GetContainedGridIndex() const noexcept {
		return m_containedGridIndex;
	}
	void SetContainedGridIndex(uchar index) noexcept {
		m_containedGridIndex = index;
	}

	bool IsUnequipping() const noexcept {
		return _fUnequipping;
	}
	void SetUnequipping(bool fUnequipping) noexcept {
		_fUnequipping = fUnequipping;
	}

	virtual void Update( const CClient * pClientExclude = nullptr ) override;	// send this new item to everyone.
	virtual void Flip() override;
	bool LoadSetContainer( const CUID& uid, LAYER_TYPE layer );

	void WriteUOX( CScript & s, int index, int dx, int dy );

	void r_WriteMore1( CSString & sVal );
	void r_WriteMore2( CSString & sVal );
    void r_LoadMore1(dword dwVal);
    void r_LoadMore2(dword dwVal);

    lpctstr ResourceGetName(const CResourceID& rid);
    lpctstr ResourceTypedGetName(const CResourceIDBase& rid, RES_TYPE iExpectedType, lptstr* ptcOutError);

	virtual bool r_GetRef( lpctstr & ptcKey, CScriptObj * & pRef ) override;
	virtual void r_Write( CScript & s ) override;
	virtual bool r_WriteVal( lpctstr ptcKey, CSString & s, CTextConsole * pSrc = nullptr, bool fNoCallParent = false, bool fNoCallChildren = false ) override;
	virtual bool r_LoadVal( CScript & s ) override;
	virtual bool r_Load( CScript & s ) override; // Load an item from script
	virtual bool r_Verb( CScript & s, CTextConsole * pSrc ) override; // Execute command from script

public:
	/**
    * @brief   Queries if a trigger is active ( m_RunningTrigger ) .
    * @param   trig    The trig.
    * @return  true if the trigger is active, false if not.
    */
    bool IsTriggerActive(lpctstr trig) const;

    /**
    * @brief   Sets trigger active ( m_RunningTrigger ).
    * @param   trig    The trig.
    */
    void SetTriggerActive(lpctstr trig = nullptr);

    virtual TRIGRET_TYPE OnTrigger( lpctstr pszTrigName, CScriptTriggerArgsPtr const& pScriptArgs, CTextConsole * pSrc ) override;
    TRIGRET_TYPE OnTrigger( ITRIG_TYPE trigger, CScriptTriggerArgsPtr const& pScriptArgs, CTextConsole * pSrc );

	// Item type specific stuff.
    inline bool IsType(IT_TYPE type) const noexcept {
        return ( m_type == type );
    }
    inline IT_TYPE GetType() const noexcept {
        return m_type;
    }
	bool SetType( IT_TYPE type, bool fPreCheck = true );

    /**
    * Checks, whether item has type of hair or facial hair (t_hair / t_beard)
    *
    * @return True if so, false otherwise.
    */
    bool IsTypeHair() const noexcept;
	bool IsTypeLit() const;
	bool IsTypeBook() const;
	bool IsTypeSpellbook() const;
	bool IsTypeArmor() const;
	bool IsTypeWeapon() const;
	bool IsTypeMulti() const;
	bool IsTypeArmorWeapon() const;
	bool IsTypeLocked() const;
	bool IsTypeLockable() const;
	bool IsTypeSpellable() const;
    bool IsTypeEquippable() const;

	virtual bool IsResourceMatch( const CResourceID& rid, dword dwArg ) const override;

	bool IsValidLockLink( CItem * pItemLock ) const;
	bool IsValidLockUID() const;
	bool IsKeyLockFit( dword dwLockUID ) const;

	void ConvertBoltToCloth();

    const CFactionDef* GetSlayer() const noexcept;
    CFactionDef* GetSlayer() noexcept;

	// Spells
	SKILL_TYPE GetSpellBookSkill();
	SPELL_TYPE GetScrollSpell() const;
	bool IsSpellInBook( SPELL_TYPE spell ) const;
	uint GetSpellcountInBook() const;
	uint AddSpellbookScroll( CItem * pItem );
	uint AddSpellbookSpell( SPELL_TYPE spell, bool fUpdate );

	//Doors
	bool IsDoorOpen() const;
	bool Use_Door( bool fJustOpen );
	bool Use_DoorNew( bool bJustOpen );
	bool Use_Portculis();
	SOUND_TYPE Use_Music( bool fWell ) const;

	bool SetMagicLock( CChar * pCharSrc, int iSkillLevel );
	void SetSwitchState();
	void SetTrapState( IT_TYPE state, ITEMID_TYPE id, int iTimeSec );
	int Use_Trap();
	bool Use_Light();
	int Use_LockPick( CChar * pCharSrc, bool fTest, bool fFail );
	lpctstr Use_SpyGlass( CChar * pUser ) const;
	lpctstr Use_Sextant( CPointMap pntCoords ) const;

	bool IsBookWritable() const;
	bool IsBookSystem() const;

	void OnExplosion();
    virtual bool OnSpellEffect( SPELL_TYPE spell, CChar * pCharSrc, int iSkillLevel, CItem * pSourceItem, bool fReflecting = false, int64 iDuration = 0) override;
	int OnTakeDamage( int iDmg, CChar * pSrc, DAMAGE_TYPE uType = DAMAGE_HIT_BLUNT );

	int Armor_GetRepairPercent() const;
	lpctstr Armor_GetRepairDesc() const;
	bool Armor_IsRepairable() const;
	int Armor_GetDefense() const;
	int Weapon_GetAttack(bool bGetRange = true) const;
	SKILL_TYPE Weapon_GetSkill() const;
	SOUND_TYPE Weapon_GetSoundHit() const;
	SOUND_TYPE Weapon_GetSoundMiss() const;
	void Weapon_GetRangedAmmoAnim(ITEMID_TYPE &id, dword &hue, dword &render);
	CResourceID Weapon_GetRangedAmmoRes();
	CItem *Weapon_FindRangedAmmo(const CResourceID& id);

	bool IsMemoryTypes( word wType ) const;

	bool Ship_Plank( bool fOpen );

	void Plant_SetTimer();
	bool Plant_OnTick();
	void Plant_CropReset();
	bool Plant_Use( CChar * pChar );
    bool Plant_SetID(ITEMID_TYPE id);

	CItem * UnStackSplit( word amount, CChar * pCharSrc = nullptr );
};

/**
 * @brief Fires @Unequip for an item equipped on a char, before the item is removed from that char.
 *
 * The trigger runs while the item is still equipped, before anything is changed, so a script can move or remove the item
 *  without leaving the removal halfway. The item stays marked as being unequipped until the guard is destroyed: the removal
 *  that follows doesn't fire @Unequip again, and nothing else removes it in the meanwhile (eg. the STR check of the char).
 * If the script moved (or removed) the item, IsItemMoved() is true and the caller must stop: the script wins.
 */
class CItemUnequipGuard
{
public:
    /**
     * @param pItem The item that is going to be removed from its container.
     * @param pDest Where it is moved to, or nullptr. Nothing is fired if it's already there (eg. a layer change on the same char).
     */
    CItemUnequipGuard(CItem* pItem, const CSObjCont* pDest);
    ~CItemUnequipGuard() noexcept;

    CItemUnequipGuard(const CItemUnequipGuard&) = delete;
    CItemUnequipGuard& operator=(const CItemUnequipGuard&) = delete;

    bool IsItemMoved() const noexcept {
        return _fItemMoved;
    }

private:
    CItem* _pItem;
    bool _fOwner;       // This guard fired the trigger and marked the item.
    bool _fItemMoved;   // The trigger moved or removed the item.
};

#endif // _INC_CITEM_H
