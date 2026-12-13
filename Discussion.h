
#pragma once
#include "Post.h"
#include <vector>

using namespace std;

class Discussion {
private:
    vector<Post> posts;
long long nextId = 1;
public:
    Discussion(vector<Post> posts);

    Post addPost(const string& title,
                 const string& body,
                 const string& author);

    const vector<Post>& getAllPosts() const;
};

