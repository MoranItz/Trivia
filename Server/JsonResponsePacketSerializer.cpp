#include "JsonResponsePacketSerializer.h"
#include <bitset>

unsigned char* JsonResponsePacketSerializer::longToBytes(unsigned long n)
{
    static unsigned char bytes[4];

    bytes[0] = (n >> 24) & 0xFF;
    bytes[1] = (n >> 16) & 0xFF;
    bytes[2] = (n >> 8) & 0xFF;
    bytes[3] = n & 0xFF;

    return bytes;
}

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
