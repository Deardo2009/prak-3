#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>

using namespace std;

struct Customer{
    string id_customer;
    string nama;
    string nomor_telp;
    Customer *prev=NULL,*next=NULL;
};

Customer *headCust=NULL,*tailCust=NULL;
int totalCustomers=0;

struct Service{
    string id_service;
    string id_customer;
    string model_mobil;
    string merek_mobil;
    string deskripsi_kendala;
    string nama_montir;
    string tanggal_masuk;
    Service *prev=NULL,*next=NULL;
};

Service *headPending=NULL,*tailPending=NULL;
Service *headDone=NULL,*tailDone=NULL;

int totalServices=0;

/* STACK CANCEL */
Service *topCancel=NULL;

vector<string> daftarMontir;

/* LOAD MONTIR DARI FILE */
void loadMontir(){
    ifstream file("montir.csv");
    string nama;

    while(getline(file,nama)){
        daftarMontir.push_back(nama);
    }

    file.close();
}

/* SAVE MONTIR KE FILE */
void saveMontir(){
    ofstream file("montir.csv");

    for(string m : daftarMontir){
        file<<m<<endl;
    }

    file.close();
}

/* SAVE SERVICE KE CSV */
void saveService(){

    ofstream file("service.csv");

    Service *scanner=headPending;

    while(scanner){

        file<<scanner->id_service<<","
            <<scanner->model_mobil<<","
            <<scanner->merek_mobil<<","
            <<scanner->deskripsi_kendala<<","
            <<scanner->nama_montir<<","
            <<scanner->tanggal_masuk<<endl;

        scanner=scanner->next;
    }

    file.close();
}

/* LOAD SERVICE DARI CSV */
void loadService(){

    ifstream file("service.csv");

    string line;

    while(getline(file,line)){

        Service s;

        stringstream ss(line);

        getline(ss,s.id_service,',');
        getline(ss,s.model_mobil,',');
        getline(ss,s.merek_mobil,',');
        getline(ss,s.deskripsi_kendala,',');
        getline(ss,s.nama_montir,',');
        getline(ss,s.tanggal_masuk,',');

        Service *baru=new Service(s);

        if(!headPending){
            headPending=tailPending=baru;
        }
        else{
            tailPending->next=baru;
            baru->prev=tailPending;
            tailPending=baru;
        }

        totalServices++;
    }

    file.close();
}

/* ID GENERATOR */
string buatId(string prefix,int nomor){
    if(nomor<10) return prefix+"00"+to_string(nomor);
    else if(nomor<100) return prefix+"0"+to_string(nomor);
    else return prefix+to_string(nomor);
}

/* TANGGAL */
string ambilTanggal(){
    time_t now=time(0);
    tm *ltm=localtime(&now);

    return to_string(ltm->tm_mday)+"-"+
           to_string(1+ltm->tm_mon)+"-"+
           to_string(1900+ltm->tm_year);
}

/* ENQUEUE SERVICE */
void enqueue_service(Service s){
    Service *baru=new Service(s);

    if(!headPending){
        headPending=tailPending=baru;
    }else{
        tailPending->next=baru;
        baru->prev=tailPending;
        tailPending=baru;
    }

    totalServices++;

    saveService();
}

/* SERVICE SELESAI */
void selesai_pekerjaan(){
    if(!headPending){
        cout<<"Tidak ada servis\n";
        return;
    }

    Service *temp=headPending;

    headPending=headPending->next;

    if(headPending) headPending->prev=NULL;
    else tailPending=NULL;

    temp->next=NULL;

    if(!headDone){
        headDone=tailDone=temp;
    }else{
        temp->next=headDone;
        headDone->prev=temp;
        headDone=temp;
    }

    saveService();

    cout<<"Servis selesai\n";
}

/* STACK PUSH CANCEL */
void push_cancel(Service *data){
    data->next=topCancel;
    topCancel=data;
}

/* STACK POP CANCEL */
Service* pop_cancel(){
    if(!topCancel) return NULL;

    Service *temp=topCancel;
    topCancel=topCancel->next;
    temp->next=NULL;

    return temp;
}

/* BATALKAN SERVICE */
void cancel_service(){
    if(!headPending){
        cout<<"Tidak ada service\n";
        return;
    }

    Service *scanner=headPending;
    int i=1;

    while(scanner){
        cout<<i<<". "<<scanner->merek_mobil<<" "<<scanner->model_mobil<<endl;
        scanner=scanner->next;
        i++;
    }

    int pilih;
    cout<<"Pilih servis dibatalkan: ";
    cin>>pilih;

    scanner=headPending;
    int idx=1;

    while(scanner && idx<pilih){
        scanner=scanner->next;
        idx++;
    }

    if(!scanner) return;

    if(scanner==headPending){
        headPending=headPending->next;
        if(headPending) headPending->prev=NULL;
    }else if(scanner==tailPending){
        tailPending=tailPending->prev;
        tailPending->next=NULL;
    }else{
        scanner->prev->next=scanner->next;
        scanner->next->prev=scanner->prev;
    }

    push_cancel(scanner);

    saveService();

    cout<<"Servis dibatalkan\n";
}

/* UNDO CANCEL */
void undo_cancel(){
    Service *data=pop_cancel();

    if(!data){
        cout<<"Tidak ada pembatalan\n";
        return;
    }

    cout<<"Booking kembali servis "<<data->model_mobil<<" ? (yes/no): ";
    string pilih;
    cin>>pilih;

    if(pilih=="yes"){
        enqueue_service(*data);
        cout<<"Servis kembali ke antrian\n";
    }
}

/* SEMUA SERVICE */
void semua_service(){
    Service *scanner=headPending;

    if(!scanner){
        cout<<"Kosong\n";
        return;
    }

    while(scanner){
        cout<<"Mobil : "<<scanner->merek_mobil<<" "<<scanner->model_mobil<<endl;
        cout<<"Montir : "<<scanner->nama_montir<<endl;
        cout<<"Tanggal : "<<scanner->tanggal_masuk<<endl;
        cout<<"-------------------\n";

        scanner=scanner->next;
    }
}

/* RIWAYAT */
void riwayat_service(){
    Service *scanner=headDone;

    if(!scanner){
        cout<<"Belum ada\n";
        return;
    }

    while(scanner){
        cout<<scanner->merek_mobil<<" "<<scanner->model_mobil<<endl;
        scanner=scanner->next;
    }
}

/* TAMBAH MONTIR */
void tambah_montir(){
    string nama;

    cin.ignore(numeric_limits<streamsize>::max(),'\n');

    cout<<"Nama montir baru: ";
    getline(cin,nama);

    for(string m:daftarMontir){
        if(m==nama){
            cout<<"Montir sudah ada\n";
            return;
        }
    }

    daftarMontir.push_back(nama);

    saveMontir();

    cout<<"Montir berhasil ditambahkan\n";
}

/* SERVICE BARU */
void service_baru(string namaCustomer,string telp){
    Service s;

    cin.ignore(numeric_limits<streamsize>::max(),'\n');

    cout<<"Model Mobil: ";
    getline(cin,s.model_mobil);

    cout<<"Merek Mobil: ";
    getline(cin,s.merek_mobil);

    cout<<"Kendala: ";
    getline(cin,s.deskripsi_kendala);

    if(daftarMontir.empty()){
        cout<<"Belum ada montir terdaftar!\n";
        cout<<"Admin harus menambahkan montir terlebih dahulu.\n";
        return;
    }

    cout<<"\nPilih Montir\n";

    for(int i=0;i<daftarMontir.size();i++){
        cout<<i+1<<". "<<daftarMontir[i]<<endl;
    }

    int pilih;
    cout<<"Pilihan: ";
    cin>>pilih;

    while(pilih<1 || pilih>daftarMontir.size()){
        cout<<"Pilihan tidak valid, pilih lagi: ";
        cin>>pilih;
    }

    s.nama_montir=daftarMontir[pilih-1];
    s.tanggal_masuk=ambilTanggal();
    s.id_service=buatId("S",totalServices+1);

    enqueue_service(s);

    cout<<"Servis tercatat\n";
}

/* MENU CUSTOMER */
void menu_customer(string nama,string telp){
    int pilih;

    do{
        cout<<"\n===== Welcome "<<nama<<" =====\n";
        cout<<"1. Antrian Anda\n";
        cout<<"2. Booking Servis\n";
        cout<<"3. Batalkan Servis\n";
        cout<<"4. Undo Pembatalan\n";
        cout<<"5. Riwayat Servis\n";
        cout<<"6. Keluar\n";
        cout<<"Pilihan: ";
        cin>>pilih;

        switch(pilih){

            case 1:
            semua_service();
            break;

            case 2:
            service_baru(nama,telp);
            break;

            case 3:
            cancel_service();
            break;

            case 4:
            undo_cancel();
            break;

            case 5:
            riwayat_service();
            break;

        }

    }while(pilih!=6);
}

/* MENU ADMIN */
void menu_admin(){
    int pilih;

    do{
        cout<<"\n===== MENU ADMIN =====\n";
        cout<<"1. Lihat Service\n";
        cout<<"2. Selesaikan Service\n";
        cout<<"3. Riwayat\n";
        cout<<"4. Montir Baru\n";
        cout<<"0. Keluar\n";
        cout<<"Pilihan: ";
        cin>>pilih;

        switch(pilih){

            case 1:
            semua_service();
            break;

            case 2:
            selesai_pekerjaan();
            break;

            case 3:
            riwayat_service();
            break;

            case 4:
            tambah_montir();
            break;

        }

    }while(pilih!=0);
}

int main(){

    loadMontir();
    loadService();

    string nama,telp;

    cout<<"====== Welcome To Garasi Suby ======\n";
    cout<<"Nama: ";
    getline(cin,nama);

    if(nama=="adminacces8008"){
        menu_admin();
        return 0;
    }

    cout<<"No Telp: ";
    getline(cin,telp);

    menu_customer(nama,telp);

}