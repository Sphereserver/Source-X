#include "../common/sphere_library/CSRand.h"
//#include "../common/CException.h" // included in the precompiled header
//#include "../common/CExpression.h" // included in the precompiled header
#include "../common/CLog.h"
#include "../sphere/ProfileTask.h"
#include "../sphere/ProfileData.h"
#include "chars/CChar.h"
#include "chars/CCharNPC.h"
#include "clients/CClient.h"
#include "components/CCSpawn.h"
#include "components/CCItemDamageable.h"
#include "items/CItem.h"
#include "CWorld.h"
#include "CWorldGameTime.h"
#include "CServer.h"
#include "triggers.h"
#include "CSector.h"


#define SECTOR_TICKING_PERIOD	30 * 1000	// Every 30 seconds.


//////////////////////////////////////////////////////////////////
// -CSector

CSector::CSector() : CTimedObject(PROFILE_SECTORS)
{
	m_ListenItems = 0;

	m_RainChance = 0;		// 0 to 100%
	m_ColdChance = 0;		// Will be snow if rain chance success.

	m_dwFlags = 0;
	m_fSaveParity = false;
    GoSleep();    // Every sector is sleeping at start, they only awake when any player enter (this eases the load at startup).
}

CSector::~CSector()
{
	ASSERT( ! GetClientsNumber());
}

void CSector::Init(int index, uchar map, short x, short y)
{
	CSectorBase::Init(index, map, x, y);
	SetDefaultWeatherChance();
}

enum SECC_TYPE
{
    SECC_CANSLEEP,
	SECC_CLIENTS,
	SECC_COLDCHANCE,
	SECC_COMPLEXITY,
	SECC_FLAGS,
	SECC_ISDARK,
	SECC_ISNIGHTTIME,
    SECC_ISSLEEPING,
    SECC_ITEMCOUNT,
	SECC_LIGHT,
	SECC_LOCALTIME,
	SECC_LOCALTOD,
	SECC_NUMBER,
	SECC_RAINCHANCE,
	SECC_SEASON,
	SECC_WEATHER,
	SECC_QTY
};

lpctstr const CSector::sm_szLoadKeys[SECC_QTY+1] =
{
    "CANSLEEP",
	"CLIENTS",
	"COLDCHANCE",
	"COMPLEXITY",
	"FLAGS",
	"ISDARK",
	"ISNIGHTTIME",
    "ISSLEEPING",
	"ITEMCOUNT",
	"LIGHT",
	"LOCALTIME",
	"LOCALTOD",
	"NUMBER",
	"RAINCHANCE",
	"SEASON",
	"WEATHER",
	nullptr
};

bool CSector::r_WriteVal( lpctstr ptcKey, CSString & sVal, CTextConsole * pSrc, bool fNoCallParent, bool fNoCallChildren )
{
    UnreferencedParameter(fNoCallParent);
    UnreferencedParameter(fNoCallChildren);
	ADDTOCALLSTACK("CSector::r_WriteVal");
	EXC_TRY("WriteVal");

	static constexpr CValStr sm_ComplexityTitles[] =
	{
		{ "HIGH", INT32_MIN },	// speech can be very complex if low char count
		{ "MEDIUM", 5 },
		{ "LOW", 10 },
		{ nullptr, INT32_MAX }
	};

    SECC_TYPE key = (SECC_TYPE)FindTableHeadSorted(ptcKey, sm_szLoadKeys, ARRAY_COUNT(sm_szLoadKeys) - 1);
	switch ( key )
	{
        case SECC_CANSLEEP:
            {
                ptcKey += 8;
                const bool fCheckAdjacents = Exp_GetVal(ptcKey);
                sVal.FormatBVal(_CanSleep(fCheckAdjacents));
                return true;
            }
		case SECC_CLIENTS:
			sVal.FormatVal(m_Chars_Active.GetClientsNumber());
			return true;
		case SECC_COLDCHANCE:
			sVal.FormatVal( GetColdChance());
			return true;
		case SECC_COMPLEXITY:
			if ( ptcKey[10] == '.' )
			{
				ptcKey += 11;
				sVal = !strcmpi( ptcKey, sm_ComplexityTitles->FindName((int)GetCharComplexity()) ) ? "1" : "0";
				return true;
			}
			sVal.FormatSTVal( GetCharComplexity() );
			return true;
		case SECC_FLAGS:
			sVal.FormatHex(m_dwFlags);
			return true;
		case SECC_LIGHT:
			sVal.FormatVal(GetLight());
			return true;
		case SECC_LOCALTIME:
			sVal = GetLocalGameTime();
			return true;
		case SECC_LOCALTOD:
			sVal.FormatVal( GetLocalTime());
			return true;
		case SECC_NUMBER:
			sVal.FormatVal(m_index);
			return true;
		case SECC_ISDARK:
			sVal.FormatVal( IsDark() );
			return true;
		case SECC_ISNIGHTTIME:
			{
				const int iMinutes = GetLocalTime();
				sVal = ( iMinutes < 7*60 || iMinutes > (9+12)*60 ) ? "1" : "0";
			}
			return true;
        case SECC_ISSLEEPING:
            sVal.FormatVal(_IsSleeping());
            return true;
		case SECC_RAINCHANCE:
			sVal.FormatVal( GetRainChance());
			return true;
		case SECC_ITEMCOUNT:
			sVal.FormatSTVal(GetItemComplexity());
			return true;
		case SECC_SEASON:
			sVal.FormatVal((int)GetSeason());
			return true;
		case SECC_WEATHER:
			sVal.FormatVal((int)GetWeather());
			return true;
        default:
            break;
	}
	EXC_CATCH;

	EXC_DEBUG_START;
	EXC_ADD_KEYRET(pSrc);
	EXC_DEBUG_END;
	return false;
}

void CSector::_GoSleep()
{
    ADDTOCALLSTACK("CSector::_GoSleep");
    EXC_TRY("_GoSleep");

    const ProfileTask charactersTask(PROFILE_TIMERS);
    CTimedObject::_GoSleep();

    EXC_SET_BLOCK("Active Chars");
	for (CSObjContRec* pObjRec : m_Chars_Active)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
        const bool fCanTick = pChar->_CanTick(true);
		ASSERT(!pChar->IsDisconnected());
        if (!fCanTick)
            pChar->GoSleep();
    }

    EXC_SET_BLOCK("Disconnected Chars");
	for (CSObjContRec* pObjRec : m_Chars_Disconnect)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
        const bool fCanTick = pChar->_CanTick(true);
		ASSERT(pChar->IsDisconnected());
		if (!fCanTick)
			pChar->GoSleep();
	}

    EXC_SET_BLOCK("Items");
	for (CSObjContRec* pObjRec : m_Items)
	{
		CItem* pItem = static_cast<CItem*>(pObjRec);
        const bool fCanTick = pItem->_CanTick(true);
        if (!fCanTick)
            pItem->GoSleep();
    }
    EXC_CATCH;
}

void CSector::GoSleep()
{
	ADDTOCALLSTACK("CSector::GoSleep");
    MT_ENGINE_UNIQUE_LOCK_SET(this);
	CSector::_GoSleep();
}

void CSector::_GoAwake()
{
    ADDTOCALLSTACK("CSector::_GoAwake");
    EXC_TRY("_GoAwake");

    const ProfileTask charactersTask(PROFILE_TIMERS);
    CTimedObject::_GoAwake();  // Awake it first, otherwise other things won't work.

    EXC_SET_BLOCK("Active Chars");
	for (CSObjContRec* pObjRec : m_Chars_Active)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		const bool fSleeping = pChar->IsSleeping();
		ASSERT(!pChar->IsDisconnected());
		if (fSleeping)
			pChar->GoAwake();
	}

    EXC_SET_BLOCK("Disconnected Chars");
	for (CSObjContRec* pObjRec : m_Chars_Disconnect)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
        const bool fCanTick = pChar->_CanTick(false);
		ASSERT(pChar->IsDisconnected());
        // If disconnected, they will only "partly" go awake: they will only have char periodic ticks.
        if (fCanTick)
			pChar->GoAwake();
	}

    EXC_SET_BLOCK("Items");
	for (CSObjContRec* pObjRec : m_Items)
	{
		CItem* pItem = static_cast<CItem*>(pObjRec);
		const bool fSleeping = pItem->IsSleeping();
		if (fSleeping)
        	pItem->GoAwake();
    }

    EXC_SET_BLOCK("Adjacent sectors sleep status");
    /*
    * Awake adjacent sectors when awaking this one to avoid the effect
    * of NPCs being stop until you enter the sector, or all the spawns
    * generating NPCs at once.
    */
    // Using the 'static' keyword isn't thread safe. We assume that we are managing sectors only on a single thread...
    static CSector *pCentral = nullptr;   // do this only for the awaken sector
    if (!pCentral)
    {
        pCentral = this;
        for (int i = 0; i < (int)DIR_QTY; ++i)
        {
            CSector *pSector = _GetAdjacentSector((DIR_TYPE)i);
            if (pSector && pSector->IsSleeping())
            {
                pSector->GoAwake();
            }
        }
        pCentral = nullptr;
    }

    EXC_SET_BLOCK("Tick myself");
    _OnTick();   // Unknown time passed, make the sector tick now to reflect any possible environ changes.

    EXC_CATCH;
}

void CSector::GoAwake()
{
	ADDTOCALLSTACK("CSector::GoAwake");
    MT_ENGINE_UNIQUE_LOCK_SET(this);
	CSector::_GoAwake();
}

bool CSector::r_LoadVal( CScript &s )
{
	ADDTOCALLSTACK("CSector::r_LoadVal");
	EXC_TRY("LoadVal");
	switch ( FindTableSorted( s.GetKey(), sm_szLoadKeys, ARRAY_COUNT( sm_szLoadKeys )-1 ))
	{
		case SECC_COLDCHANCE:
			SetWeatherChance( false, s.HasArgs() ? s.GetArgVal() : -1 );
			return true;
		case SECC_FLAGS:
            m_dwFlags = s.GetArgDWVal();
			return true;
		case SECC_LIGHT:
			if ( g_Cfg.m_fAllowLightOverride )
				SetLight( s.HasArgs() ? s.GetArgVal() : -1 );
			else
				g_Log.EventWarn("AllowLightOverride flag is disabled in sphere.ini, so sector's LIGHT property wasn't set\n");
			return true;
		case SECC_RAINCHANCE:
			SetWeatherChance( true, s.HasArgs() ? s.GetArgVal() : -1 );
			return true;
		case SECC_SEASON:
			SetSeason(s.HasArgs() ? SEASON_TYPE(s.GetArgVal()) : SEASON_Summer);
			return (true);
		case SECC_WEATHER:
			SetWeather(s.HasArgs() ? WEATHER_TYPE(s.GetArgVal()) : WEATHER_DRY);
			return true;
	}
	EXC_CATCH;

	EXC_DEBUG_START;
	EXC_ADD_SCRIPT;
	EXC_DEBUG_END;
	return false;
}

enum SEV_TYPE
{
	#define ADD(a,b) SEV_##a,
	#include "../tables/CSector_functions.tbl"
	#undef ADD
	SEV_QTY
};

lpctstr const CSector::sm_szVerbKeys[SEV_QTY+1] =
{
	#define ADD(a,b) b,
	#include "../tables/CSector_functions.tbl"
	#undef ADD
	nullptr
};

bool CSector::r_Verb( CScript & s, CTextConsole * pSrc )
{
	ADDTOCALLSTACK("CSector::r_Verb");
	ASSERT(pSrc);
	EXC_TRY("Verb-Statement");
	int index = FindTableSorted( s.GetKey(), sm_szVerbKeys, ARRAY_COUNT(sm_szVerbKeys)-1 );
	switch (index)
	{
		case SEV_ALLCHARS:		// "ALLCHARS"
			v_AllChars( s, pSrc );
			break;
		case SEV_ALLCHARSIDLE:	// "ALLCHARSIDLE"
			v_AllCharsIdle( s, pSrc );
			break;
		case SEV_ALLCLIENTS:	// "ALLCLIENTS"
			v_AllClients( s, pSrc );
			break;
		case SEV_ALLITEMS:		// "ALLITEMS"
			v_AllItems( s, pSrc );
			break;
        case SEV_AWAKE:
            if (!_IsSleeping())
            {
                break;
            }
            _GoAwake();
            break;
		case SEV_DRY:	// "DRY"
			SetWeather( WEATHER_DRY );
			break;
		case SEV_LIGHT:
			if ( g_Cfg.m_fAllowLightOverride )
				SetLight( (s.HasArgs()) ? s.GetArgVal() : -1 );
			else
				g_Log.EventWarn("AllowLightOverride flag is disabled in sphere.ini, so sector's LIGHT property wasn't set\n");
			break;
		case SEV_RAIN:
			SetWeather(s.HasArgs() ? WEATHER_TYPE(s.GetArgVal()) : WEATHER_RAIN);
			break;
		case SEV_RESPAWN:
		{
			// RESPAWN [ALL][,1]: ALL for the whole world, 1 to remove what the spawns generated and generate it again.
			tchar *ppArgs[2];
			const int iArgs = Str_ParseCmds(s.GetArgStr(), ppArgs, (int)ARRAY_COUNT(ppArgs), ", ");
			bool fAll = false, fRemove = false;
			for (int i = 0; i < iArgs; ++i)
			{
				if (toupper(ppArgs[i][0]) == 'A')
					fAll = true;
				else
				{
					lpctstr ptcArg = ppArgs[i];
					fRemove = (Exp_GetLLVal(ptcArg) != 0);
				}
			}
			fAll ? g_World.Respawn(fRemove) : (void)Respawn(fRemove);
			break;
		}
		case SEV_RESTOCK:	// x
			// restock now all the vendors in the Sector (or in the World), the spawns are refilled by RESPAWN.
			( toupper(s.GetArgRaw()[0]) == 'A' ) ? g_World.Restock() : Restock();
			break;
		case SEV_SEASON:
			SetSeason(SEASON_TYPE(s.GetArgVal()));
			break;
        case SEV_SLEEP:
            {
                if (_IsSleeping())
                {
                    break;
                }
                if (!s.HasArgs())// with no args it will check if it can sleep before, to avoid possible problems.
                {
                    if (!_CanSleep(true))
                    {
                        break;
                    }
                }
                _GoSleep();
            }
            break;
		case SEV_SNOW:
			SetWeather( WEATHER_SNOW );
			break;
		default:
			return CScriptObj::r_Verb( s, pSrc );
	}
	return true;
	EXC_CATCH;

	EXC_DEBUG_START;
	EXC_ADD_SCRIPTSRC;
	EXC_DEBUG_END;
	return false;
}

void CSector::r_Write()
{
	ADDTOCALLSTACK_DEBUG("CSector::r_Write");
	if ( m_fSaveParity == g_World.m_fSaveParity )
		return; // already saved.

    CPointMap const& pt = m_BasePointSectUnits;

	m_fSaveParity = g_World.m_fSaveParity;
	bool fHeaderCreated = false;

	if ( m_dwFlags > 0)
	{
		g_World.m_FileWorld.WriteSection("SECTOR %d,%d,0,%d", pt.m_x, pt.m_y, pt.m_map );
		g_World.m_FileWorld.WriteKeyHex("FLAGS", m_dwFlags);
		fHeaderCreated = true;
	}

	if (g_Cfg.m_fAllowLightOverride && IsLightOverriden())
	{
		if (fHeaderCreated == false )
		{
			g_World.m_FileWorld.WriteSection("SECTOR %d,%d,0,%d", pt.m_x, pt.m_y, pt.m_map);
			fHeaderCreated = true;
		}

		g_World.m_FileWorld.WriteKeyVal("LIGHT", GetLight());
	}

	if (!g_Cfg.m_fNoWeather && (IsRainOverriden() || IsColdOverriden()))
	{
		if (fHeaderCreated == false )
		{
			g_World.m_FileWorld.WriteSection("SECTOR %d,%d,0,%d", pt.m_x, pt.m_y, pt.m_map);
			fHeaderCreated = true;
		}

		if ( IsRainOverriden() )
			g_World.m_FileWorld.WriteKeyVal("RAINCHANCE", GetRainChance());

		if ( IsColdOverriden() )
			g_World.m_FileWorld.WriteKeyVal("COLDCHANCE", GetColdChance());
	}

	if (GetSeason() != SEASON_Summer)
	{
		if (fHeaderCreated == false )
			g_World.m_FileWorld.WriteSection("SECTOR %d,%d,0,%d", pt.m_x, pt.m_y, pt.m_map);

		g_World.m_FileWorld.WriteKeyVal("SEASON", GetSeason());
	}

	// Chars in the sector.
	for (CSObjContRec* pObjRec : m_Chars_Active.GetIterationSafeCont())
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		pChar->r_WriteParity(pChar->m_pPlayer ? g_World.m_FilePlayers : g_World.m_FileWorld);
	}

	// Inactive Client Chars, ridden horses and dead NPCs (NOTE: Push inactive player chars out to the account files here?)
	for (CSObjContRec* pObjRec : m_Chars_Disconnect.GetIterationSafeCont())
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		pChar->r_WriteParity(pChar->m_pPlayer ? g_World.m_FilePlayers : g_World.m_FileWorld);
	}

	// Items on the ground.
	for (CSObjContRec* pObjRec : m_Items.GetIterationSafeCont())
	{
		CItem* pItem = static_cast<CItem*>(pObjRec);
        if (pItem->IsTypeMulti())
        {
            pItem->r_WriteSafe(g_World.m_FileMultis);
        }
        else if (!pItem->IsAttr(ATTR_STATIC))
        {
            pItem->r_WriteSafe(g_World.m_FileWorld);
        }
	}
}

bool CSector::v_AllChars( CScript & s, CTextConsole * pSrc )
{
	ADDTOCALLSTACK("CSector::v_AllChars");

	CScript script(s.GetArgStr());
	script.CopyParseState(s);

	bool fRet = false;

	// Loop through all the characters in m_Chars_Active.
	// We should start at the end incase some are removed during the loop.
	for (CSObjContRec* pObjRec : m_Chars_Active.GetIterationSafeContReverse())
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);

		// Check that a character was returned and keep looking if not.
		if (pChar == nullptr)
			continue;

		// Execute the verb on the character
		fRet |= pChar->r_Verb(script, pSrc);
	}
	return fRet;
}

bool CSector::v_AllCharsIdle( CScript & s, CTextConsole * pSrc )
{
	ADDTOCALLSTACK("CSector::v_AllCharsIdle");
	CScript script(s.GetArgStr());
	script.CopyParseState(s);

	bool fRet = false;

	// Loop through all the characters in m_Chars_Disconnect.
	// We should start at the end incase some are removed during the loop.
	for (CSObjContRec* pObjRec : m_Chars_Disconnect.GetIterationSafeContReverse())
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);

		// Check that a character was returned and keep looking if not.
		if (pChar == nullptr)
			continue;

		// Execute the verb on the character
		fRet |= pChar->r_Verb(script, pSrc);
	}
	return fRet;
}

bool CSector::v_AllItems( CScript & s, CTextConsole * pSrc )
{
	ADDTOCALLSTACK("CSector::v_AllItems");
	CScript script(s.GetArgStr());
	script.CopyParseState(s);

	bool fRet = false;

	// Loop through all the items in the sector.
	for (CSObjContRec* pObjRec : m_Items.GetIterationSafeContReverse())
	{
		CItem* pItem = static_cast<CItem*>(pObjRec);

		// Check that an item was returned and keep looking if not.
		if (pItem == nullptr)
			continue;

		// Execute the verb on the item
		fRet |= pItem->r_Verb(script, pSrc);
	}

	return fRet;
}

bool CSector::v_AllClients( CScript & s, CTextConsole * pSrc )
{
	ADDTOCALLSTACK("CSector::v_AllClients");

	CScript script(s.GetArgStr());
	script.CopyParseState(s);

	bool fRet = false;

	// Loop through all the characters in m_Chars_Active.
	// We should start at the end incase some are removed during the loop.
	for (CSObjContRec* pObjRec : m_Chars_Active.GetIterationSafeContReverse())
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);

		// Check that a character was returned and keep looking if not.
		if (pChar == nullptr)
			continue;

		// Check that the character is a client (we only want to affect clients with this)
		if (!pChar->IsClientActive())
			continue;

		// Execute the verb on the client
		fRet |= pChar->r_Verb(script, pSrc);
	}
	return fRet;
}

int CSector::GetLocalTime() const
{
	ADDTOCALLSTACK("CSector::GetLocalTime");
	//	Get local time of the day (in minutes)
    const CPointMap& pt = m_BasePointSectUnits;
    const CSectorList& pSectors = CSectorList::Get();
    const MapSectorsData& sd = pSectors.GetMapSectorDataUnchecked(pt.m_map);
    int64 iLocalTime = CWorldGameTime::GetCurrentTimeInGameMinutes();

	if ( !g_Cfg.m_fAllowLightOverride )
	{
        iLocalTime += ( pt.m_x * 24*60 ) / sd.iSectorColumns;
	}
	else
	{
		// Time difference between adjacent sectors in minutes
        const int iSectorTimeDiff = (24*60) / sd.iSectorColumns;

		// Calculate the # of columns between here and Castle Britannia ( x = 1400 )
        // TODO: This code doesn't actually do that...
        const int iSectorOffset = pt.m_x;

		// Calculate the time offset from global time
		const int iTimeOffset = iSectorOffset * iSectorTimeDiff;

		// Calculate the local time
		iLocalTime += iTimeOffset;
	}
	return (iLocalTime % (24*60));
}

lpctstr CSector::GetLocalGameTime() const
{
	ADDTOCALLSTACK("CSector::GetLocalGameTime");
	return CServerTime::GetTimeMinDesc(GetLocalTime());
}

bool CSector::IsMoonVisible(uint iPhase, int iLocalTime) const
{
	ADDTOCALLSTACK("CSector::IsMoonVisible");
	// When is moon rise and moon set ?
	iLocalTime %= (24*60);		// just to make sure (day time in minutes) 1440
	switch (iPhase)
	{
		case 0:	// new moon
			return ( (iLocalTime > 360) && (iLocalTime < 1080) );
		case 1:	// waxing crescent
			return ( (iLocalTime > 540) && (iLocalTime < 1270) );
		case 2:	// first quarter
			return ( iLocalTime > 720 );
		case 3:	// waxing gibbous
			return ( (iLocalTime < 180) || (iLocalTime > 900) );
		case 4:	// full moon
			return ( (iLocalTime < 360) || (iLocalTime > 1080) );
		case 5:	// waning gibbous
			return ( (iLocalTime < 540) || (iLocalTime > 1270) );
		case 6:	// third quarter
			return ( iLocalTime < 720 );
		case 7:	// waning crescent
			return ( (iLocalTime > 180) && (iLocalTime < 900) );
		default: // How'd we get here?
			return false;
	}
}

byte CSector::GetLightCalc( bool fQuickSet ) const
{
	ADDTOCALLSTACK("CSector::GetLightCalc");
	// What is the light level default here in this sector.

	if ( g_Cfg.m_fAllowLightOverride && IsLightOverriden() )
		return m_Env.m_Light;

	if ( IsInDungeon() )
		return (uchar)std::clamp(g_Cfg.m_iLightDungeon, LIGHT_BRIGHT, LIGHT_DARK);

	int localtime = GetLocalTime();

	if ( !g_Cfg.m_fAllowLightOverride )
	{
		//	Normalize time:
		//	convert	0=midnight	.. (23*60)+59=midnight
		//	to		0=day		.. 12*60=night
		if ( localtime < 12*60 )
			localtime = 12*60 - localtime;
		else
			localtime -= 12*60;

		//	0...	y	...lightnight
		//	0...	x	...12*60
		int iTargLight = ((localtime * ( g_Cfg.m_iLightNight - g_Cfg.m_iLightDay ))/(12*60) + g_Cfg.m_iLightDay);

		return (uchar)std::clamp(iTargLight, LIGHT_BRIGHT, LIGHT_DARK);;
	}

	const int hour = ( localtime / ( 60)) % 24;
	const bool fNight = ( hour < 6 || hour > 12+8 );	// Is it night or day ?
	byte uiTargLight = (byte)std::min((int)UINT8_MAX, (fNight) ? g_Cfg.m_iLightNight : g_Cfg.m_iLightDay);	// Target light level.

	// Check for clouds...if it is cloudy, then we don't even need to check for the effects of the moons...
	// WEATHER_DRY and WEATHER_DEFAULT aren't 0 (WEATHER_RAIN is): check the cloudy types one by one.
	// A fixed amount, not a random one: the light is recalculated on every tick and it would flicker.
	const WEATHER_TYPE weather = GetWeather();
	if ( (weather == WEATHER_RAIN) || (weather == WEATHER_STORM) || (weather == WEATHER_SNOW) )
		uiTargLight += (fNight ? 2 : 4);	// rain, storm or snow: 2 light levels darker at night, 4 during the day
	else if ( weather == WEATHER_CLOUDY )
		uiTargLight += (fNight ? 1 : 2);	// just cloudy: 1 light level darker at night, 2 during the day

	if ( fNight )
	{
		// Factor in the effects of the moons

		// Trammel
		uint iTrammelPhase = CWorldGameTime::GetMoonPhase( false );
		// Check to see if Trammel is up here...
		if ( IsMoonVisible( iTrammelPhase, localtime ))
		{
			static constexpr byte sm_TrammelPhaseBrightness[] =
			{
				0, // New Moon
				TRAMMEL_FULL_BRIGHTNESS / 4,	// Crescent Moon
				TRAMMEL_FULL_BRIGHTNESS / 2, 	// Quarter Moon
				( TRAMMEL_FULL_BRIGHTNESS * 3) / 4, // Gibbous Moon
				TRAMMEL_FULL_BRIGHTNESS,		// Full Moon
				( TRAMMEL_FULL_BRIGHTNESS * 3) / 4, // Gibbous Moon
				TRAMMEL_FULL_BRIGHTNESS / 2, 	// Quarter Moon
				TRAMMEL_FULL_BRIGHTNESS / 4		// Crescent Moon
			};

			ASSERT( iTrammelPhase < ARRAY_COUNT(sm_TrammelPhaseBrightness));
			uiTargLight -= std::min(uiTargLight, sm_TrammelPhaseBrightness[iTrammelPhase]);
		}

		// Felucca
		uint iFeluccaPhase = CWorldGameTime::GetMoonPhase( true );
		if ( IsMoonVisible( iFeluccaPhase, localtime ))
		{
			static constexpr byte sm_FeluccaPhaseBrightness[] =
			{
				0, // New Moon
				FELUCCA_FULL_BRIGHTNESS / 4,	// Crescent Moon
				FELUCCA_FULL_BRIGHTNESS / 2, 	// Quarter Moon
				( FELUCCA_FULL_BRIGHTNESS * 3) / 4, // Gibbous Moon
				FELUCCA_FULL_BRIGHTNESS,		// Full Moon
				( FELUCCA_FULL_BRIGHTNESS * 3) / 4, // Gibbous Moon
				FELUCCA_FULL_BRIGHTNESS / 2, 	// Quarter Moon
				FELUCCA_FULL_BRIGHTNESS / 4		// Crescent Moon
			};

			ASSERT( iFeluccaPhase < ARRAY_COUNT(sm_FeluccaPhaseBrightness));
			uiTargLight -= std::min(uiTargLight, sm_FeluccaPhaseBrightness[iFeluccaPhase]);
		}
	}

	//if ( uiTargLight < LIGHT_BRIGHT /* 0 */)
	//	uiTargLight = LIGHT_BRIGHT;
	if ( uiTargLight > LIGHT_DARK )
		uiTargLight = LIGHT_DARK;

	if ( fQuickSet || m_Env.m_Light == uiTargLight )		// Initializing the sector
		return uiTargLight;

	// Gradual transition to global light level.
	if ( m_Env.m_Light > uiTargLight )
		return ((m_Env.m_Light > LIGHT_BRIGHT) ? (m_Env.m_Light - 1) : m_Env.m_Light);
	else
		return ((m_Env.m_Light < UINT8_MAX) ? (m_Env.m_Light + 1) : m_Env.m_Light);
}

void CSector::SetLightNow( bool fFlash )
{
	ADDTOCALLSTACK("CSector::SetLightNow");
	// Set the light level for all the CClients here.

	for (CSObjContRec* pObjRec : m_Chars_Active)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		if ( pChar->IsStatFlag( STATF_DEAD | STATF_NIGHTSIGHT ))
			continue;

		if ( pChar->m_pPlayer && pChar->IsClientActive())
		{
			CClient * pClient = pChar->GetClientActive();
			ASSERT(pClient);

			if ( fFlash )	// This does not seem to work predicably ! too fast?
			{
				byte bPrvLight = pChar->m_pPlayer->m_LocalLight;
				pChar->m_pPlayer->m_LocalLight = LIGHT_BRIGHT;	// full bright.
				pClient->addLight();
				pChar->m_pPlayer->m_LocalLight = bPrvLight;	// back to previous.
			}
			pClient->addLight();
		}

		// don't fire trigger when server is loading or light is flashing
		if (( ! g_Serv.IsLoadingGeneric() && fFlash == false ) && ( IsTrigUsed(TRIGGER_ENVIRONCHANGE) ))
		{
            pChar->OnTrigger( CTRIG_EnvironChange, CScriptParserBufs::GetCScriptTriggerArgsPtr(), pChar );
		}
	}
}

void CSector::SetLight( int light )
{
	ADDTOCALLSTACK("CSector::SetLight");
	// GM set light level command
	// light =LIGHT_BRIGHT, LIGHT_DARK=dark

	if ( light < LIGHT_BRIGHT || light > LIGHT_DARK )
	{
		m_Env.m_Light &= ~LIGHT_OVERRIDE;
		m_Env.m_Light = (byte) GetLightCalc( true );
	}
	else
		m_Env.m_Light = (byte) ( light | LIGHT_OVERRIDE );

	SetLightNow(false);
}

void CSector::SetDefaultWeatherChance()
{
	ADDTOCALLSTACK("CSector::SetDefaultWeatherChance");
    const CSectorList& pSectors = CSectorList::Get();
    const MapSectorsData& sd = pSectors.GetMapSectorDataUnchecked(m_BasePointSectUnits.m_map);
    byte iPercent = (byte)(IMulDiv( m_BasePointSectUnits.m_y, 100, sd.iSectorRows ));	// 100 = south
	if ( iPercent < 50 )
	{
		// Anywhere north of the Britain Moongate is a good candidate for snow
		m_ColdChance = 1 + ( 49 - iPercent ) * 2;
		m_RainChance = 15;
	}
	else
	{
		// warmer down south
		m_ColdChance = 1;
		// rain more likely down south.
		m_RainChance = 15 + ( iPercent - 50 ) / 10;
	}
}

WEATHER_TYPE CSector::GetWeatherCalc() const
{
	ADDTOCALLSTACK("CSector::GetWeatherCalc");

	// There is no weather in dungeons (or when the Sphere.ini setting prevents weather)
	if ( IsInDungeon() || g_Cfg.m_fNoWeather )
		return( WEATHER_DRY );

	// Rain chance also controls the chance of snow. If it isn't possible to rain then it cannot snow either
	int iPercentRoll = g_Rand.GetValFast( 100 );
	if ( iPercentRoll < GetRainChance() )
	{
		// It is precipitating... but is it rain or snow?
		if ( GetColdChance() && g_Rand.GetValFast(100) <= GetColdChance()) // Should it actually snow here?
			return WEATHER_SNOW;
		return WEATHER_RAIN;
	}
	// It is not precipitating, but is it cloudy or dry?
	if ( ( iPercentRoll / 2) < GetRainChance() )
		return WEATHER_CLOUDY;
	return( WEATHER_DRY );
}

void CSector::SetWeather( WEATHER_TYPE w )
{
	ADDTOCALLSTACK("CSector::SetWeather");
	// Set the immediate weather type.
	// 0=dry, 1=rain or 2=snow.

	if ( w == m_Env.m_Weather )
		return;

	m_Env.m_Weather = w;

	// The clouds change the light level too
	const byte bLightPrv = m_Env.m_Light;
	m_Env.m_Light = GetLightCalc( false );
	const bool fLightChange = (m_Env.m_Light != bLightPrv);

	for (CSObjContRec* pObjRec : m_Chars_Active)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		if ( pChar->IsClientActive())
		{
			pChar->GetClientActive()->addWeather( w );
			if ( fLightChange && !pChar->IsStatFlag( STATF_DEAD | STATF_NIGHTSIGHT ))
				pChar->GetClientActive()->addLight();
		}

		if ( IsTrigUsed(TRIGGER_ENVIRONCHANGE) )
            pChar->OnTrigger( CTRIG_EnvironChange, CScriptParserBufs::GetCScriptTriggerArgsPtr(), pChar );
	}
}

void CSector::SetSeason( SEASON_TYPE season )
{
	ADDTOCALLSTACK("CSector::SetSeason");
	// Set the season type.

	if ( season == m_Env.m_Season )
		return;

	m_Env.m_Season = season;

	for (CSObjContRec* pObjRec : m_Chars_Active)
	{
		CChar* pChar = static_cast<CChar*>(pObjRec);
		if ( pChar->IsClientActive() )
			pChar->GetClientActive()->addSeason(season);

		if ( IsTrigUsed(TRIGGER_ENVIRONCHANGE) )
            pChar->OnTrigger(CTRIG_EnvironChange, CScriptParserBufs::GetCScriptTriggerArgsPtr(), pChar);
	}
}

void CSector::SetWeatherChance( bool fRain, int iChance )
{
	ADDTOCALLSTACK("CSector::SetWeatherChance");
	// Set via the client.
	// Transfer from snow to rain does not work ! must be DRY first.

	if ( iChance > 100 )
		iChance = 100;
	if ( iChance < 0 )
	{
		// just set back to defaults.
		SetDefaultWeatherChance();
	}
	else if ( fRain )
	{
		m_RainChance = (uchar)(iChance | LIGHT_OVERRIDE);
	}
	else
	{
		m_ColdChance = (uchar)(iChance | LIGHT_OVERRIDE);
	}

	// Recalc the weather immediatly.
	SetWeather( GetWeatherCalc());
}

bool CSector::IsInDungeon() const
{
    ADDTOCALLSTACK("CSector::IsInDungeon");
    // What part of the maps are filled with dungeons.
    // Used for light / weather calcs.
    CRegion *pRegion = GetRegion(GetBasePointMapUnits(), REGION_TYPE_AREA);

    return ( pRegion && pRegion->IsFlag(REGION_FLAG_UNDERGROUND) );
}


void CSector::OnHearItem( CChar * pChar, lpctstr pszText )
{
	ADDTOCALLSTACK("CSector::OnHearItem");
	// report to any of the items that something was said.

	ASSERT(m_ListenItems);

	for (CSObjContRec* pObjRec : m_Items.GetIterationSafeContReverse())
	{
		CItem* pItem = static_cast<CItem*>(pObjRec);
        if (!pItem->CanHear())
            continue;

		pItem->OnHear( pszText, pChar );
	}
}

void CSector::MoveItemToSector( CItem * pItem )
{
	ADDTOCALLSTACK("CSector::MoveItemToSector");
    // Remove from previous list and put in new.
    // May just be setting a timer. SetTimeout or MoveTo()
	ASSERT( pItem );

    // Already here?
    if (IsItemInSector(pItem))
        return;

    m_Items.AddItemToSector(pItem);

    // TODO: might it be redundant to check every time if the sector can/should sleep or not (via CanSleep)?
    if (_IsSleeping())
    {
        if (_CanSleep(true))
        {
            if (!pItem->_CanTick(true))
                pItem->GoSleep();
            else
            {
                // The item should tick even if the sector shouldn't (_CanTick true parameter).
                if (pItem->IsSleeping())
                    pItem->GoAwake();
            }
        }
        else
        {
            _GoAwake();
            if (pItem->IsSleeping())
                pItem->GoAwake();
        }
    }
    else
    {
        if (pItem->IsSleeping())
            pItem->GoAwake();
    }
}

void CSector::CheckSaveParity(CChar* pChar)
{
    ADDTOCALLSTACK("CSector::CheckSaveParity");
    // pChar is not yet in any char list of this sector.
    if ((pChar->IsStatFlag( STATF_SAVEPARITY ) != m_fSaveParity) && g_World.IsSaving())
    {
        // Write the sector out now, before the char is added.
        if (m_fSaveParity != g_World.m_fSaveParity)
        {
            r_Write();
            return;
        }

        // The sector has already been saved: save the char.
        if (pChar->m_pPlayer)
        {
            pChar->r_WriteParity(g_World.m_FilePlayers);
        }
        else
        {
            pChar->r_WriteParity(g_World.m_FileWorld);
        }
    }
}

bool CSector::MoveCharToSector( CChar * pChar )
{
	ADDTOCALLSTACK("CSector::MoveCharToSector");
	// Move a CChar into this CSector.
    ASSERT(pChar);

	// Already here?
	if (IsCharActiveIn(pChar))
		return false;

	// Check my save parity vs. this sector's.
    CheckSaveParity(pChar);

    // Send new weather and light for this sector
    CClient *pClient = pChar->GetClientActive();
    if (pClient != nullptr)
    {
        pClient->addLight();
        // Provide the weather as an arg as we are not in the new location yet.
        pClient->addWeather(GetWeather());
        pClient->addSeason(GetSeason());
    }
    
	// Remove from previous spot.
	m_Chars_Active.AddCharActive(pChar);

    if (_IsSleeping())
    {
        if (pChar->GetClientActive() != nullptr)
        {
            // A client just entered.

            // Awake the sector and the chars inside (so, also pChar)
            _GoAwake();
            ASSERT(!pChar->IsSleeping());
        }
        else if (!pChar->_CanTick(true))
        {
            // An NPC entered, but the sector is sleeping

            // Then make the NPC sleep too.
            pChar->GoSleep();
        }
        else
        {
            // The char should tick even if the sector shouldn't (_CanTick true parameter).
            if (pChar->IsSleeping())
                pChar->GoAwake();
        }
    }
    else
    {
        if (pChar->IsSleeping())
        {
            pChar->GoAwake();
        }
    }

	return true;
}

bool CSector::_CanSleep(bool fCheckAdjacents) const
{
	ADDTOCALLSTACK_DEBUG("CSector::_CanSleep");
	if ( (g_Cfg._iSectorSleepDelay == 0) || IsFlagSet(SECF_NoSleep) )
		return false;	// never sleep
    if (m_Chars_Active.GetClientsNumber() > 0)
        return false;	// has at least one client, no sleep
	if ( IsFlagSet(SECF_InstaSleep) )
		return true;	// no active client inside, instant sleep

    if (fCheckAdjacents)
    {
        for (int i = 0; i < (int)DIR_QTY; ++i)// Check for adjacent's sectors sleeping allowance.
        {
            const CSector *pAdjacent = _GetAdjacentSector((DIR_TYPE)i);    // set this as the last sector to avoid this code in the adjacent one and return if it can sleep or not instead of searching its adjacents.
            /*
            * Only check if this sector exist and it's not the last checked (sectors in the edges of the map doesn't have adjacent on those directions)
            * && Only check if the sector isn't sleeping (IsSleeping()) and then check if CanSleep().
            */
            if (!pAdjacent)
            {
                continue;
            }
            if (!pAdjacent->_CanSleep(false))
            {
                return false;   // assume the base sector can't sleep.
            }
        }
    }

	//default behaviour;
	const int64 iTimeDiff = CWorldGameTime::GetCurrentTime().GetTimeRaw() - GetLastClientTime();
	return (iTimeDiff > g_Cfg._iSectorSleepDelay); // Sector Sleep timeout.
}

void CSector::SetSectorWakeStatus()
{
	ADDTOCALLSTACK("CSector::SetSectorWakeStatus");
	// Ships may enter a sector before it's riders ! ships need working timers to move !
	m_Chars_Active.SetTimeLastClient(CWorldGameTime::GetCurrentTime().GetTimeRaw());
    if (_IsSleeping())
    {
        _GoAwake();
    }
}

void CSector::Close(bool fClosingWorld)
{
	ADDTOCALLSTACK("CSector::Close");

	// Clear up all dynamic data for this sector.
	m_Items.ClearContainer(fClosingWorld);
	m_Chars_Active.ClearContainer(fClosingWorld);
	m_Chars_Disconnect.ClearContainer(fClosingWorld);

	// These are resource type things, loaded from scripts, not save files. Do not delete them.
	//m_Teleports.ClearFree();
	//m_RegionLinks.clear();
}

size_t CSector::Respawn(bool fRemove)
{
	ADDTOCALLSTACK("CSector::Respawn");
	// RESPAWN: the spawns in this sector generate what they are missing, up to their AMOUNT.
	// With fRemove (RESPAWN 1) they first remove what they generated, so it's all generated again
	//  (e.g. to apply the changes made to the scripts of chars and items), except what has TAG.NoRespawn.
	// (It used to resurrect the dead NPCs still in the world, from when story NPCs stayed dead
	//  waiting for it: today only bonded pets stay dead in the world.)
	// skip sectors in unsupported maps
    if ( !g_MapList.IsMapSupported(m_BasePointSectUnits.m_map) )
        return 0;

    size_t uiGenerated = 0;
    const auto items = m_Items.GetIterationSafeCont();
    for (CSObjContRec *pObjRec : items)
    {
        CItem *pItem = static_cast<CItem *>(pObjRec);
        if (pItem->IsDeleted())
            continue;
        // The spawn component of this item (GetSpawn() would return the spawn that generated it).
        CCSpawn *pSpawn = static_cast<CCSpawn *>(pItem->GetComponent(COMP_SPAWN));
        if (pSpawn)
            uiGenerated += pSpawn->Regenerate(fRemove);
    }
    return uiGenerated;
}

void CSector::Restock()
{
    ADDTOCALLSTACK("CSector::Restock");
    // Restock now all the vendors in the Sector: their stock is emptied and filled again
    //  (as when their restock time expires), unless they or their region have TAG.NoRestock.
    // The spawns are refilled by RESPAWN.

    for (const auto charsActive = m_Chars_Active.GetIterationSafeCont();
        CSObjContRec *pObjRec : charsActive)
    {
		CChar* pChar = static_cast<CChar*>(pObjRec);
        if (pChar->m_pNPC && pChar->NPC_IsVendor())
        {
            // NPC_Vendor_Restock(true) (RESTOCK on the vendor) ignores TAG.NoRestock, which is respected here:
            //  expire the restock time instead.
            pChar->m_pNPC->m_timeRestock = 0;
            pChar->NPC_Vendor_Restock();
        }
    }
}

bool CSector::_IsDeleted() const
{
	return false;   // Sectors should never be deleted in runtime.
}

bool CSector::IsDeleted() const
{
	return false;   // Sectors should never be deleted in runtime.
}

bool CSector::_OnTick()
{
	ADDTOCALLSTACK("CSector::_OnTick");
	/*Ticking sectors from CWorld
    * Timer is automatically updated at the end with a 30 seconds default delay
    * Any return before it will threat this CSector as Sleep and will make it
    * not tick again until a new player enters (WARNING: even if there are
    * players already inside).
    */

	//	do not tick sectors on maps not supported by server
    if ( !g_MapList.IsMapSupported(m_BasePointSectUnits.m_map) )
		return true;

    EXC_TRY("_OnTick");

	const ProfileTask sectorsTask(PROFILE_SECTORS);

    EXC_SET_BLOCK("light change");
	// Check for light change before putting the sector to sleep, since in other case the
	// world light levels will be shitty
	bool fEnvironChange = false;
	bool fLightChange = false;

	// check for local light level change ?
	byte bLightPrv = m_Env.m_Light;
	m_Env.m_Light = GetLightCalc( false );
	if ( m_Env.m_Light != bLightPrv )
	{
		fEnvironChange = true;
		fLightChange = true;
	}

	EXC_SET_BLOCK("sector sleeping?");
	// Put the sector to sleep if no clients been here in a while.
    const bool fCanSleep = _CanSleep(true);
	if (fCanSleep)
	{
        if (!_IsSleeping())
        {
            _GoSleep();
        }
		return true;
	}


	EXC_SET_BLOCK("sound effects");
	// random weather noises and effects.
	SOUND_TYPE sound = 0;
	bool fWeatherChange = false;
	int iRegionPeriodic = 0;

	WEATHER_TYPE weatherprv = m_Env.m_Weather;
	if ( ! g_Rand.GetValFast( 30 ))	// change less often
	{
		m_Env.m_Weather = GetWeatherCalc();
		if ( weatherprv != m_Env.m_Weather )
		{
			fWeatherChange = true;
			fEnvironChange = true;

			// The light was calculated above with the previous weather
			const byte bLightWeatherPrv = m_Env.m_Light;
			m_Env.m_Light = GetLightCalc( false );
			if ( m_Env.m_Light != bLightWeatherPrv )
				fLightChange = true;
		}
	}

	// Random area noises. Only do if clients about.
	if ( GetClientsNumber() > 0 )
	{
		iRegionPeriodic = 2;

		static constexpr SOUND_TYPE sm_SfxRain[] = { 0x10, 0x11 };
		static constexpr SOUND_TYPE sm_SfxWind[] = { 0x14, 0x15, 0x16 };
		static constexpr SOUND_TYPE sm_SfxThunder[] = { 0x28, 0x29 , 0x206 };

		// Lightning ?	// wind, rain,
		switch ( GetWeather() )
		{
			case WEATHER_CLOUDY:
				break;

			case WEATHER_SNOW:
				if ( ! g_Rand.GetValFast(5) )
					sound = sm_SfxWind[ g_Rand.GetValFast( ARRAY_COUNT( sm_SfxWind )) ];
				break;

			case WEATHER_RAIN:
				{
					int iVal = g_Rand.GetValFast(30);
					if ( iVal < 5 )
					{
						// Mess up the light levels for a sec..
						LightFlash();
						sound = sm_SfxThunder[ g_Rand.GetValFast( ARRAY_COUNT( sm_SfxThunder )) ];
					}
					else if ( iVal < 10 )
						sound = sm_SfxRain[ g_Rand.GetValFast( ARRAY_COUNT( sm_SfxRain )) ];
					else if ( iVal < 15 )
						sound = sm_SfxWind[ g_Rand.GetValFast( ARRAY_COUNT( sm_SfxWind )) ];
				}
				break;

			default:
				break;
		}
	}

    // Check environ changes and inform clients of it.
	const ProfileTask charactersTask(PROFILE_CHARS);

	size_t i = m_Chars_Active.GetContentCount();
	while (i > 0)
	{
		ASSERT(i <= m_Chars_Active.GetContentCount());
		CChar* pChar = static_cast<CChar*>(m_Chars_Active.GetContentIndex(--i));
		EXC_TRYSUB("TickChar");

        ASSERT(pChar);

		if (fEnvironChange && ( IsTrigUsed(TRIGGER_ENVIRONCHANGE) ))
            pChar->OnTrigger(CTRIG_EnvironChange, CScriptParserBufs::GetCScriptTriggerArgsPtr(), pChar);

		if ( pChar->IsClientActive())
		{
			CClient * pClient = pChar->GetClientActive();
			ASSERT( pClient );
			if ( sound )
				pClient->addSound(sound, pChar);

			if ( fLightChange && ! pChar->IsStatFlag( STATF_DEAD | STATF_NIGHTSIGHT ))
				pClient->addLight();

			if ( fWeatherChange )
				pClient->addWeather(GetWeather());

			if ( iRegionPeriodic && pChar->m_pArea )
			{
				// On a ship the char's area is the ship's own region, which has no events: fire the periodic
				//  triggers (ambient sounds) on the sea/land region under it.
				CRegionWorld* pAreaPeriodic = pChar->m_pArea;
				if ( pAreaPeriodic->IsFlag(REGION_FLAG_SHIP) )
				{
					CRegionWorld* pAreaUnder = dynamic_cast<CRegionWorld*>(pChar->GetTopPoint().GetRegion(REGION_TYPE_AREA));
					if ( pAreaUnder )
						pAreaPeriodic = pAreaUnder;
				}
				if ( ( iRegionPeriodic == 2 ) && IsTrigUsed(TRIGGER_REGPERIODIC))
				{
					pAreaPeriodic->OnRegionTrigger( pChar, RTRIG_REGPERIODIC );
					--iRegionPeriodic;
				}
				if ( IsTrigUsed(TRIGGER_CLIPERIODIC) )
					pAreaPeriodic->OnRegionTrigger( pChar, RTRIG_CLIPERIODIC );
			}
		}

		EXC_CATCHSUB("Sector");

		EXC_DEBUGSUB_START;
        CPointMap const& pt = m_BasePointSectUnits;
		g_Log.EventDebug("#0 char 0%x '%s'\n", (dword)(pChar->GetUID()), pChar->GetName());
		g_Log.EventDebug("#0 sector #%d [%d,%d,%d,%d]\n", GetIndex(),  pt.m_x, pt.m_y, pt.m_z, pt.m_map);
        // TODO: add rect cords?
		EXC_DEBUGSUB_END;
	}

	EXC_CATCH;

    _SetTimeout(SECTOR_TICKING_PERIOD);  // Sector is Awake, make it tick after 30 seconds.

	EXC_DEBUG_START;
    CPointMap const& pt = m_BasePointSectUnits;
	g_Log.EventError("#4 sector #%d [%hd,%hd,%hhd,%hhu]\n", GetIndex(), pt.m_x, pt.m_y, pt.m_z, pt.m_map);
    // TODO: add rect coords?
	EXC_DEBUG_END;
    return true;
}

SEASON_TYPE CSector::GetSeason() const
{
	return m_Env.m_Season;
}

// Weather
WEATHER_TYPE CSector::GetWeather() const	// current weather.
{
	return m_Env.m_Weather;
}

bool CSector::IsRainOverriden() const
{
	return (( m_RainChance & LIGHT_OVERRIDE ) ? true : false );
}

byte CSector::GetRainChance() const
{
	return ( m_RainChance &~ LIGHT_OVERRIDE );
}

bool CSector::IsColdOverriden() const
{
	return (( m_ColdChance & LIGHT_OVERRIDE ) ? true : false );
}

byte CSector::GetColdChance() const
{
	return ( m_ColdChance &~ LIGHT_OVERRIDE );
}

// Light
bool CSector::IsLightOverriden() const
{
	return (( m_Env.m_Light & LIGHT_OVERRIDE ) ? true : false );
}

byte CSector::GetLight() const
{
	return ( m_Env.m_Light &~ LIGHT_OVERRIDE );
}

bool CSector::IsDark() const
{
	return ( GetLight() > 6 );
}

bool CSector::IsNight() const
{
    const int iMinutes = GetLocalTime();
	return ((iMinutes < 7*60) || (iMinutes > (9+12)*60) );
}

void CSector::LightFlash()
{
	SetLightNow( true );
}

size_t CSector::GetItemComplexity() const
{
	return m_Items.GetContentCount();
}

bool CSector::CheckItemComplexity() const noexcept
{
	const size_t uiCount = GetItemComplexity();
	if (uiCount > g_Cfg.m_iMaxSectorComplexity)
    {
        g_Log.Event(LOGL_WARN, "%" PRIuSIZE_T " items at %s. Sector too complex!\n", uiCount, GetBasePointMapUnits().WriteUsed());
        return true;
    }
    return false;
}

bool CSector::IsItemInSector( const CItem * pItem ) const
{
	return (pItem->GetParent() == &m_Items);
}

void CSector::AddListenItem()
{
	++m_ListenItems;
}

void CSector::RemoveListenItem()
{
	--m_ListenItems;
}

bool CSector::HasListenItems() const
{
	return (m_ListenItems ? true : false);
}

bool CSector::IsCharActiveIn( const CChar * pChar ) //const
{
	// assume the char is active (not disconnected)
	return ( pChar->GetParent() == &m_Chars_Active );
}

bool CSector::IsCharDisconnectedIn( const CChar * pChar ) //const
{
	// assume the char is active (not disconnected)
	return ( pChar->GetParent() == &m_Chars_Disconnect );
}

size_t CSector::GetCharComplexity() const
{
	return m_Chars_Active.GetContentCount();
}

bool CSector::CheckCharComplexity() const noexcept
{
	const size_t uiCount = GetCharComplexity();
	if (uiCount > g_Cfg.m_iMaxCharComplexity)
    {
        g_Log.Event(LOGL_WARN, "%" PRIuSIZE_T " chars at %s. Sector too complex!\n", uiCount, GetBasePointMapUnits().WriteUsed());
        return true;
    }
    return false;
}

size_t CSector::GetInactiveChars() const
{
	return m_Chars_Disconnect.GetContentCount();
}

size_t CSector::GetClientsNumber() const
{
	return m_Chars_Active.GetClientsNumber();
}

int64 CSector::GetLastClientTime() const
{
	return m_Chars_Active.GetTimeLastClient() ;
}

