#pragma once
#include <iostream>

using namespace std;
class Post 
{
private:
    int id;
    string topic;
    string body;
    string author;
    string dateCreated;
public:
    Post(int id, string topic, string body, string author, string dateCreated);
    Post(string topic, string body, string author);
    void setId(int id);
    void setTopic(string topic);
    void setBody(string body);
    void setAuthor(string author);
    void setDateCreated(string dateCreated);
    int getId();
    string getTopic();
    string getBody();
    string getAuthor();
    string getDateCreated();
};