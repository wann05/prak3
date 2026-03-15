#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

struct Customer
{
    string nama;
    int umur;
    string gender, nomorTelepon, alamat;
    Customer *next;
    Customer *prev;
};
Customer *headCus = NULL;
Customer *tailCus = NULL;

struct Service
{
    string modelMobil, merekMobil, deskripsiKendala, namaMontir, tanggalMasuk, namaCus;
    Service *next;
};
Service *headServ = NULL;
Service *tailServ = NULL;
Service *frontAntri = NULL;
Service *rearAntri = NULL;

struct StackNode
{
    Service *servisBatal;
    StackNode *next;
};

StackNode *topBatal = NULL;

void pushBatal(Service *srv)
{
    StackNode *baru = new StackNode;
    baru->servisBatal = srv;
    baru->next = topBatal;
    topBatal = baru;
}

Service *popBatal()
{
    if (topBatal == NULL)
        return NULL;
    StackNode *temp = topBatal;
    Service *srv = temp->servisBatal;
    topBatal = topBatal->next;
    delete temp;
    return srv;
}

void tambahCustomer(string nama, int umur, string gender, string nomorTelepon, string alamat)
{
    Customer *baru = new Customer;
    baru->nama = nama;
    baru->umur = umur;
    baru->gender = gender;
    baru->nomorTelepon = nomorTelepon;
    baru->alamat = alamat;
    baru->next = NULL;
    baru->prev = NULL;

    if (headCus == NULL)
    {
        headCus = tailCus = baru;
    }
    else
    {
        tailCus->next = baru;
        baru->prev = tailCus;
        tailCus = baru;
    }
}

void tambahService(string modelMobil, string merekMobil, string deskripsiKendala, string namaMontir, string tanggalMasuk, string namaCus)
{
    Service *baru = new Service;
    baru->modelMobil = modelMobil;
    baru->merekMobil = merekMobil;
    baru->deskripsiKendala = deskripsiKendala;
    baru->namaMontir = namaMontir;
    baru->tanggalMasuk = tanggalMasuk;
    baru->namaCus = namaCus;
    baru->next = NULL;

    if (frontAntri == NULL)
    {
        frontAntri = rearAntri = baru;
    }
    else
    {
        rearAntri->next = baru;
        rearAntri = baru;
    }
}

void selesaiService(Service *srv)
{
    srv->next = NULL;
    if (headServ == NULL)
    {
        headServ = tailServ = srv;
    }
    else
    {
        tailServ->next = srv;
        tailServ = srv;
    }
}

Customer *cekCustomer(string nama)
{
    Customer *cstmr = headCus;
    while (cstmr != NULL)
    {
        if (cstmr->nama == nama)
            return cstmr;
        cstmr = cstmr->next;
    }
    return NULL;
}

Customer *cekNomor(string nomorHP)
{
    Customer *cstmr = headCus;
    while (cstmr != NULL)
    {
        if (cstmr->nomorTelepon == nomorHP)
            return cstmr;
        cstmr = cstmr->next;
    }
    return NULL;
}

Service *ambilServiceMontir(string montir)
{
    Service *srv = frontAntri;
    Service *prev = NULL;

    while (srv != NULL)
    {
        if (srv->namaMontir == montir)
        {
            if (prev == NULL)
                frontAntri = srv->next;
            else
                prev->next = srv->next;

            if (srv == rearAntri)
                rearAntri = prev;

            srv->next = NULL;
            return srv;
        }
        prev = srv;
        srv = srv->next;
    }
    return NULL;
}

void bacaData()
{
    ifstream fileCustomer("Data_Customer.csv");
    string nama, umur_str, gender, nomorTelepon, alamat;

    if (fileCustomer.is_open())
    {
        while (getline(fileCustomer, nama, ';'))
        {
            getline(fileCustomer, umur_str, ';');
            getline(fileCustomer, gender, ';');
            getline(fileCustomer, nomorTelepon, ';');
            getline(fileCustomer, alamat);
            if (!nama.empty())
                tambahCustomer(nama, stoi(umur_str), gender, nomorTelepon, alamat);
        }
        fileCustomer.close();
    }

    string modelMobil, merekMobil, deskripsiKendala, namaMontir, tanggalMasuk, namaCus;

    ifstream fileService("Data_Selesai.csv");
    if (fileService.is_open())
    {
        while (getline(fileService, modelMobil, ';'))
        {
            getline(fileService, merekMobil, ';');
            getline(fileService, deskripsiKendala, ';');
            getline(fileService, namaMontir, ';');
            getline(fileService, tanggalMasuk, ';');
            getline(fileService, namaCus);
            if (!modelMobil.empty())
            {
                Service *baru = new Service;
                baru->modelMobil = modelMobil;
                baru->merekMobil = merekMobil;
                baru->deskripsiKendala = deskripsiKendala;
                baru->namaMontir = namaMontir;
                baru->tanggalMasuk = tanggalMasuk;
                baru->namaCus = namaCus;
                selesaiService(baru);
            }
        }
        fileService.close();
    }

    ifstream fileAntrian("Data_Antrian.csv");
    if (fileAntrian.is_open())
    {
        while (getline(fileAntrian, modelMobil, ';'))
        {
            getline(fileAntrian, merekMobil, ';');
            getline(fileAntrian, deskripsiKendala, ';');
            getline(fileAntrian, namaMontir, ';');
            getline(fileAntrian, tanggalMasuk, ';');
            getline(fileAntrian, namaCus);
            if (!modelMobil.empty())
                tambahService(modelMobil, merekMobil, deskripsiKendala, namaMontir, tanggalMasuk, namaCus);
        }
        fileAntrian.close();
    }
}

void simpanData()
{
    ofstream fileCustomer("Data_Customer.csv");
    Customer *ambilCustomer = headCus;
    while (ambilCustomer != NULL)
    {
        fileCustomer << ambilCustomer->nama << ";" << ambilCustomer->umur << ";" << ambilCustomer->gender << ";" << ambilCustomer->nomorTelepon << ";" << ambilCustomer->alamat << endl;
        ambilCustomer = ambilCustomer->next;
    }
    fileCustomer.close();

    ofstream fileService("Data_Selesai.csv");
    Service *ambilService = headServ;
    while (ambilService != NULL)
    {
        fileService << ambilService->modelMobil << ";" << ambilService->merekMobil << ";" << ambilService->deskripsiKendala << ";" << ambilService->namaMontir << ";" << ambilService->tanggalMasuk << ";" << ambilService->namaCus << endl;
        ambilService = ambilService->next;
    }
    fileService.close();

    ofstream fileAntrian("Data_Antrian.csv");
    Service *ambilAntrian = frontAntri;
    while (ambilAntrian != NULL)
    {
        fileAntrian << ambilAntrian->modelMobil << ";" << ambilAntrian->merekMobil << ";" << ambilAntrian->deskripsiKendala << ";" << ambilAntrian->namaMontir << ";" << ambilAntrian->tanggalMasuk << ";" << ambilAntrian->namaCus << endl;
        ambilAntrian = ambilAntrian->next;
    }
    fileAntrian.close();
}

void semuaServiceSingkat()
{
    cout << "\n====== Semua Service Singkat ======\n";
    Service *srv = frontAntri;
    if (srv == NULL)
    {
        cout << "Tidak ada antrian\n";
    }
    else
    {
        while (srv != NULL)
        {
            cout << "------------------\n";
            cout << "Mobil : " << srv->merekMobil << " " << srv->modelMobil << endl;
            cout << "Kendala : " << srv->deskripsiKendala << endl;
            cout << "Montir : " << srv->namaMontir << endl;
            cout << "Tanggal : " << srv->tanggalMasuk << endl;
            cout << "Nama Pelanggan : " << srv->namaCus << endl;
            Customer *cstmr = cekCustomer(srv->namaCus);
            if (cstmr)
                cout << "No Telp : " << cstmr->nomorTelepon << endl;
            srv = srv->next;
        }
    }
    cout << "\nPress any key to go back...";
    cin.get();
}

// MENU ADMIN //

void serviceBaru()
{
    string modelMobil, merekMobil, deskripsiKendala, namaMontir, tanggalMasuk, namaCus;
    cout << "\n====== New Service ======" << endl;
    cout << "Model Mobil: >";
    getline(cin, modelMobil);
    cout << "Merek Mobil: >";
    getline(cin, merekMobil);
    cout << "Kendala: >";
    getline(cin, deskripsiKendala);
    cout << "Montir: >";
    getline(cin, namaMontir);
    cout << "Tanggal Masuk: >";
    getline(cin, tanggalMasuk);
    cout << "Nama Pelanggan: >";
    getline(cin, namaCus);

    Customer *cek = cekCustomer(namaCus);
    if (cek == NULL)
    {
        string nomorTelepon, alamat, gender;
        int umur;
        cout << "Pelanggan baru, silahkan lengkapi data!" << endl;
        cout << "No Telp Pelanggan: >";
        getline(cin, nomorTelepon);
        cout << "Alamat: >";
        getline(cin, alamat);
        cout << "Umur: >";
        cin >> umur;
        cin.ignore();
        cout << "Gender: >";
        getline(cin, gender);
        tambahCustomer(namaCus, umur, gender, nomorTelepon, alamat);
        cout << "*Pelanggan baru telah terdaftar dan servis berhasil dicatat*" << endl;
    }
    else
        cout << "*Pelanggan sudah terdaftar dan servis berhasil dicatat*" << endl;

    tambahService(modelMobil, merekMobil, deskripsiKendala, namaMontir, tanggalMasuk, namaCus);
    simpanData();
    cout << "\nPress any key to go back...";
    cin.get();
}

void selesaikanPekerjaan()
{
    ifstream fileMontir("Data_Montir.csv");
    string daftarMontir[50];
    int jumlahMontir = 0;
    string line;
    while (getline(fileMontir, line) && jumlahMontir < 50)
    {
        if (!line.empty())
            daftarMontir[jumlahMontir++] = line;
    }
    fileMontir.close();

    string montirAktif[50];
    int adaMontir = 0;

    for (int i = 0; i < jumlahMontir; i++)
    {
        bool ada = false;
        Service *srv = frontAntri;
        while (srv != NULL)
        {
            if (srv->namaMontir == daftarMontir[i])
            {
                ada = true;
                break;
            }
            srv = srv->next;
        }

        if (ada)
        {
            montirAktif[adaMontir] = daftarMontir[i];
            adaMontir++;
        }
    }

    cout << "\n====== Jobs Done ======" << endl;
    if (adaMontir == 0)
        cout << "Tidak ada antrian." << endl;
    else
    {
        cout << "Pilih Montir!" << endl;
        for (int i = 0; i < adaMontir; i++)
        {
            cout << i + 1 << ". " << montirAktif[i] << endl;
        }

        int p;
        cout << "Pilihan : >";
        cin >> p;
        cin.ignore();

        if (p > 0 && p <= adaMontir)
        {
            string nama = montirAktif[p - 1];
            Service *srv = ambilServiceMontir(nama);

            if (srv != NULL)
            {
                cout << "\n====== Service ======" << endl;
                cout << "Model Mobil: " << srv->modelMobil << endl;
                cout << "Merek Mobil: " << srv->merekMobil << endl;
                cout << "Kendala: " << srv->deskripsiKendala << endl;
                cout << "Montir: " << srv->namaMontir << endl;
                cout << "Tanggal Masuk: " << srv->tanggalMasuk << endl;
                cout << "Nama Pelanggan: " << srv->namaCus << endl;

                Customer *cstmr = cekCustomer(srv->namaCus);
                if (cstmr)
                    cout << "No Telp Pelanggan: " << cstmr->nomorTelepon << endl;

                string konfirmasi;
                cout << "Apakah servis ini sudah selesai?(yes/no): ";
                getline(cin, konfirmasi);

                if (konfirmasi == "yes")
                {
                    selesaiService(srv);
                    simpanData();
                    cout << "*Servis selesai dan dipindahkan ke riwayat*" << endl;
                }
                else
                {
                    tambahService(srv->modelMobil, srv->merekMobil, srv->deskripsiKendala, srv->namaMontir, srv->tanggalMasuk, srv->namaCus);
                    delete srv;
                    cout << "*Servis belum selesai, dikembalikan ke antrian*" << endl;
                }
            }
        }
        else
            cout << "Pilihan tidak valid!";
    }
    cout << "\nPress any key to go back...";
    cin.get();
}

void riwayatKerjaMontir()
{
    ifstream fileMontir("Data_Montir.csv");
    string daftarMontir[50];
    int jumlahMontir = 0;
    string line;
    while (getline(fileMontir, line) && jumlahMontir < 50)
    {
        if (!line.empty())
            daftarMontir[jumlahMontir++] = line;
    }
    fileMontir.close();

    string montirAktif[50];
    int adaMontir = 0;

    for (int i = 0; i < jumlahMontir; i++)
    {
        bool ada = false;
        Service *lists[] = {frontAntri, headServ};
        for (int j = 0; j < 2; j++)
        {
            Service *srv = lists[j];
            while (srv)
            {
                if (srv->namaMontir == daftarMontir[i])
                {
                    ada = true;
                    break;
                }
                srv = srv->next;
            }
            if (ada)
                break;
        }
        if (ada)
        {
            montirAktif[adaMontir] = daftarMontir[i];
            adaMontir++;
        }
    }

    cout << "\n====== Riwayat Kerja Montir ======" << endl;
    if (adaMontir == 0)
    {
        cout << "Tidak ada montir yang memiliki pekerjaan." << endl;
    }
    else
    {
        cout << "Pilih Montir!" << endl;
        for (int i = 0; i < adaMontir; i++)
        {
            cout << i + 1 << ". " << montirAktif[i] << endl;
        }

        int p;
        cout << "Pilihan: ";
        cin >> p;
        cin.ignore();

        if (p > 0 && p <= adaMontir)
        {
            string dipilih = montirAktif[p - 1];
            cout << "\n====== " << dipilih << "'s Jobs ======" << endl;

            Service *lists[] = {frontAntri, headServ};
            for (int j = 0; j < 2; j++)
            {
                Service *srv = lists[j];
                while (srv)
                {
                    if (srv->namaMontir == dipilih)
                    {
                        cout << "Model Mobil: " << srv->modelMobil << endl;
                        cout << "Merek Mobil: " << srv->merekMobil << endl;
                        cout << "Kendala: " << srv->deskripsiKendala << endl;
                        cout << "Montir: " << srv->namaMontir << endl;
                        cout << "Nama Pelanggan: " << srv->namaCus << endl;
                        Customer *cstmr = cekCustomer(srv->namaCus);
                        if (cstmr)
                            cout << "No Telp Pelanggan: " << cstmr->nomorTelepon << endl;

                        cout << "-----------------------" << endl;
                    }
                    srv = srv->next;
                }
            }
        }
        else
            cout << "Pilihan tidak valid!" << endl;
    }
    cout << "\nPress any key to go back ...";
    cin.get();
}

void pelangganBaru()
{
    string nama, nomorTelepon, alamat, gender;
    int umur;
    cout << "\n====== Pelanggan Baru ======" << endl;
    cout << "Nama Pelanggan: >";
    getline(cin, nama);
    cout << "No Telp Pelanggan: >";
    getline(cin, nomorTelepon);
    cout << "Alamat: >";
    getline(cin, alamat);
    cout << "Umur: >";
    cin >> umur;
    cin.ignore();
    cout << "Gender: >";
    getline(cin, gender);
    tambahCustomer(nama, umur, gender, nomorTelepon, alamat);
    simpanData();
    cout << "*Pelanggan berhasil didaftarkan*" << endl;
    cin.get();
}

void tambahMontir()
{
    string namaMontirBaru;
    cout << "\n====== Tambah Montir Baru ======" << endl;
    cout << "Masukkan Nama Montir: >";
    getline(cin, namaMontirBaru);

    if (!namaMontirBaru.empty())
    {
        ofstream fileMontir("Data_Montir.csv", ios::app);
        fileMontir << namaMontirBaru << endl;
        fileMontir.close();
        cout << "*Montir " << namaMontirBaru << " berhasil ditambahkan*" << endl;
    }
    else
    {
        cout << "Nama tidak boleh kosong!" << endl;
    }
    cout << "\nPress any key to go back...";
    cin.get();
}

// MENU CUSTOMER //

void antrianAnda(string nama)
{
    cout << "\n====== All Services ======\n";
    Service *srv = frontAntri;
    bool ditemukan = false;

    while (srv != NULL)
    {
        if (srv->namaCus == nama)
        {
            cout << "\n------------------" << endl;
            cout << "Model Mobil : " << srv->modelMobil << endl;
            cout << "Merek Mobil : " << srv->merekMobil << endl;
            cout << "Kendala : " << srv->deskripsiKendala << endl;
            cout << "Montir : " << srv->namaMontir << endl;
            cout << "Nama Pelanggan : " << srv->namaCus << endl;
            Customer *cstmr = cekCustomer(srv->namaCus);
            if (cstmr)
                cout << "No Telp Pelanggan: " << cstmr->nomorTelepon << endl;
            cout << "------------------" << endl;
        }
        srv = srv->next;
    }
    cout << endl;

    srv = frontAntri;
    int posisi = 1;

    while (srv != NULL)
    {
        if (srv->namaCus == nama)
        {
            cout << "Servis " << srv->modelMobil << " Anda berada di antrian ke-" << posisi << endl;
            ditemukan = true;
        }
        srv = srv->next;
        posisi++;
    }
    if (!ditemukan)
        cout << "Anda tidak memiliki antrian aktif.";

    cout << "\nPress any key to go back...";
    cin.get();
}

void bookingServis(string nama)
{
    string modelMobil, merekMobil, deskripsiKendala, tanggalMasuk, k;
    cout << "\n====== New Service ======" << endl;
    cout << "Model Mobil: >";
    getline(cin, modelMobil);
    cout << "Merek Mobil: >";
    getline(cin, merekMobil);
    cout << "Kendala: >";
    getline(cin, deskripsiKendala);

    // cek mobil nya sama atau engga
    Service *srv = frontAntri;
    int posisi = 1;
    while (srv != NULL)
    {
        if (srv->namaCus == nama && srv->modelMobil == modelMobil && srv->merekMobil == merekMobil)
        {
            cout << "Mobil ini sudah dibengkel anda ingin menambahkan kendala ini kepada servis tersebut (yes/no): >";
            getline(cin, k);
            if (k == "yes")
            {
                srv->deskripsiKendala += " + " + deskripsiKendala;
                cout << "*Kendala sudah diupdate, nomor antrian anda adalah: " << posisi << "*" << endl;
                simpanData();
                cout << "\nPress any key to go back...";
                cin.get();
                return;
            }
        }
        srv = srv->next;
        posisi++;
    }

    ifstream fileMontir("Data_Montir.csv");
    string listMontir[50];
    int jumlahMontir = 0;
    string line;
    cout << "Pilih Montir:" << endl;
    while (getline(fileMontir, line) && jumlahMontir < 50)
    {
        if (!line.empty())
        {
            listMontir[jumlahMontir] = line;
            cout << jumlahMontir + 1 << ". " << listMontir[jumlahMontir] << endl;
            jumlahMontir++;
        }
    }
    fileMontir.close();

    int p;
    cout << "Pilihan: >";
    cin >> p;
    cin.ignore();
    string montir = listMontir[p - 1];

    cout << "Tanggal: >";
    getline(cin, tanggalMasuk);

    tambahService(modelMobil, merekMobil, deskripsiKendala, montir, tanggalMasuk, nama);
    simpanData();
    cout << "*Booking berhasil ditambahkan ke antrian*\n";
    cout << "\nPress any key to go back...";
    cin.get();
}

void batalkanServis(string nama)
{
    cout << "\n====== Cancel Service ======" << endl;
    Service *srv = frontAntri;
    Service *serviceUser[50];
    int jumlahService = 0;

    while (srv != NULL)
    {
        if (srv->namaCus == nama)
        {
            serviceUser[jumlahService] = srv;
            cout << jumlahService + 1 << ". Servis:" << endl;
            cout << "Model Mobil: " << srv->modelMobil << endl;
            cout << "Merek Mobil: " << srv->merekMobil << endl;
            cout << "Kendala: " << srv->deskripsiKendala << endl;
            cout << "Montir: " << srv->namaMontir << endl;
            jumlahService++;
        }
        srv = srv->next;
    }

    if (jumlahService == 0)
    {
        cout << "Tidak ada booking yang bisa dibatalkan.\n";
        cin.get();
        return;
    }

    int pil;
    cout << "Pilih Mobil yang ingin dibatalkan: >";
    cin >> pil;
    cin.ignore();

    if (pil > 0 && pil <= jumlahService)
    {
        Service *batal = serviceUser[pil - 1];
        Service *srv = frontAntri;
        Service *prev = NULL;

        while (srv != NULL)
        {
            if (srv == batal)
            {
                if (prev == NULL)
                    frontAntri = srv->next;
                else
                    prev->next = srv->next;
                if (srv == rearAntri)
                    rearAntri = prev;

                srv->next = NULL;
                pushBatal(srv);
                cout << "*Servis " << srv->modelMobil << " telah dibatalkan*\n";
                simpanData();
                break;
            }
            prev = srv;
            srv = srv->next;
        }
    }
    cout << "Press any key to go back...";
    cin.get();
}

void undoPembatalan()
{
    Service *srv = popBatal();
    if (srv != NULL)
    {
        cout << "\n====== Booking Kembali Service ======" << endl;
        cout << "Model Mobil: " << srv->modelMobil << endl;
        cout << "Merek Mobil: " << srv->merekMobil << endl;
        cout << "Kendala: " << srv->deskripsiKendala << endl;
        cout << "Montir: " << srv->namaMontir << endl;

        string pilih, tanggalBaru;
        cout << "Apakah anda ingin membooking kembali servis ini? (yes/no): >";
        getline(cin, pilih);

        if (pilih == "yes")
        {
            cout << "Apakah ingin di reschedule? input (-) jika tidak" << endl;
            cout << "Tanggal Lama: " << srv->tanggalMasuk << endl;
            cout << "Tanggal Baru: >";
            getline(cin, tanggalBaru);

            if (tanggalBaru != "-")
            {
                srv->tanggalMasuk = tanggalBaru;
            }

            tambahService(srv->modelMobil, srv->merekMobil, srv->deskripsiKendala, srv->namaMontir, srv->tanggalMasuk, srv->namaCus);
            delete srv;
            simpanData();
            cout << "*Servis " << srv->modelMobil << " telah dibooking kembali*" << endl;
        }
        else
        {
            pushBatal(srv);
        }
    }
    else
    {
        cout << "Tidak ada data pembatalan untuk di-undo.\n";
    }
    cout << "Press any key to go back...";
    cin.get();
}

void riwayatServisAnda(string nama)
{
    cout << "\n--- Riwayat Servis Selesai ---\n";
    Service *srv = headServ;
    bool ada = false;
    while (srv != NULL)
    {
        if (srv->namaCus == nama)
        {
            cout << "Model Mobil: " << srv->modelMobil << endl;
            cout << "Merek Mobil: " << srv->merekMobil << endl;
            cout << "Kendala: " << srv->deskripsiKendala << endl;
            cout << "Montir: " << srv->namaMontir << endl;
            cout << "Tanggal Masuk: " << srv->tanggalMasuk << endl;
            ada = true;
        }
        srv = srv->next;
    }
    if (!ada)
        cout << "Belum ada riwayat servis.\n";
    cout << "\nPress any key to go back...";
    cin.get();
}

int main()
{
    bacaData();
    string nama, noTelp, c, d;

    while (true)
    {
        cout << "\n====== Welcome To Garasi Suby ======" << endl
             << endl;
        cout << "Masukkan nama & Nomor Telepon" << endl
             << endl;
        cout << "Nama: ";
        getline(cin, nama);

        if (nama == "adminacces8008")
        {
            while (true)
            {
                cout << "\n====== Welcome to Lognuts ======" << endl;
                cout << "Pilih Menu!" << endl
                     << endl;
                cout << "1. Servis" << endl;
                cout << "2. Pelanggan Baru" << endl;
                cout << "3. Montir Baru" << endl;
                cout << "4. Keluar" << endl;
                cout << "Pilihan: ";
                getline(cin, c);

                if (c == "1")
                {
                    cout << "\n====== Servis Menu ======" << endl;
                    cout << "1. Semua Servis Singkat" << endl;
                    cout << "2. Servis Baru" << endl;
                    cout << "3. Selesaikan Pekerjaan" << endl;
                    cout << "4. Riwayat Kerja Montir" << endl;
                    cout << "Pilihan: ";
                    getline(cin, c);

                    if (c == "1")
                        semuaServiceSingkat();
                    else if (c == "2")
                        serviceBaru();
                    else if (c == "3")
                        selesaikanPekerjaan();
                    else if (c == "4")
                        riwayatKerjaMontir();
                }
                else if (c == "2")
                    pelangganBaru();
                else if (c == "3")
                    tambahMontir();
                else if (c == "4")
                    break;
            }
        }
        else
        {
            Customer *cstmr = cekCustomer(nama);
            if (cstmr == NULL)
                cout << "Nama anda belum terdaftar" << endl;
            else
            {
                cout << "No Telp: ";
                getline(cin, noTelp);

                if (cstmr->nomorTelepon != noTelp)
                    cout << "Nomor HP anda salah" << endl;
                else
                {
                    while (true)
                    {
                        cout << "\n====== Welcome " << nama << " ======" << endl
                             << endl;
                        cout << "Pilih menu: " << endl;
                        cout << "1. Antrian Anda" << endl;
                        cout << "2. Booking Servis" << endl;
                        cout << "3. Batalkan Servis" << endl;
                        cout << "4. Undo Pembatalan" << endl;
                        cout << "5. Riwayat Servis" << endl;
                        cout << "6. Keluar" << endl
                             << endl;
                        cout << "Pilihan: ";
                        getline(cin, d);

                        if (d == "1")
                            antrianAnda(nama);
                        else if (d == "2")
                            bookingServis(nama);
                        else if (d == "3")
                            batalkanServis(nama);
                        else if (d == "4")
                            undoPembatalan();
                        else if (d == "5")
                            riwayatServisAnda(nama);
                        else if (d == "6")
                            break;
                    }
                }
            }
        }
    }
    return 0;
}