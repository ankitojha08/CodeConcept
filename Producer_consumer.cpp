#include<bits/stdc++.h>
using namespace std;

class BoundedBuffer
{
private:

    queue<int> buffer;
    mutex mtx;
    size_t capacity;

    condition_variable not_full;
    condition_variable not_empty;

public:
    BoundedBuffer(int cap) {
        capacity = cap;
    }

    void produce(int item) 
    {
        unique_lock<mutex> lock(mtx);

        not_full.wait(lock, [this]{
            return buffer.size() < capacity;
        });

        this_thread::sleep_for(chrono::milliseconds(100));

        buffer.push(item);
        cout<<"Producer "<<this_thread::get_id()<<" producing "<<item<<endl;
        not_empty.notify_one();
        
    }

    int consume() {


        unique_lock<mutex> lock(mtx);

        not_empty.wait(lock, [this] {
            return !buffer.empty();
        });
        

        this_thread::sleep_for(chrono::milliseconds(100));


        int item = buffer.front();
        cout<<"Consumer "<<this_thread::get_id()<<" consuming "<<item<<endl;

        buffer.pop();

        not_full.notify_one();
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