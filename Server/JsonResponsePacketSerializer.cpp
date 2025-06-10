#include "JsonResponsePacketSerializer.h"
#include "Room.h"
#include <bitset>

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLoginResponse(LoginResponse loginResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", loginResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(LOGIN_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeSignUpResponse(SignupResponse signupResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", signupResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(SIGNUP_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeErrorResponse(ErrorResponse errorResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", errorResponse.message} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(ERROR_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLogoutResponse(LogoutResponse logoutResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", logoutResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(SIGNUP_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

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

    vector.push_back(std::bitset<1>(GETROOMS_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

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

    vector.push_back(std::bitset<1>(PLAYERSINROOM_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeJoinRoomResponse(JoinRoomResponse joinRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", joinRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(JOIN_ROOM).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeCreateRoomResponse(CreateRoomResponse createRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", createRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(std::bitset<1>(CREATE_ROOM).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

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

    vector.push_back(std::bitset<1>(HIGHSCORE_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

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

    vector.push_back(std::bitset<1>(PERSONALSTATS_CODE).to_string().c_str()[0]);

    std::string lengthBytes = std::bitset<4>(messageLen).to_string().c_str();
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}
