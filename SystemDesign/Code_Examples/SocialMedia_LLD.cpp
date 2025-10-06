#include <bits/stdc++.h>
#include <algorithm>
#include <math.h>
using namespace std;

class User
{
private:
    string id;
    string username;
    string password;
    string profileURL;
    User() {};
    User(string id, string username, string password, string profileURL) : id(id), username(username), password(password), profileURL(profileURL)
    {
    }

public:
    class Builder
    {
    private:
        string id;
        string username;
        string password;
        string profileURL;

    public:
        Builder setId(long id)
        {
            this->id = id;
            return *this;
        }

        Builder setprofileURL(string profileURL)
        {
            this->profileURL = profileURL;
            return *this;
        }

        Builder setPassword(string password)
        {
            this->password = password;
            return *this;
        }

        User build()
        {
            return User(id, username, password, profileURL);
        }
    };
};

class Post
{
    string postId;
    string authorId;
    string imageURL;
    string caption;
    time_t createdAt;

public:
    Post()
    {

    }

    // getters
    string getId() { return postId; }
    string getAuthorId() { return authorId; }
    string getImageUrl() { return imageURL; }
    string getCaption() { return caption; }
    time_t getCreatedAt() { return createdAt; }
};

// comment , Like, 



int main()
{

    return 0;
}