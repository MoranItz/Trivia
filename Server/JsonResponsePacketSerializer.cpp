#include "JsonResponsePacketSerializer.h"


unsigned char* JsonResponsePacketSerializer::longToBytes(unsigned long n)
{
    static unsigned char bytes[4]; 

    bytes[0] = (n >> 24) & 0xFF;
    bytes[1] = (n >> 16) & 0xFF;
    bytes[2] = (n >> 8) & 0xFF;
    bytes[3] = n & 0xFF;

    return bytes;
}

void to_json(json& j, const LoginResponse& r) {
    j = json{ {"status", r.status} };
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLoginResponse(LoginResponse loginResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = loginResponse;
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(LOGIN_CODE);

    unsigned char* lengthBytes = longToBytes(messageLen);
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

void to_json(json& j, const SignupResponse& r) {
    j = json{ {"status", r.status} };
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeSignUpResponse(SignupResponse signupResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = signupResponse;
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(SIGNUP_CODE);

    unsigned char* lengthBytes = longToBytes(messageLen);
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}

void to_json(json& j, const ErrorResponse& r) {
    j = json{ {"message", r.message} };
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeErrorResponse(ErrorResponse errorResponse)
{
    std::vector<unsigned char> vector;

    json messageJson = errorResponse;
    std::string message = messageJson.dump();
    unsigned long messageLen = message.length();

    vector.push_back(ERROR_CODE);

    unsigned char* lengthBytes = longToBytes(messageLen);
    for (int i = 0; i < 4; i++) {
        vector.push_back(lengthBytes[i]);
    }

    for (char c : message) {
        vector.push_back(c);
    }

    return vector;
}
