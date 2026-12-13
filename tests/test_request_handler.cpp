
#include "RequestHandler.h"
#include <iostream>
#include <stdexcept>
#include <regex>

using namespace std;
using json = nlohmann::json;

int passed = 0;
int failed = 0;

void check(bool condition)
{
    if (!condition)
        throw runtime_error("Unexpected result");
}

void runTest(const string& name, void (*test)())
{
    try
    {
        test();
        cout << "PASS: " << name << endl;
        passed++;
    }
    catch (const exception& e)
    {
        cout << "FAIL: " << name << " - "
             << e.what() << endl;
        failed++;
    }
}

void testEmptyDiscussion()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(
        handler.handle(R"({"command":"GET_ALL"})"));

    check(response["status"] == "OK");
    check(response["posts"].is_array());
    check(response["posts"].empty());
}

void testSinglePost()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(handler.handle(
        R"({"command":"POST","posts":[{"topic":"General","description":"Hello World","author":"Azeem"}]})"));

    check(response["status"] == "OK");
    check(response["created"] == 1);
    check(discussion.getAllPosts().size() == 1);

    Post post = discussion.getAllPosts().at(0);

    check(post.getId() == 1);
    check(post.getTopic() == "General");
    check(post.getBody() == "Hello World");
    check(post.getAuthor() == "Azeem");
}

void testMultiplePosts()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(handler.handle(
        R"({"command":"POST","posts":[{"description":"First"},{"description":"Second"},{"description":"Third"}]})"));

    check(response["status"] == "OK");
    check(response["created"] == 3);

    json result = json::parse(
        handler.handle(R"({"command":"GET_ALL"})"));

    check(result["status"] == "OK");
    check(result["posts"].size() == 3);

    for (int i = 0; i < 3; i++)
    {
        check(result["posts"][i]["id"] == i + 1);
    }
}

void testOptionalFields()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(handler.handle(
        R"({"command":"POST","posts":[{"description":"Anonymous"},{"description":"Author only","author":"Azeem"},{"description":"Topic only","topic":"General"}]})"));

    check(response["status"] == "OK");
    check(response["created"] == 3);

    json result = json::parse(
        handler.handle(R"({"command":"GET_ALL"})"));

    check(result["posts"].size() == 3);
    check(result["posts"][0]["author"] == "");
    check(result["posts"][0]["topic"] == "");
    check(result["posts"][1]["author"] == "Azeem");
    check(result["posts"][1]["topic"] == "");
    check(result["posts"][2]["author"] == "");
    check(result["posts"][2]["topic"] == "General");
}

void testInvalidRequests()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    vector<string> requests = {
        R"({"command":"POST"})",
        R"({"command":"POST","posts":[]})",
        R"({"command":"POST","posts":[{"author":"Azeem"}]})",
        R"({"command":"POST","posts":[{"description":123}]})",
        R"({"command":"POST","posts":[{"description":"Test","author":123}]})",
        R"({"command":"POST","posts":[{"description":"Test","topic":false}]})",
        R"({"command":"DELETE"})",
        R"({"command":"POST")"
    };

    for (const string& request : requests)
    {
        json response = json::parse(
            handler.handle(request));

        check(response["status"] == "ERROR");
        check(discussion.getAllPosts().empty());
    }
}

void testInvalidCollection()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(handler.handle(
        R"({"command":"POST","posts":[{"description":"Valid"},{"description":123}]})"));

    check(response["status"] == "ERROR");
    check(discussion.getAllPosts().empty());
}

void testTimestamp()
{
    Discussion discussion(vector<Post>{});

    Post post = discussion.addPost(
        "General", "Timestamp test", "Azeem");

    regex format(
        R"(\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z)");

    check(regex_match(post.getDateCreated(), format));
}

void testRestoreId()
{
    vector<Post> posts = {
        Post(3, "", "Old post", "",
             "2026-12-10T10:00:00Z"),
        Post(12, "", "Old post", "",
             "2026-12-10T11:00:00Z"),
        Post(5, "", "Old post", "",
             "2026-12-10T12:00:00Z")
    };

    Discussion discussion(posts);

    Post first = discussion.addPost("", "New post", "");
    Post second = discussion.addPost("", "New post", "");

    check(first.getId() == 13);
    check(second.getId() == 14);
}

void testMultilineDescription()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    json response = json::parse(handler.handle(
        R"({"command":"POST","posts":[{"description":"First line\nSecond line"}]})"));

    check(response["status"] == "OK");

    Post post = discussion.getAllPosts().at(0);

    check(post.getBody() == "First line\nSecond line");
}



void testFilterByAuthor()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    discussion.addPost("Networking", "First post", "Alice");
    discussion.addPost("Programming", "Second post", "Andrei");
    discussion.addPost("Programming", "Third post", "Alice");

    json response = json::parse(handler.handle(
        R"({"command":"GET_FILTERED","field":"author","value":"Alice"})"));

    check(response["status"] == "OK");
    check(response["posts"].size() == 2);

    for (const auto& post : response["posts"])
    {
        check(post["author"] == "Alice");
    }

    check(discussion.getAllPosts().size() == 3);
}

void testFilterByTopic()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    discussion.addPost("Networking", "First post", "Alice");
    discussion.addPost("Programming", "Second post", "Andrei");
    discussion.addPost("Networking", "Third post", "");

    json response = json::parse(handler.handle(
        R"({"command":"GET_FILTERED","field":"topic","value":"Networking"})"));

    check(response["status"] == "OK");
    check(response["posts"].size() == 2);

    for (const auto& post : response["posts"])
    {
        check(post["topic"] == "Networking");
    }

    check(discussion.getAllPosts().size() == 3);
}

void testFilterNoMatches()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    discussion.addPost("Networking", "First post", "Alice");

    json response = json::parse(handler.handle(
        R"({"command":"GET_FILTERED","field":"author","value":"Unknown"})"));

    check(response["status"] == "OK");
    check(response["posts"].is_array());
    check(response["posts"].empty());
}



void testInvalidFilters()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    vector<string> requests = {
        R"({"command":"GET_FILTERED","field":"date","value":"2026"})",
        R"({"command":"GET_FILTERED","field":"author"})",
        R"({"command":"GET_FILTERED","value":"Alice"})",
        R"({"command":"GET_FILTERED","field":"author","value":123})",
        R"({"command":"GET_FILTERED","field":123,"value":"Alice"})"
    };

    for (const string& request : requests)
    {
        json response = json::parse(handler.handle(request));

        check(response["status"] == "ERROR");
    }
}

void testCaseSensitiveFilter()
{
    Discussion discussion(vector<Post>{});
    RequestHandler handler(discussion);

    discussion.addPost("Networking", "First post", "Alice");

    json response = json::parse(handler.handle(
        R"({"command":"GET_FILTERED","field":"author","value":"alice"})"));

    check(response["status"] == "OK");
    check(response["posts"].is_array());
    check(response["posts"].empty());
}



int main()
{
    runTest("Empty discussion", testEmptyDiscussion);
    runTest("Single post", testSinglePost);
    runTest("Multiple posts", testMultiplePosts);
    runTest("Optional fields", testOptionalFields);
    runTest("Invalid requests", testInvalidRequests);
    runTest("Invalid collection", testInvalidCollection);
    runTest("Timestamp format", testTimestamp);
    runTest("Restore post ID", testRestoreId);
    runTest("Multiline description", testMultilineDescription);
runTest("Filter by author", testFilterByAuthor);
runTest("Filter by topic", testFilterByTopic);
runTest("Filter with no matches", testFilterNoMatches);
runTest("Invalid filters", testInvalidFilters);
runTest("Case-sensitive filtering", testCaseSensitiveFilter);


    cout << "\nTests passed: " << passed
         << "/" << passed + failed << endl;

    return failed == 0 ? 0 : 1;
}
