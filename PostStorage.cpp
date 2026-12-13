#include "PostStorage.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Constructor
PostStorage::PostStorage(string filename)
{
    this->filename = filename;
}

// Load posts from JSON file
bool PostStorage::loadPosts(vector<Post>& posts)
{
    ifstream file(filename);

    // No file yet - start with empty posts
    if (!file.is_open()) {
        return true;
    }

    try {
        json data;
        file >> data;

        posts.clear();

        for (auto item : data)
        {
            Post post(
                item.at("id").get<int>(),
                item.at("topic").get<string>(),
                item.at("description").get<string>(),
                item.at("author").get<string>(),
                item.at("date").get<string>()
            );

            posts.push_back(post);
        }

        return true;
    }
    catch (const exception& e) {
        cerr << "Error loading posts: " << e.what() << endl;
        return false;
    }
}

// Save posts to JSON file
bool PostStorage::savePosts(const vector<Post>& posts)
{
    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return false;
    }

    json data = json::array();

    for (Post post : posts)
    {
        data.push_back({
            {"id", post.getId()},
            {"topic", post.getTopic()},
            {"description", post.getBody()},
            {"author", post.getAuthor()},
            {"date", post.getDateCreated()}
        });
    }

    file << data.dump(4);

    return true;
}