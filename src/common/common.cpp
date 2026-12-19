
// contains also some methods/functions declared in os_windows.h and os_unix.h

extern "C"
{
    // Put this here as just the starting offset. Needed by Windows crash dump.
    void globalstartsymbol() {}
}

#ifndef _WIN32

	#ifdef _BSD
        #include "common.h"
        #include <cstring>
		#include <time.h>
		#include <sys/types.h>
		int getTimezone() noexcept
		{
			tm tp;
			memset(&tp, 0x00, sizeof(tp));
			mktime(&tp);
			return (int)tp.tm_gmtoff;
		}
	#endif // _BSD

#else // _WIN32
    #include "common.h"
    #include <cstring>

    // NTSTATUS >= 0 means success.
    typedef LONG (WINAPI *RtlGetVersion_t)(RTL_OSVERSIONINFOW *);

    static OSVERSIONINFO Sphere_QueryOsVersion() noexcept
    {
        OSVERSIONINFO info{};
        info.dwOSVersionInfoSize = sizeof(info);

        // Always loaded, no need to free.
        const HMODULE hNtDll = GetModuleHandleA("ntdll.dll");
        const FARPROC proc = (hNtDll != nullptr) ? GetProcAddress(hNtDll, "RtlGetVersion") : nullptr;

        // Shouldn't happen on Windows 7+, but never fail hard.
        if (proc == nullptr)
        {
            return info;
        }

        RtlGetVersion_t pRtlGetVersion = nullptr;
        static_assert(sizeof(pRtlGetVersion) == sizeof(proc));
        // Avoids a function-pointer cast warning.
        memcpy(&pRtlGetVersion, &proc, sizeof(proc));

        RTL_OSVERSIONINFOW rtl{};
        rtl.dwOSVersionInfoSize = sizeof(rtl);
        if (pRtlGetVersion(&rtl) < 0) {
            return info;
        }

        info.dwMajorVersion = rtl.dwMajorVersion;
        info.dwMinorVersion = rtl.dwMinorVersion;
        info.dwBuildNumber = rtl.dwBuildNumber;
        info.dwPlatformId = rtl.dwPlatformId;

    #ifdef UNICODE
        memcpy(info.szCSDVersion, rtl.szCSDVersion, sizeof(info.szCSDVersion));
    #else
        WideCharToMultiByte(CP_ACP, 0, rtl.szCSDVersion, -1, info.szCSDVersion, sizeof(info.szCSDVersion), nullptr, nullptr);
    #endif
        return info;
    }

    const OSVERSIONINFO * Sphere_GetOSInfo() noexcept
    {
        // Thread-safe init since C++11.
        static const OSVERSIONINFO g_osInfo = Sphere_QueryOsVersion();
        return &g_osInfo;
    }
#endif // !_WIN32

void reserved_stdout_log(lpctstr ptcFormat, ...) noexcept // SPHERE_PRINTFARGS(1,2);
{
    va_list vargs;
    va_start(vargs, ptcFormat);
    vfprintf(stdout, ptcFormat, vargs);
    va_end(vargs);

    fflush(stdout);
}

void reserved_stderr_log(lpctstr ptcFormat, ...) noexcept // SPHERE_PRINTFARGS(1,2);
{
    va_list vargs;
    va_start(vargs, ptcFormat);
    vfprintf(stderr, ptcFormat, vargs);
    va_end(vargs);

    fflush(stderr);
}
