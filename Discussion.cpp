#include "Discussion.h"

Discussion::Discussion(vector<Post> posts) {
    this->posts = posts;
}
Post Discussion::addPost(const string& title, const string& body, const string& author) 
{
    Post post(title, body, author);
    posts.push_back(post);
    return post;

}