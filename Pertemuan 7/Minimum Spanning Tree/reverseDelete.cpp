// Library all-in-one C++ (sudah mencakup iostream, vector, list, sort, memset, dll.)
#include <bits/stdc++.h>

// Supaya kita tidak perlu menulis 'std::' terus-terusan
using namespace std;

// Membuat nama alias 'iPair' untuk 'pair<int, int>', dipakai untuk nyimpan pasangan simpul (u, v)
typedef pair<int, int> iPair;

// Blueprint untuk objek Graf
class Graph {
    int V;                              // Menyimpan jumlah total vertex (simpul/titik)
    list<int> *adj;                     // Adjacency List: array of list untuk mencatat tetangga tiap simpul
    vector<pair<int, iPair>> edges;     // Vektor untuk menyimpan seluruh garis (edge) berbobot: {bobot, {u, v}}
    
    // Fungsi rekursif DFS untuk menelusuri graf (dipakai untuk cek keterhubungan)
    void DFS(int v, bool visited[]);

public:
    Graph(int V);                       // Constructor: dijalankan otomatis saat graf pertama kali dibuat
    void addEdge(int u, int v, int w);  // Fungsi untuk menambahkan sisi/garis antara simpul u dan v dengan bobot w
    bool isConnected();                 // Fungsi untuk mengecek apakah semua simpul masih terhubung (tidak ada yang putus)
    void reverseDeleteMST();            // Fungsi utama: menjalankan Algoritma Reverse-Delete untuk mencari MST
};

// Constructor: inisialisasi awal graf
Graph::Graph(int V) {
    this->V = V;                        // Simpan nilai parameter V ke variabel internal class
    adj = new list<int>[V];             // Siapkan array dinamis sebanyak V buah untuk Adjacency List
}

// Menambahkan garis (edge) pada graf tidak berarah (undirected)
void Graph::addEdge(int u, int v, int w) {
    adj[u].push_back(v);                // Daftarkan v sebagai tetangga dari u
    adj[v].push_back(u);                // Daftarkan u sebagai tetangga dari v (karena bolak-balik)
    edges.push_back({w, {u, v}});       // Simpan garis ini ke daftar seluruh edge beserta bobotnya
}

// Algoritma DFS (Depth-First Search) untuk jalan-jalan menelusuri simpul
void Graph::DFS(int v, bool visited[]) {
    visited[v] = true;                  // Tandai kalau simpul v saat ini sudah dikunjungi

    // Telusuri satu per satu semua tetangga dari simpul v
    for (list<int>::iterator i = adj[v].begin(); i != adj[v].end(); ++i) {
        if (!visited[*i]) {             // Kalau tetangganya (*i) belum pernah dikunjungi:
            DFS(*i, visited);           // Kunjungi simpul tetangga tersebut lewat rekursi
        }
    }
}

// Fungsi untuk mengecek: apakah semua simpul di graf saat ini masih saling terhubung?
bool Graph::isConnected() {
    bool visited[V];
    memset(visited, false, sizeof(visited)); // Reset status semua simpul jadi 'false' (belum dikunjungi)

    // Mulai penelusuran DFS dari simpul 0
    DFS(0, visited);

    // Cek apakah ada simpul yang tidak bisa dijangkau dari simpul 0
    for (int i = 1; i < V; i++) {
        if (visited[i] == false) {
            return false;               // Ada simpul yang terputus/terisolir, graf dinyatakan TIDAK terhubung
        }
    }

    return true;                        // Semua simpul berhasil dijangkau, graf aman (terhubung)
}

// ====== LOGIKA UTAMA: ALGORITMA REVERSE-DELETE UNTUK MENCARI MST ======
void Graph::reverseDeleteMST() {
    // Langkah 1: Urutkan semua edge dari bobot TERKECIL ke TERBESAR
    // Karena formatnya {bobot, {u, v}}, fungsi sort otomatis mengurutkan berdasarkan bobotnya
    sort(edges.begin(), edges.end());

    int mst_wt = 0;                     // Variabel penampung total bobot dari sisi-sisi MST
    cout << "Edges in MST\n";

    // Langkah 2: Loop mundur (Reverse), dari edge dengan bobot PALING BESAR ke paling kecil
    for (int i = edges.size() - 1; i >= 0; i--) {
        int u = edges[i].second.first;  // Ambil simpul asal
        int v = edges[i].second.second; // Ambil simpul tujuan

        // Coba cabut/hapus sementara garis penghubung antara u dan v
        adj[u].remove(v);
        adj[v].remove(u);

        // Langkah 3: Cek kondisi graf setelah garis tersebut dicabut
        if (isConnected() == false) {
            // Kalau graf malah jadi putus, berarti garis ini krusial (merupakan 'Bridge')!
            // Garis ini TIDAK BOLEH dihapus, jadi kita pasang kembali ke dalam graf:
            adj[u].push_back(v);
            adj[v].push_back(u);

            // Cetak garis ini karena resmi terpilih jadi bagian dari MST
            cout << "(" << u << ", " << v << ") \n";
            
            // Tambahkan bobotnya ke total bobot MST
            mst_wt += edges[i].first;
        }
        // Catatan: Jika isConnected() == true (graf tetap nyambung meski garis dicabut),
        // maka garis yang berbobot mahal ini dibiarkan terhapus secara permanen.
    }

    // Tampilkan hasil akhir total bobot MST
    cout << "Total weight of MST is " << mst_wt << endl;
}

// Fungsi utama program (tempat eksekusi dimulai)
int main() {
    int V = 9;                          // Buat graf dengan 9 simpul (dari index 0 sampai 8)
    Graph g(V);                         // Instansiasi objek graf g

    // Menambahkan garis-garis graf beserta bobotnya: g.addEdge(simpul_u, simpul_v, bobot)
    g.addEdge(0, 1, 4);
    g.addEdge(0, 7, 8);
    g.addEdge(1, 2, 8);
    g.addEdge(1, 7, 11);
    g.addEdge(2, 3, 7);
    g.addEdge(2, 8, 2);
    g.addEdge(2, 5, 4);
    g.addEdge(3, 4, 9);
    g.addEdge(3, 5, 14);
    g.addEdge(4, 5, 10);
    g.addEdge(5, 6, 2);
    g.addEdge(6, 7, 1);
    g.addEdge(6, 8, 6);
    g.addEdge(7, 8, 7);

    // Jalankan algoritma Reverse-Delete untuk mencari dan mencetak MST
    g.reverseDeleteMST();

    return 0;                           // Menandakan program selesai berjalan normal
}
