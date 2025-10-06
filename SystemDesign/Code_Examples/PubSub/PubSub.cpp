#include <bits/stdc++.h>
using namespace std;

class Subscriber;

class Message
{
    string content;
    int id;

public:
    Message(string content, int id)
    {
        this->content = content;
        this->id = id;
    }

    string getContent() const { return this->content; }
    int getID() const { return this->id; }
};

// subscriber interface, eash subscriber will implement this interface
class Subscriber
{
public:
    virtual void onMessage(Message *msg) = 0;
};

class Topic
{
    string name;
    set<Subscriber *> subscribers;

public:
    Topic(string name)
    {
        this->name = name;
    }

    void addSubscriber(Subscriber *subscriber)
    {
        subscribers.insert(subscriber);
    }

    void removeSubscriber(Subscriber *subscriber)
    {
        if (subscribers.find(subscriber) != subscribers.end())
        {
            this->subscribers.erase(subscriber);
        }
    }

    void publish(Message *msg)
    {
        for (auto &subscriber : subscribers)
        {
            subscriber->onMessage(msg);
        }
    }

    string getName() const { return this->name; }
};

class Publisher
{
    set<Topic *> topics;

public:
    Publisher()
    {
        topics.clear();
    }

    void registerTopic(Topic *topic)
    {
        this->topics.insert(topic);
    }

    void removeTopic(Topic *topic)
    {
        if (topics.find(topic) != topics.end())
            this->topics.erase(topic);
    }

    void publish(Topic *topic, Message *msg)
    {
        if (topics.find(topic) == topics.end())
        {
            cout << "This message can not be published to topic : " << topic->getName() << endl;
        }
        topic->publish(msg);
    }
};

class PrintMsgSubscriber : public Subscriber
{
    string name;

public:
    PrintMsgSubscriber(string name)
    {
        this->name = name;
    }

    void onMessage(Message *msg) override
    {
        cout << "[" << this->name << "] " << msg->getContent() << endl;
    }
};

int main()
{
    // Create topics
    Topic *topic1 = new Topic("Topic1");
    Topic *topic2 = new Topic("Topic2");

    // Create publishers
    Publisher *publisher1 = new Publisher();
    Publisher *publisher2 = new Publisher();

    // Create subscribers
    Subscriber *subscriber1 = new PrintMsgSubscriber("Subscriber1");
    Subscriber *subscriber2 = new PrintMsgSubscriber("Subscriber2");
    Subscriber *subscriber3 = new PrintMsgSubscriber("Subscriber3");

    publisher1->registerTopic(topic1);
    publisher2->registerTopic(topic2);

    // Subscribe to topics
    topic1->addSubscriber(subscriber1);
    topic1->addSubscriber(subscriber2);
    topic2->addSubscriber(subscriber2);
    topic2->addSubscriber(subscriber3);

    // Publish messages
    publisher1->publish(topic1, new Message("Message1 for Topic1", 1));
    publisher1->publish(topic1, new Message("Message2 for Topic1", 2));
    publisher2->publish(topic2, new Message("Message1 for Topic2", 3));

    // Unsubscribe from a topic
    topic1->removeSubscriber(subscriber2);

    // Publish more messages
    publisher1->publish(topic1, new Message("Message3 for Topic1", 4));
    publisher2->publish(topic2, new Message("Message2 for Topic2", 5));
    return 0;
}
