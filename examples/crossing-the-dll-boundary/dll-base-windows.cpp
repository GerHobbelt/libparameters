
// showcase using libparameters in a DLL+EXE environment, i.e. where some parameters are defined both
// in the DLL and EXE & all these parameters are used and reported on in the EXE.

#include <parameters/parameters.h>

#include <windows.h>

#if 01

extern "C" void log_dbg_set_anti_crash_for_MSWin(int state);

extern "C"
BOOL WINAPI DllMain (
	HINSTANCE const instance,  // handle to DLL module
	DWORD     const reason,    // reason for calling function
	LPVOID    const reserved)  // reserved
{
	// Perform actions based on the reason for calling.
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		// Initialize once for each new process.
		// Return FALSE to fail DLL load.
		log_dbg_set_anti_crash_for_MSWin(TRUE);
		break;

	case DLL_THREAD_ATTACH:
		// Do thread-specific initialization.
		log_dbg_set_anti_crash_for_MSWin(TRUE);
		break;

	case DLL_THREAD_DETACH:
		// Do thread-specific cleanup.
#if 01
		log_dbg_set_anti_crash_for_MSWin(FALSE);
#endif
		break;

	case DLL_PROCESS_DETACH:
		// Perform any necessary cleanup.
#if 01
		log_dbg_set_anti_crash_for_MSWin(FALSE);
#endif
		break;
	}
	return TRUE;  // Successful DLL_PROCESS_ATTACH.
}

#endif
