
#include "RequestHandler.h"

RequestHandler::RequestHandler(Discussion& discussion)
    : discussion(discussion) {};

string RequestHandler::handle(const string& message)
{
    using json = nlohmann::json;

    try
    {
        json request = json::parse(message);
        string command = request.at("command");

        if (command == "POST")
        {
            if (!request.contains("posts") ||
                !request["posts"].is_array() ||
                request["posts"].empty())
            {
                return R"({"status":"ERROR","message":"Invalid request"})";
            }

            json posts = request["posts"];

            // Validate all posts before adding any
            for (const auto& data : posts)
            {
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
            }

            for (const auto& data : posts)
            {
                string topic = data.value("topic", "");
                string description = data.at("description").get<string>();
                string author = data.value("author", "");

                discussion.addPost(topic, description, author);
            }

            json response = {
                {"status", "OK"},
                {"created", posts.size()}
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


        if (command == "GET_FILTERED")
        {
            if (!request.contains("field") ||
                !request["field"].is_string() ||
                !request.contains("value") ||
                !request["value"].is_string())
            {
                return R"({"status":"ERROR","message":"Invalid request"})";
            }

            string field = request["field"].get<string>();
            string value = request["value"].get<string>();

            if (field != "author" && field != "topic")
            {
                return R"({"status":"ERROR","message":"Invalid filter field"})";
            }

            json postsArray = json::array();

            // Find posts matching the requested author or topic
            for (Post post : discussion.getAllPosts())
            {
                if ((field == "author" && post.getAuthor() == value) ||
                    (field == "topic" && post.getTopic() == value))
                {
                    postsArray.push_back({
                        {"id", post.getId()},
                        {"topic", post.getTopic()},
                        {"description", post.getBody()},
                        {"author", post.getAuthor()},
                        {"date", post.getDateCreated()}
                    });
                }
            }

            json response = {
                {"status", "OK"},
                {"posts", postsArray}
            };

            return response.dump();
        }


        return R"({"status":"ERROR","message":"Unknown command"})";
    }
    catch (const exception& e)
    {
        cerr << "Request error: " << e.what() << '\n';
        return R"({"status":"ERROR","message":"Invalid request"})";
    }
}
