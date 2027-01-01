#include <doctest/doctest.h>
#include "../../src/game/CServerConfig.h"
#include "../../src/game/clients/CAccount.h"
#include "../../src/game/chars/CChar.h"
#include "../../src/game/chars/CCharBase.h"
#include "../../src/game/uo_files/uofiles_enums_creid.h"

namespace
{
    CREID_TYPE GetTestCharDef()
    {
        const CResourceID rid(RES_CHARDEF, CREID_MAN);
        if (g_Cfg.m_ResHash.FindKey(rid) == sl::scont_bad_index())
            g_Cfg.m_ResHash.AddSortKey(rid, new CCharBase(CREID_MAN));
        return CREID_MAN;
    }

    struct TestChar : public CChar
    {
        TestChar() : CTimedObject(PROFILE_CHARS), CChar(GetTestCharDef())
        {
        }
    };

    struct TestAccount
    {
        CAccount* pAccount = g_Accounts.Account_FindCreate("unit_test_dead_visibility", true);

        ~TestAccount()
        {
            if ( pAccount && g_Accounts.Account_Delete(pAccount) )
                delete pAccount;
        }
    };

    struct DeadCannotSeeLivingScope
    {
        const int previousValue = g_Cfg.m_fDeadCannotSeeLiving;

        ~DeadCannotSeeLivingScope()
        {
            g_Cfg.m_fDeadCannotSeeLiving = previousValue;
        }
    };
}

TEST_CASE("CChar::CanSeeAsDead applies DeadCannotSeeLiving modes")
{
    TestAccount account;
    REQUIRE(account.pAccount);
    TestChar observer;
    TestChar npcTarget;
    TestChar playerTarget;
    REQUIRE(npcTarget.SetNPCBrain(NPCBRAIN_ANIMAL));
    REQUIRE(playerTarget.SetPlayerAccount(account.pAccount));
    observer.StatFlag_Set(STATF_DEAD);
    const DeadCannotSeeLivingScope restoreSetting;

    g_Cfg.m_fDeadCannotSeeLiving = 0;
    CHECK(observer.CanSeeAsDead(&npcTarget));
    CHECK(observer.CanSeeAsDead(&playerTarget));

    g_Cfg.m_fDeadCannotSeeLiving = 1;
    CHECK_FALSE(observer.CanSeeAsDead(&npcTarget));
    CHECK(observer.CanSeeAsDead(&playerTarget));

    g_Cfg.m_fDeadCannotSeeLiving = 2;
    CHECK_FALSE(observer.CanSeeAsDead(&npcTarget));
    CHECK_FALSE(observer.CanSeeAsDead(&playerTarget));

    REQUIRE(observer.SetPlayerAccount(account.pAccount));
    account.pAccount->SetPrivFlags(PRIV_GM);
    CHECK(observer.CanSeeAsDead(&npcTarget));
    CHECK(observer.CanSeeAsDead(&playerTarget));
    account.pAccount->ClearPrivFlags(PRIV_GM);

    npcTarget.StatFlag_Set(STATF_DEAD);
    CHECK(observer.CanSeeAsDead(&npcTarget));

    npcTarget.StatFlag_Clear(STATF_DEAD);
    REQUIRE(npcTarget.SetNPCBrain(NPCBRAIN_HEALER));
    CHECK(observer.CanSeeAsDead(&npcTarget));
}
