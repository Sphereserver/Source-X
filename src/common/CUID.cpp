#include "../game/chars/CChar.h"
#include "../game/items/CItem.h"
#include "../game/CWorld.h"
#include "CUID.h"


CObjBase * CUID::ObjFindFromUID(dword dwPrivateUID, bool fInvalidateBeingDeleted) noexcept    // static
{
    if ( IsResource(dwPrivateUID) || !IsValidUID(dwPrivateUID) )
        return nullptr;

	CObjBase *pObj = g_World.FindUID(dwPrivateUID & UID_O_INDEX_MASK);

	if (fInvalidateBeingDeleted && (!pObj || pObj->_IsBeingDeleted()))
		return nullptr;
	return pObj;
}

CObjBase * CUID::ObjFindFromScriptUID(dword dwPrivateUID) noexcept    // static
{
    // The world looks up only the index (UID_O_INDEX_MASK), so a UID saved by a script (in a tag, a list, a local...)
    //  of an object that has been deleted can return another object that later took the same index.
    // If that object is of another kind (an item in place of a char or vice versa) it isn't the one the script means:
    //  return nullptr, so ISVALID is 0 and a property of the wrong kind (e.g. FLAGS of a char on an item) doesn't
    //  raise "Can't resolve".
    CObjBase *pObj = ObjFindFromUID(dwPrivateUID);
    if (pObj && ((pObj->GetUID().GetPrivateUID() & UID_F_ITEM) != (dwPrivateUID & UID_F_ITEM)))
        return nullptr;
    return pObj;
}

CItem * CUID::ItemFindFromUID(dword dwPrivateUID, bool fInvalidateBeingDeleted) noexcept     // static
{
    // Does item still exist or has it been deleted?
    // IsItem() may be faster ?
    return dynamic_cast<CItem *>(ObjFindFromUID(dwPrivateUID, fInvalidateBeingDeleted));
}
CChar * CUID::CharFindFromUID(dword dwPrivateUID, bool fInvalidateBeingDeleted) noexcept    // static
{
    // Does character still exists?
    return dynamic_cast<CChar *>(ObjFindFromUID(dwPrivateUID, fInvalidateBeingDeleted));
}


bool CUID::IsValidUID(dword dwPrivateUID) noexcept // static
{
	return ( dwPrivateUID && ( dwPrivateUID & UID_O_INDEX_MASK ) != UID_O_INDEX_MASK );
}

bool CUID::IsResource(dword dwPrivateUID) noexcept  // static
{
    return (dwPrivateUID & UID_F_RESOURCE);
}

bool CUID::IsValidResource(dword dwPrivateUID) noexcept  // static
{
    return (IsResource(dwPrivateUID) && IsValidUID(dwPrivateUID));
}

bool CUID::IsItem(dword dwPrivateUID) noexcept 	// static
{
	// It's NOT a resource, and it's an item
	// might be static in client ?
	return ((dwPrivateUID & (UID_F_RESOURCE | UID_F_ITEM)) == UID_F_ITEM);
}

bool CUID::IsChar(dword dwPrivateUID) noexcept // static
{
	// It's NOT a resource, and it's not an item
	if ( ( dwPrivateUID & (UID_F_RESOURCE|UID_F_ITEM)) == 0 )
		return IsValidUID(dwPrivateUID);
	return false;
}


bool CUID::IsItemEquipped() const noexcept
{
	if ( (m_dwInternalVal & (UID_F_RESOURCE|UID_F_ITEM|UID_O_DISCONNECT)) == (UID_F_ITEM|UID_O_EQUIPPED))
		return IsValidUID();
	return false;
}

bool CUID::IsItemInContainer() const noexcept
{
	if ( ( m_dwInternalVal & (UID_F_RESOURCE|UID_F_ITEM|UID_O_DISCONNECT)) == (UID_F_ITEM|UID_O_CONTAINED) )
		return IsValidUID();
	return false;
}

void CUID::SetObjContainerFlags( dword dwFlags ) noexcept
{
	m_dwInternalVal = (m_dwInternalVal & (UID_O_INDEX_MASK|UID_F_ITEM)) | dwFlags;
}

void CUID::RemoveObjFlags( dword dwFlags ) noexcept
{
    m_dwInternalVal &= ~dwFlags;
}

dword CUID::GetObjUID() const noexcept
{
	return ( m_dwInternalVal & (UID_O_INDEX_MASK|UID_F_ITEM) );
}

void CUID::SetObjUID( dword dwVal ) noexcept
{
	// can be set to -1 by the client.
	m_dwInternalVal = ( dwVal & (UID_O_INDEX_MASK|UID_F_ITEM) ) | UID_O_DISCONNECT;
}
