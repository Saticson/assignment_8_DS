#include <iostream>
#include <vector>
using namespace std;

struct PriorityQueue {
    vector<int> heap;

    void push(int x) {
        heap.push_back(x);
        int i = heap.size() - 1;
        while (i > 0 && heap[(i-1)/2] < heap[i]) {
            swap(heap[(i-1)/2], heap[i]);
            i = (i-1)/2;
        }
    }

    int top() {
        if (heap.empty()) return -1;
        return heap[0];
    }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();

        int n = heap.size();
        int i = 0;
        while (true) {
            int l = 2*i + 1, r = 2*i + 2;
            int largest = i;

            if (l < n && heap[l] > heap[largest]) largest = l;
            if (r < n && heap[r] > heap[largest]) largest = r;
            if (largest == i) break;

            swap(heap[i], heap[largest]);
            i = largest;
        }
    }
};

int main() {
    PriorityQueue pq;

    pq.push(10);
    pq.push(4);
    pq.push(15);
    pq.push(20);

    cout << pq.top() << "\n"; 
    pq.pop();
    cout << pq.top() << "\n";
    pq.pop();
    cout << pq.top() << "\n";
    pq.pop();
    cout << pq.top() << "\n"; 
}