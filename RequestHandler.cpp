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
    json posts = request.at("posts");

    if (!posts.is_array() || posts.size() != 1)
    {
        return R"({"status":"ERROR","message":"Invalid request"})";
    }

    json data = posts.at(0);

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
