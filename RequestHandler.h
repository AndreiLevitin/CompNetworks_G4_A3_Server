#pragma once
#include "Discussion.h"
#include <nlohmann/json.hpp> // IMPORTANT: sudo apt install -y nlohmann-json3-dev
#include <iostream>

using namespace std;

class RequestHandler {
private:
    Discussion& discussion;
public:
    RequestHandler(Discussion& discussion);
    string handle(const string& message);

};