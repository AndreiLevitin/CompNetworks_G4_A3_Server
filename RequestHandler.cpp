#include "RequestHandler.h"

RequestHandler::RequestHandler(Discussion& discussion) : discussion(discussion) {};
string RequestHandler::handle(const string& message) 
{
    using json = nlohmann::json;
    try {
        json request = json::parse(message);
        string command = request.at("command");



if (command == "POST")
{
    if (!request.contains("posts") ||
        !request["posts"].is_array() ||
        request["posts"].size() != 1)
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    json data = request["posts"].at(0);

    if (!data.is_object())
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    if (!data.contains("description") ||
        !data["description"].is_string())
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    if (data.contains("topic") &&
        !data["topic"].is_string())
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    if (data.contains("author") &&
        !data["author"].is_string())
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    string topic = data.value("topic", "");
    string description = data.at("description").get<string>();
    string author = data.value("author", "");

    discussion.addPost(topic, description, author);

    json response = {
        {"status", "OK"},
        {"created", 1}
    };

    return response.dump();
}


if (command == "GET_ALL")
{
    json postsArray = json::array();

    for (Post post : discussion.getAllPosts())
    {
        postsArray.push_back({
            {"id", post.getId()},
            {"topic", post.getTopic()},
            {"description", post.getBody()},
            {"author", post.getAuthor()},
            {"date", post.getDateCreated()}
        });
    }

    json response = {
        {"status", "OK"},
        {"posts", postsArray}
    };

    return response.dump();
}


        return R"({"status":"ERROR","message":"Unknown command"})";
    }
    catch (const exception& e) {
        cerr << "Request error: " << e.what() << '\n';
        return R"({"status":"ERROR","message":"Invalid request"})";
    }
}
