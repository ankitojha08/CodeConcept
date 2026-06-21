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
        mtx.lock();

        if(buffer.size() < capacity) {
            buffer.push(item);
            cout<<"Producer "<<this_thread::get_id()<<" producing "<<item<<endl;
        }

        mtx.unlock();
    }

    int consume() {
        mtx.lock();
        int item = -1;
        if(buffer.size() > 0) {
            item = buffer.front();
            cout<<"Consumer "<<this_thread::get_id()<<" consuming "<<item<<endl;
            buffer.pop();
            mtx.unlock();
            return item;
        }

        cout<<"Consumer "<<this_thread::get_id()<<" consuming "<<item<<endl;
        mtx.unlock();
        return -1;
    }
};

int main()
{
    BoundedBuffer buf(5);

    thread producer1(&BoundedBuffer::produce, &buf, 1);
    thread producer2(&BoundedBuffer::produce, &buf, 2);

    thread consumer1(&BoundedBuffer::consume, &buf);
    thread consumer2(&BoundedBuffer::consume, &buf);

    producer1.join();
    producer2.join();

    consumer1.join();
    consumer2.join();

    return 0;
}