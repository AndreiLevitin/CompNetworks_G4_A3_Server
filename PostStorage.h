#pragma once

#include <string>
#include <vector>
#include "Post.h"

using namespace std;

class PostStorage
{
private:
    string filename;

public:
    PostStorage(string filename);

    bool loadPosts(vector<Post>& posts);
    bool savePosts(const vector<Post>& posts);
};