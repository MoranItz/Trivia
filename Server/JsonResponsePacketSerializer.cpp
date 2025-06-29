#include "JsonResponsePacketSerializer.h"
#include "Room.h"
#include <bitset>

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLoginResponse(LoginResponse loginResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", loginResponse.status} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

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
    unsigned int messageLen = message.length();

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
    unsigned int messageLen = message.length();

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
    unsigned int messageLen = message.length();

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

    json messageJson = {
    {"status", getRoomsResponse.status},
    {"rooms", json::array()}
    };

    for (const auto& room : getRoomsResponse.rooms)
    {
        messageJson["rooms"].push_back({
            {"name", room.name},
            {"id", room.id}
            });
    }

    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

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

    json messageJson = json{ {"players", getPlayersInRoomResponse.players} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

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
    unsigned int messageLen = message.length();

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
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(CREATE_ROOM));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeCloseRoomResponse(CloseRoomResponse closeRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", closeRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(CLOSE_ROOM));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetRoomStateResponse(GetRoomStateResponse getRoomStateResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ 
        {"status", getRoomStateResponse.status}, 
        { "hasGameBegan", getRoomStateResponse.hasGameBegan}, 
        { "players", getRoomStateResponse.players},
        { "questionCount", getRoomStateResponse.questionCount},
        { "answerTimeout", getRoomStateResponse.answerTimeout}
    };

    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(GET_ROOMSTATE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLeaveRoomResponse(LeaveRoomResponse leaveRoomResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", leaveRoomResponse.status} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(LEAVE_ROOM));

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

    json messageJson = json{ {"status", getHighScoreResponse.status}, {"highScore", getHighScoreResponse.statistics} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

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

    json messageJson = json{ {"status", getPersonalStatsResponse.status}, {"userStats", getPersonalStatsResponse.statistics} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(PERSONALSTATS_CODE));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeStartGameResponse(StartGameResponse startGameResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", startGameResponse.status} };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(START_GAME));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetGameResultsResponse(GetGameResultsResponse getGameResultsResponse)
{
    std::vector<unsigned char> vector;
    std::string results;

    json messageJson = json{
        {"status", getGameResultsResponse.status},
        {"results", getGameResultsResponse.results}
    };
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(START_GAME));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeSubmitAnswerResponse(SubmitAnswerResponse submitAnswerResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", submitAnswerResponse.status}, {"correctAnswerId", submitAnswerResponse.correctAnswerId}};
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(START_GAME));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetQuestionResponse(GetQuestionResponse getQuestionResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = json{ {"status", getQuestionResponse.status}, {"question", getQuestionResponse.question}, {"answers", getQuestionResponse.answers}};
    std::string message = messageJson.dump();
    unsigned int messageLen = message.length();

    vector.push_back(static_cast<unsigned char>(START_GAME));

    unsigned char* lenBytes = reinterpret_cast<unsigned char*>(&messageLen);
    for (int i = 0; i < 4; ++i)
    {
        vector.push_back(lenBytes[i]);
    }

    vector.insert(vector.end(), message.begin(), message.end());

    return vector;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeGetLeaveGameResponse(LeaveGameResponse leaveGameResponse)
{
    return std::vector<unsigned char>();
}