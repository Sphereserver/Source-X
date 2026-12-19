/**
* @file CItemCorpse.h
*
*/

#ifndef _INC_CITEMCORPSE_H
#define _INC_CITEMCORPSE_H

#include "CItemContainer.h"


class CChar;

class CItemCorpse : public CItemContainer
{
	// IT_CORPSE
	// A corpse is a special type of item.
public:
	static const char *m_sClassName;
	CItemCorpse( ITEMID_TYPE id, CItemBase * pItemDef );
    virtual ~CItemCorpse() override = default;

    CItemCorpse(const CItemCorpse& copy) = delete;
    CItemCorpse& operator=(const CItemCorpse& other) = delete;

public:
	bool IsCorpseResurrectable(CChar* pCharHealer, CChar* pCharGhost) const;
	CChar * IsCorpseSleeping() const;
    virtual int GetWeight(word amount = 0) const override;

    /**
     * Calculates the number of items shown for the corpse container.
     *
     * @return The number of items in the corpse container without hair and facial hair.
     */
    virtual size_t GetContentCountShown() const noexcept override;
};


#endif // _INC_CITEMCORPSE_H
