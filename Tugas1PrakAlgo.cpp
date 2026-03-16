#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;
int jmlRoti = 0;
bool found;
int z;
char idroti[30];
int jmlBorong;
char cariRoti[30];
int c = 0;

struct rotiEnak{
	char namaRoti[30];
	int harga, stok;
	char id[30];
};

rotiEnak roti[50];

//Void menu karyawan
void menu1karyawan(){
	cout << "Masukkan jumlah data roti : "; cin >> z;
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "a");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	jmlRoti += z;
	for(int a = jmlRoti - z; a < z; a++){
		cout << "ID roti : "; cin >> roti[a].id;
		cout << "Nama roti : "; cin >> roti[a].namaRoti;
		cout << "Harga roti : "; cin >> roti[a].harga;
		cout << "Stok roti : "; cin >> roti[a].stok;
		cout << endl;
		
		fprintf(tunjuk, "%s %s %d %d\n", roti[a].id, roti[a].namaRoti, roti[a].harga, roti[a].stok);
	}
	fclose(tunjuk);
}

void quicksort(int low, int high){
    int i = low;
    int j = high;
    int pivot = roti[(low + high) / 2].harga;
    while(i <= j){
        while(roti[i].harga > pivot){
            i++;
        }
        while(roti[j].harga < pivot){
            j--;
        }
        if(i <= j){
            swap(roti[i], roti[j]);
            i++;
            j--;
        }
    }

    if(low < j)
        quicksort(low, j);
    if(i < high)
        quicksort(i, high);
}

void menu2karyawan(){
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "r");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	int x = 0;
	while(fscanf(tunjuk, "%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
		x++;
	}
	jmlRoti = x;
	
	int pilMetod;
	cout << "Jumlah data roti : " << jmlRoti << endl;
	cout << "Pilih metode lihat : " << endl;
	cout << "1. Ascending" << endl;
	cout << "2. Descending" << endl;
	cout << "Masukkan metode : "; cin >> pilMetod;
	cout << endl;
	
	if(pilMetod == 1){
		for(int i = 0; i < jmlRoti-1; i++){
			for(int j = 0; j < jmlRoti-i-1; j++){
				if(roti[j].harga > roti[j+1].harga){
					swap(roti[j], roti[j+1]);
				}
			}
		}
		
		for(int b = 0; b < jmlRoti; b++){
			cout << "ID roti : " << roti[b].id << endl;
			cout << "Nama roti : " << roti[b].namaRoti << endl;
			cout << "Harga roti : " << roti[b].harga << endl;
			cout << "Stok roti : " << roti[b].stok << endl;
			cout << endl;
		}
	}else if(pilMetod == 2){
		quicksort(0, jmlRoti - 1);
		for(int b = 0; b < jmlRoti; b++){
			cout << "ID roti : " << roti[b].id << endl;
			cout << "Nama roti : " << roti[b].namaRoti << endl;
			cout << "Harga roti : " << roti[b].harga << endl;
			cout << "Stok roti : " << roti[b].stok << endl;
			cout << endl;
		}
	}else{
		cout << "Pilihan anda tidak valid!" << endl;
	}
	
	fclose(tunjuk);
}

void menu3karyawan(){
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "r");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	int x = 0;
    while(fscanf(tunjuk,"%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
        x++;
    }

    jmlRoti = x;
    fclose(tunjuk);

    char masukid[30];
    bool ketemu = false;

    cout << "Jumlah data roti: " << jmlRoti << endl;
    cout << "Masukkan ID roti yang ingin di edit: ";
    cin >> masukid;

    for(int i = 0; i < jmlRoti; i++){
        if(strcmp(roti[i].id, masukid) == 0){
            ketemu = true;
            cout << "Data ditemukan!" << endl;
            cout << "====================" << endl;
            cout << "     Data Lama :    " << endl;
            cout << "====================" << endl;
            cout << "Nama Roti : " << roti[i].namaRoti << endl;
            cout << "Harga Roti : " << roti[i].harga << endl;
            cout << "Stok Roti : " << roti[i].stok << endl;
            cout << "====================" << endl;
            cout << "     Data Baru :    " << endl;
            cout << "====================" << endl;
            cin.ignore();
            cout << "Nama Roti : "; cin.getline(roti[i].namaRoti, 50);
            cout << "Harga Roti : "; cin >> roti[i].harga;
            cout << "Stok Roti : "; cin >> roti[i].stok;
            break;
        }
    }
    if(!ketemu){
        cout << "Data tidak ditemukan!" << endl;
        return;
    }

    tunjuk = fopen("roti.txt","w");
    for(int i = 0; i < jmlRoti; i++){
        fprintf(tunjuk,"%s %s %d %d\n", roti[i].id, roti[i].namaRoti, roti[i].harga, roti[i].stok);
    }
    fclose(tunjuk);
    cout << endl;
    cout << "Data roti berhasil diperbarui" << endl;
}

//Void menu pembeli
void menu1buyer(){
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "r");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	int pilMethod2;
	cout << "================================" << endl;
	cout << "Jumlah data : " << jmlRoti << endl;
	cout << "Pilih metode lihat : " << endl;
	cout << "1. Ascending" << endl;
	cout << "2. Descending" << endl;
	cout << "Masukkan metode pilihan : "; cin >> pilMethod2;
	cout << "================================" << endl;
	cout << endl;
	
	int x = 0;
	while(fscanf(tunjuk, "%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
		x++;
	}
	jmlRoti = x;
	fclose(tunjuk);
	if(pilMethod2 == 1){
		for(int i = 0; i < jmlRoti-1; i++){
			for(int j = 0; j < jmlRoti-i-1; j++){
				if(roti[j].harga > roti[j+1].harga){
					swap(roti[j], roti[j+1]);
				}
			}
		}
		
		for(int b = 0; b < jmlRoti; b++){
			cout << "ID roti : " << roti[b].id << endl;
			cout << "Nama roti : " << roti[b].namaRoti << endl;
			cout << "Harga roti : " << roti[b].harga << endl;
			cout << "Stok roti : " << roti[b].stok << endl;
			cout << endl;
		}
	}else if(pilMethod2 == 2){
		quicksort(0, jmlRoti - 1);
		for(int b = 0; b < jmlRoti; b++){
			cout << "ID roti : " << roti[b].id << endl;
			cout << "Nama roti : " << roti[b].namaRoti << endl;
			cout << "Harga roti : " << roti[b].harga << endl;
			cout << "Stok roti : " << roti[b].stok << endl;
			cout << endl;
		}
	}else{
		cout << "Pilihan anda tidak valid!" << endl;
	}
	
	tunjuk = fopen("roti.txt", "r");
	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	x = 0;
	while(fscanf(tunjuk, "%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
		x++;
	}
	
	cout << endl;
    cout << "Masukkan id roti yang ingin dibeli : "; cin >> idroti;
    cout << "Masukkan jumlah beli : "; cin >> jmlBorong;
    cout << endl;
    cout << "Pembelian berhasil! Silahkan pilih menu invoice (3) untuk mencetak struk." << endl;
    fclose(tunjuk);
}

void menu2buyer(){
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "r");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	
	int pilMethod3;
	cout << "================================" << endl;
	cout << "Jumlah data roti : " << jmlRoti << endl;
	cout << "Pilih metode lihat : " << endl;
	cout << "1. Sequential" << endl;
	cout << "2. Binary" << endl;
	cout << "Masukkan metode yang dipilih : "; cin >> pilMethod3;
	cout << "================================" << endl;
	
	int x = 0;
	while(fscanf(tunjuk, "%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
		x++;
	}
	
	jmlRoti = x;
	for(int b = 0; b < jmlRoti; b++){
			cout << "ID roti : " << roti[b].id << endl;
			cout << "Nama roti : " << roti[b].namaRoti << endl;
			cout << "Harga roti : " << roti[b].harga << endl;
			cout << "Stok roti : " << roti[b].stok << endl;
			cout << endl;
		}
	
	if(pilMethod3 == 1){
		cout << "Masukkan nama roti yang ingin dicari : ";
		cin >> cariRoti;
		found = false;
		int c = 0;

		while((c < x) && (!found)){
			if(strcmp(roti[c].namaRoti, cariRoti) == 0){
				found = true;
			}else{
				c++;
			}
		}
		if(found){
			cout << "================================" << endl;
			cout << "Roti ditemukan" << endl;
			cout << "=================================" << endl;
			cout << "Nama : " << roti[c].namaRoti << endl;
			cout << "Harga : " << roti[c].harga << endl;
			cout << "Stok : " << roti[c].stok << endl;
			cout << "=================================" << endl;
		}
	}else if(pilMethod3 == 2){
		int kiri = 0;
		int kanan = x - 1;
		bool ketemu = false;
		
		cout << "Masukkan nama roti yang ingin dicari : ";
		cin >> cariRoti;

		while(kiri <= kanan){
			int tengah = (kiri + kanan)/2;

			if(strcmp(roti[tengah].namaRoti, cariRoti) == 0){
				cout << "Data ditemukan" << endl;
				cout << "ID : " << roti[tengah].id << endl;
				cout << "Nama Roti : " << roti[tengah].namaRoti << endl;
				cout << "Harga : " << roti[tengah].harga << endl;
				cout << "Stok : " << roti[tengah].stok << endl;
				ketemu = true;
				break;
			}else if(strcmp(roti[tengah].namaRoti, cariRoti) < 0){
				kiri = tengah + 1;
			}else{
				kanan = tengah - 1;
			}
		}

		if(!ketemu){
			cout<<"Data tidak ditemukan"<<endl;
		}
	}else{
		cout << "Roti yang ada cari tidak tersedia." << endl;
	}
}

void menu3buyer(){
	FILE *tunjuk;
	tunjuk = fopen("roti.txt", "r");

	if(tunjuk == NULL){
		cout << "ERROR OPENING DATA" <<endl;
		exit(1);
	}
	int x = 0;
	while(fscanf(tunjuk, "%s %s %d %d", roti[x].id, roti[x].namaRoti, &roti[x].harga, &roti[x].stok) != EOF){
		x++;
	}
	fclose(tunjuk);
	
	bool ketemu1 = false;
	for(int i = 0; i < x; i++){
        if(strcmp(roti[i].id, idroti) == 0){
            ketemu1 = true;
            int total = roti[i].harga * jmlBorong;
            cout << endl;
            cout << "======== STRUK PEMBELIAN =======" << endl;
            cout << "Nama Roti : " << roti[i].namaRoti << endl;
            cout << "Harga : " << roti[i].harga << endl;
            cout << "Jumlah : "<< jmlBorong << endl;
            cout << "Total : " << total << endl;
            cout << "===============================" << endl;
            break;
        }
    }
}

int main() {
	//Menu utama
	int menuPil;
	cout << "=============================" << endl;
	cout << " WELCOME TO WARM LOAF BAKERY " << endl;
	cout << "=============================" << endl;
	cout << "1. Masuk sebagai karyawan" << endl;
	cout << "2. Masuk sebagai pembeli" << endl;
	cout << "Masukkan menu pilihan : "; cin >> menuPil;
	
	string usn, pw;
	char pilihan;
	//Login karyawan
	if(menuPil == 1){
		cout << "================================" << endl;
		cout << "         Halo Karyawan!         " << endl;
		cout << "Silahkan login untuk melanjutkan" << endl;
		cout << "================================" << endl;
		cout << "Masukkan Username : "; cin >> usn;
		cout << "Masukkan Password : "; cin >> pw;
		if(usn == "bakso" && pw == "1234"){
			//Tampilan menu karyawan
			do{
				int menuPil2;
				cout << "================================" << endl;
				cout << "         WELCOME BAKER!         " << endl;
				cout << "================================" << endl;
				cout << "1. Tambah menu roti" << endl;
				cout << "2. Lihat menu roti" << endl;
				cout << "3. Edit menu roti" << endl;
				cout << "4. Logout" << endl;
				cout << "Masukkan menu pilihan : "; cin >> menuPil2;
				
				switch(menuPil2){
					case 1 : menu1karyawan(); break;
					case 2 : menu2karyawan(); break;
					case 3 : menu3karyawan(); break;
					case 4 : cout << "Terima kasih Baker, selamat beristirahat!" << endl; return 0;
					default : cout << "Pilihan anda tidak valid" << endl;
				}
				cout << "Apakah anda ingin melanjutkan program? (y/n) : ";
				cin >> pilihan;
			}while (pilihan == 'y' || pilihan == 'Y');
		}
	} else if(menuPil == 2){
		//Tampilan menu pembeli
		int menuPil3;
		do{
			cout << "================================" << endl;
			cout << "         WELCOME BUYER!         " << endl;
			cout << "================================" << endl;
			cout << "1. Cari roti" << endl;
			cout << "2. Beli roti" << endl;
			cout << "3. Invoice roti" << endl;
			cout << "4. Logout" << endl;
			cout << "Masukkan menu pilihan : "; cin >> menuPil3;
			
			switch(menuPil3){
					case 1 : menu2buyer(); break;
					case 2 : menu1buyer(); break;
					case 3 : menu3buyer(); break;
					case 4 : cout << "Terima kasih telah berbelanja ditoko kami!" << endl; return 0;
					default : cout << "Pilihan anda tidak valid" << endl;
				}
				cout << "Apakah anda ingin melanjutkan program? (y/n) : ";
				cin >> pilihan;
		}while (pilihan == 'y' || pilihan == 'Y');
	}

}
