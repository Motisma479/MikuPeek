#include "App.hpp"

#if defined(_MSC_VER) //&& defined(_DEBUG)
#include <crtdbg.h>
#endif

#ifdef _WIN32
#include <Windows.h>
#endif 

int main(int argc, char** argv)
{
#if defined(_MSC_VER)// && defined(_DEBUG)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	// this row is used to stop at new/malloc N 284
	//_CrtSetBreakAlloc(284);
#endif

#ifdef _WIN32
		SetConsoleOutputCP(CP_UTF8);
		SetConsoleCP(CP_UTF8);
#endif

	App app;
	app.ParseArgs(argc, argv);
	app.Launch();
	
	return 0;
}