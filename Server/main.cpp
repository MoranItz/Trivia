#pragma comment (lib, "ws2_32.lib")
#include "TriviaServer.h"
#include "SqliteDatabase.h"
#include <iostream>

// In a lot of places in the code we pass to function constant reference (const Bla&)
// to an object and not the object itself,

int main()
{
	try
	{

		// NOTICE at the end of this block the WSA will be closed
		IDataBase* db = new SqliteDatabase();
		TriviaServer md_server(db);
		md_server.run();
	}
	catch (const std::exception& e)
	{
		std::cout << "Exception was thrown in function: " << e.what() << std::endl;
	}
	catch (...)
	{
		std::cout << "Unknown exception in main !" << std::endl;
	}
}
