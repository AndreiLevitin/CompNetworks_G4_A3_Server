#include "RequestHandler.h"

RequestHandler::RequestHandler(Discussion& discussion) : discussion(discussion) {};
string RequestHandler::handle(const string& message) 
{
    using json = nlohmann::json;
    try {
        json request = json::parse(message);
        string command = request.at("command");
        if(command == "POST") {
            json data = request.at("posts").at(0);

            string title = data.value("title", "");
            string description = data.value("description", "");
            string author = data.value("author", "");

            Post post = discussion.addPost(title, description, author);

            cout << "Created post ID: " << post.getId() << '\n';
            cout << "Topic: " << post.getTopic() << '\n';
            cout << "Body: " << post.getBody() << '\n';
            cout << "Author: " << post.getAuthor() << '\n';

            return R"({"status":"OK","message":"Post created"})";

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
