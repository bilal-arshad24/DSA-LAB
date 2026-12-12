#include <iostream>
using namespace std;

struct Node {
    const char* song;
    Node* next;
};
class Playlist {
    Node* head;
    Node* tail;
    Node* current;
public:
    Playlist() { head = tail = current = nullptr; }
    void addSong(const char* name) {
        Node* p = new Node{name, nullptr};
        if (head == nullptr) head = tail = current = p;
        else { tail->next = p; tail = p; }
    }
    void removeSong(int position) {
        if (position < 1) return;
        Node* p = head;
        Node* prev = nullptr;
        for (int i = 1; i < position && p != nullptr; i++) {
            prev = p;
            p = p->next;
        }
        if (p == nullptr) return;
        if (prev == nullptr) head = p->next;
        else prev->next = p->next;
        if (p == tail) tail = prev;
        if (p == current) current = (p->next != nullptr ? p->next : prev);
        delete p;
    }
    void play() const {
        if (current != nullptr) cout << "Playing: " << current->song << endl;
        else cout << "No song\n";
    }
    void nextSong() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
            play();
        }
        else cout << "No next song\n";
    }
    void display() const {
        for (Node* p = head; p != nullptr; p = p->next)
            cout << p->song << " -> ";
        cout << "NULL\n";
    }
    ~Playlist() { while (head != nullptr) removeSong(1); }
};
int main() {
    Playlist p;
    p.addSong("Song A"); p.addSong("Song B"); p.addSong("Song C");
    p.play(); p.nextSong(); p.removeSong(1); p.display();
}
