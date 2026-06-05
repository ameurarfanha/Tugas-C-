#include <iostream>

using namespace std;

char dokumen[5][50]; 
int top = -1;

char redoStack[5][50];
int topRedo = -1;

void salinTeks(char tujuan[], char asal[]);
void pushKata(char kata[]);
void prosesInputKalimat(char kalimat[]);
void undo();
void redo();
void tampilkan();
void pilihMenu();

int main() {
    pilihMenu();    
    return 0;
}

void salinTeks(char tujuan[], char asal[]) {
    int i = 0;
    while (asal[i] != '\0') {
        tujuan[i] = asal[i];
        i++;
    }
    tujuan[i] = '\0'; 
}

void pushKata(char kata[]) {
    if (top >= 4) { 
        cout << "\n[Peringatan: Dokumen penuh! Kata \"" << kata << "\" tidak tersimpan.]" << endl;
        return;
    }

    top++;
    salinTeks(dokumen[top], kata);
}

void prosesInputKalimat(char kalimat[]) {
    char kataSatuPerSatu[50];
    int indeksKata = 0;

    // Setiap ada ketikan baru, history redo dihapus terlebih dahulu
    topRedo = -1; 

    for (int i = 0; kalimat[i] != '\0'; i++) {
        // Jika ketemu spasi dan kata penampung tidak kosong
        if (kalimat[i] == ' ') {
            if (indeksKata > 0) {
                kataSatuPerSatu[indeksKata] = '\0'; 
                pushKata(kataSatuPerSatu);          
                indeksKata = 0;                     
            }
        } else {
            // Masukkan karakter ke penampung kata
            kataSatuPerSatu[indeksKata] = kalimat[i];
            indeksKata++;
        }
    }

    // Untuk memasukkan kata terakhir (karena di akhir kalimat biasanya tidak ada spasi)
    if (indeksKata > 0) {
        kataSatuPerSatu[indeksKata] = '\0';
        pushKata(kataSatuPerSatu);
    }
}

void undo() {
    if(top == -1) {
        cout << "\nTidak ada yang bisa di-undo (Dokumen Kosong)\n" << endl;
    } else {
        // Simpan kata terakhir ke dalam redoStack
        topRedo++;
        salinTeks(redoStack[topRedo], dokumen[top]);

        // Hapus kata terakhir dari dokumen utama
        dokumen[top][0] = '\0';
        top--;

        cout << "\nUndo berhasil.\n" << endl;
    }    
}

void redo() {
    if (topRedo == -1) {
        cout << "\nTidak ada yang bisa di-redo\n" << endl;
    } else {
        if (top >= 4) {
            cout << "\nDokumen penuh! Tidak bisa melakukan redo.\n" << endl;
            return;
        }

        top++;
        salinTeks(dokumen[top], redoStack[topRedo]);

        topRedo--; 
        cout << "\nRedo berhasil.\n" << endl;
    }
}

void tampilkan() {
    if(top == -1) {
        cout << "\nDokumen Kosong\n" << endl;
    } else {
        cout << "\nIsi dokumen : " << endl;
        for(int i = 0 ; i <= top; i++ ) {
            cout << dokumen[i] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void pilihMenu() {
    char kalimat[200];
    int pilih;
    do {
        cout << "==== TEXT EDITOR =====" << endl;
        cout << "1. Ketik Teks" << endl;
        cout << "2. Undo" << endl;
        cout << "3. Redo" << endl;
        cout << "4. Tampilkan Dokumen" << endl;
        cout << "5. Keluar" << endl;

        cout << "Pilih : ";
        cin >> pilih;

        if(pilih == 1) {
            cout << endl;
            cout << "Ketikan Text : ";
            cin.ignore();
            cin.getline(kalimat, 200); 

            prosesInputKalimat(kalimat); // Memproses kalimat yang diinput
            cout << endl;

        } else if(pilih == 2) {    
            undo();

        } else if(pilih == 3) {    
            redo();

        } else if(pilih == 4) {
            tampilkan();
        }

    } while(pilih != 5);
}
