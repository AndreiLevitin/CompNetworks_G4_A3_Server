#include "Post.h"

Post::Post(int id, string topic, string body, string author, string dateCreated) 
{
    this->id = id;
    this->topic = topic;
    this->body = body;
    this->author = author;
    this->dateCreated = dateCreated;
}
Post::Post(string topic, string body, string author) 
{
    this->id = 0;
    this->topic = topic;
    this->body = body;
    this->author = author;
    this->dateCreated = "undefined";
}

void Post::setId(int id) 
{
    this->id = id;
}
void Post::setTopic(string topic) 
{
    this->topic = topic;
}
void Post::setBody(string body) 
{
    this->body = body;
}
void Post::setAuthor(string author)
{
    this->author = author;
}
void Post::setDateCreated(string dateCreated)
{
    this->dateCreated = dateCreated;
}
int Post::getId()
{
    return id;
}
string Post::getTopic()
{
    return topic;
}
string Post::getBody()
{
    return body;
}
string Post::getAuthor()
{
    return author;
}
string Post::getDateCreated()
{
    return dateCreated;
}
