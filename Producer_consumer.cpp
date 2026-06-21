#include<bits/stdc++.h>
using namespace std;

class BoundedBuffer
{
private:

    queue<int> buffer;
    mutex mtx;
    size_t capacity;

public:
    BoundedBuffer(int cap) {
        capacity = cap;
    }

    void produce(int item) 
    {
        lock_guard<mutex> lock(mtx); //----------> removed manual locking and unlocking

        this_thread::sleep_for(chrono::milliseconds(100));

        if(buffer.size() < capacity) {
            buffer.push(item);
            cout<<"Producer "<<this_thread::get_id()<<" producing "<<item<<endl;
        }

    }

    int consume() {

        lock_guard<mutex> lock(mtx); //----------> removed manual locking and unlocking

        this_thread::sleep_for(chrono::milliseconds(100));

        int item = -1;
        if(buffer.size() > 0) {
            item = buffer.front();
            buffer.pop();
        }

        cout<<"Consumer "<<this_thread::get_id()<<" consuming "<<item<<endl;

        return item;
    }
};

int main()
{
    BoundedBuffer buf(5);

    vector<thread> producers,
                    consumers;
    for(int i = 1; i <= 10; i++) {
        producers.emplace_back(&BoundedBuffer::produce, &buf, i);
        consumers.emplace_back(&BoundedBuffer::consume, &buf);
    }

    for(auto& t : producers)
        t.join();

    for(auto& t : consumers)
        t.join();


    return 0;
}