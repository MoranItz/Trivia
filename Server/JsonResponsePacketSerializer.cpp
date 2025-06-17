#include "JsonResponsePacketSerializer.h"
#include "Room.h"
#include <bitset>

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLoginResponse(LoginResponse loginResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", loginResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(LOGIN_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeSignUpResponse(SignupResponse signupResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", signupResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(SIGNUP_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeErrorResponse(ErrorResponse errorResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", errorResponse.message} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(ERROR_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLogoutResponse(LogoutResponse logoutResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", logoutResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(LOGOUT_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetRoomsResponse(GetRoomsResponse getRoomsResponse)
{
    std::vector<unsigned char> vector;
    std::string rooms = "";

    for (auto& room : getRoomsResponse.rooms)
    {
        rooms += room.name + ", ";
    }

    rooms.erase(rooms.end() - 2); // Removing last ", "

    json messageJson = json{ {"status", rooms} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(GETROOMS_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetPlayersInRoomResponse(GetPlayersInRoomResponse getPlayersInRoomResponse)
{
    std::vector<unsigned char> vector;
    std::string players = "";

    for (auto& player : getPlayersInRoomResponse.players)
    {
        players += player + ", ";
    }

    players.erase(players.end() - 2); // Removing last ", "

    json messageJson = json{ {"status", players} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(PLAYERSINROOM_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeJoinRoomResponse(JoinRoomResponse joinRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", joinRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(JOIN_ROOM));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeCreateRoomResponse(CreateRoomResponse createRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", createRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(CREATE_ROOM));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializegetHighScoreResponse(getHighScoreResponse getHighScoreResponse)
{
    std::vector<unsigned char> vector;
    std::string statistics = "";

    for (auto& stat : getHighScoreResponse.statistics)
    {
        statistics += stat + ", ";
    }

    statistics.erase(statistics.end() - 2); // Removing last ", "

    json messageJson = json{ {"status", getHighScoreResponse.status}, {"highScore", statistics} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(HIGHSCORE_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializegetPersonalStatsResponse(getPersonalStatsResponse getPersonalStatsResponse)
{
    std::vector<unsigned char> vector;
    std::string statistics = "";

    for (auto& stat : getPersonalStatsResponse.statistics)
    {
        statistics += stat + ", ";
    }

    statistics.erase(statistics.end() - 2); // Removing last ", "

    json messageJson = json{ {"status", getPersonalStatsResponse.status}, {"highScore", statistics} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(PERSONALSTATS_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}
