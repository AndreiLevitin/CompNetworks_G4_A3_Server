#include "Discussion.h"
#include <limits>
#include <stdexcept>
#include "Discussion.h"

Discussion::Discussion(vector<Post> posts)
{
    this->posts = posts;

    for (Post& post : this->posts)
    {
        if (post.getId() >= nextId)
        {
            nextId = static_cast<long long>(post.getId()) + 1;
        }
    }
}

Post Discussion::addPost(const string& title,
                         const string& body,
                         const string& author)
{
    if (nextId > numeric_limits<int>::max())
    {
        throw overflow_error("Post ID limit reached");
    }

    Post post(title, body, author);
    post.setId(static_cast<int>(nextId));
    posts.push_back(post);
    nextId++;

    return post;
}
// Return all stored discussion posts
const vector<Post>& Discussion::getAllPosts() const
{
    return posts;
}
