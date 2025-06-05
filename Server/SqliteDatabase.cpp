#include "SqliteDatabase.h"
#include <io.h>
#include <list>

bool SqliteDatabase::open()
{
	int file_exist = _access(DB_NAME, 0);
	int res = sqlite3_open(DB_NAME, &m_db);
	if (res != SQLITE_OK) {
		m_db = nullptr;
		throw std::exception("Failed to open DB");
		return false;
	}
}

bool SqliteDatabase::close()
{
	if (m_db) {
		sqlite3_close(m_db);
		m_db = nullptr;
		return true;
	}
	else
	{
		throw std::exception("DB is not open");
	}
}

int callbackUsers(void* data, int argc, char** argv, char** azColName)
{
	std::string name;
	std::list<std::string> * users = (std::list<std::string>*)data;

	for (int i = 0; i < argc; i++) {
		if (std::string(azColName[i]) == "NAME") {
			name = argv[i];
		}
	}

	if (argc > 0)
	{
		users->push_back(name);
	}
	return 0;
}

int SqliteDatabase::doesUserExist(const std::string& user)
{
	std::string sql = "SELECT * FROM USERS WHERE Username='" + user + "';";
	char* errMsg = nullptr;

	std::list<std::string> users;
	int res = sqlite3_exec(m_db, sql.c_str(), callbackUsers, &users, &errMsg);
	if (res != SQLITE_OK)
	{
		std::cout << errMsg << std::endl;
		sqlite3_free(errMsg);
	}

	return !users.empty();
}

int SqliteDatabase::doesPasswordMatch(const std::string& user, const std::string& pass)
{
	std::string sql = "SELECT * FROM USERS WHERE Username='" + user + "' AND Password='" + pass + "';";
	char* errMsg = nullptr;

	std::list<std::string> users;
	int res = sqlite3_exec(m_db, sql.c_str(), callbackUsers, &users, &errMsg);
	if (res != SQLITE_OK)
	{
		std::cout << errMsg << std::endl;
		sqlite3_free(errMsg);
	}

	return !users.empty();
}

int SqliteDatabase::addNewUser(const std::string& user, const std::string& password, const std::string& email)
{
	std::string sql = "INSERT INTO USERS(Username, Password, Email) VALUES("
		+ user + " ," + password + " ," + email + ");";
	char* errMsg = nullptr;

	int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
	if (res != SQLITE_OK)
	{
		char* msg = errMsg;
		sqlite3_free(errMsg);
		throw std::exception(msg);
	}
	return res;
}
