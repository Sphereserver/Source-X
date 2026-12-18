/**
* @file CResourceScript.h
*
*/

#ifndef _INC_CRESOURCESCRIPT_H
#define _INC_CRESOURCESCRIPT_H

#include "../sphere_library/CSTime.h"
#include "../CScript.h"


class CResourceScript : public CScript
{
    // A script file containing resource, speech, motives or events handlers.
    // NOTE: we should check periodically if this file has been altered externally ?

private:
    int		m_iOpenCount;		    // How many CResourceLock(s) have this open ?

    // Last time it was closed. What did the file params look like ?
    dword m_dwSize;			// Compare to see if this has changed.
    CSTime m_dateChange;	// real world time/date of last change.

private:
    void _Init()
    {
        m_iOpenCount = 0;
        m_dwSize = UINT32_MAX;			// Compare to see if this has changed.
    }

public:
    static const char *m_sClassName;
    explicit CResourceScript(lpctstr pszFileName);
    CResourceScript();
    virtual ~CResourceScript() = default;

private:    bool _CheckForChange();
public:     bool CheckForChange();

public:
    CResourceScript(const CResourceScript& copy) = delete;
    CResourceScript& operator=(const CResourceScript& other) = delete;

    bool IsFirstCheck() const noexcept;
    bool ReSync();      // Returns true if the file was read again.
    void SetMovedPath(lpctstr ptcFilePath);     // The file is now in another folder: the next ReSync reads it from there.
    virtual bool Open( lpctstr pszFilename = nullptr, uint wFlags = OF_READ ) override;
    virtual void Close() override;
    virtual void CloseForce() override;
};


#endif // _INC_CRESOURCESCRIPT_H
