#include <iostream>
using namespace std;

struct Node {
    string data;
    Node *next;
};

Node *head = NULL;

// Menambah data di akhir
void tambahAkhir(string nilai) {
    Node *baru = new Node;
    baru->data = nilai;
    baru->next = NULL;

    if (head == NULL) {
        head = baru;
    } else {
        Node *bantu = head;
        while (bantu->next != NULL) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
}

// Menampilkan linked list
void tampil() {
    Node *bantu = head;
    int i = 1;

    while (bantu != NULL) {
        cout << "Data ke " << i << " : " << bantu->data << endl;
        bantu = bantu->next;
        i++;
    }
}

int main() {
    int n;
    string data;

    cout << "Berapa banyak data yang ingin diinput? : ";
    cin >> n;
    cin.ignore();

    for (int i = 1; i <= n; i++) {
        cout << "Masukkan data ke-" << i << " : ";
        getline(cin, data);
        tambahAkhir(data);
    }

    cout << "\nData linked list sekarang adalah :" << endl;
    tampil();

    cout << "\nMasukkan data yang ditambahkan di akhir : ";
    getline(cin, data);

    tambahAkhir(data);

    cout << "\nData linked list setelah ditambahkan di akhir :" << endl;
    tampil();

    return 0;
}
