#include <iostream> // ARSAPUTRA RANDRIO 25_565962_TK_63842
#include <string>
#include <cmath>
#include <iomanip>
#include <limits> // Untuk std::numeric_limits

// Menggunakan namespace std agar kode lebih ringkas
using namespace std;

// =======================================================
// CLASS 1: UserProfile
// Digunakan untuk menyimpan data pengguna (F-01 dan F-03)
// =======================================================

class UserProfile {
private:
    string name;
    float beratBadan;      // BB (kg)
    float tinggiBadan;     // TB (cm)
    int usia;              // Usia (tahun)
    char jenisKelamin;     // 'P' atau 'W'
    float targetBB;        // Target Berat Badan (kg)

public:
    // Constructor
    UserProfile() : beratBadan(0.0), tinggiBadan(0.0), usia(0), jenisKelamin('N'), targetBB(0.0) {}

    // F-01: Input Data
    void inputData() {
        cout << "\n--- Input Body Profile ---\n";
        cin.ignore();
        cout << "Masukkan Nama Anda: ";
        getline(cin, name);
        
        cout << "Masukkan Berat Badan (kg): ";
        cin >> beratBadan;
        
        cout << "Masukkan Tinggi Badan (cm): ";
        cin >> tinggiBadan;
        
        cout << "Masukkan Usia (tahun): ";
        cin >> usia;
        
        cout << "Masukkan Jenis Kelamin (P/W): ";
        cin >> jenisKelamin;
        jenisKelamin = toupper(jenisKelamin); // Konversi ke huruf besar
        
        cout << "\n[Profile berhasil diperbarui]\n";
    }

    // F-04: Reset Data
    void resetData() {
        name = "";
        beratBadan = 0.0;
        tinggiBadan = 0.0;
        usia = 0;
        jenisKelamin = 'N';
        targetBB = 0.0;
        cout << "\n[Semua data profil telah di-reset!]\n";
    }

    // Tampilkan Profile (Pelengkap)
    void displayProfile() const {
        cout << "\n--- Body Profile ---\n";
        if (name.empty() || usia == 0) {
            cout << "Data profil belum diisi.\n";
            return;
        }
        cout << "Nama: " << name << endl;
        cout << "Berat Badan: " << beratBadan << " kg" << endl;
        cout << "Tinggi Badan: " << tinggiBadan << " cm" << endl;
        cout << "Usia: " << usia << " tahun" << endl;
        cout << "Jenis Kelamin: " << (jenisKelamin == 'P' ? "Pria" : "Wanita") << endl;
        if (targetBB > 0) {
            cout << "Target BB: " << targetBB << " kg" << endl;
        }
    }

    // Setter for Target BB
    void setTargetBB(float target) {
        targetBB = target;
    }

    // Getter methods
    float getBB() const { return beratBadan; }
    float getTB() const { return tinggiBadan; }
    int getUsia() const { return usia; }
    char getJK() const { return jenisKelamin; }
    float getTargetBB() const { return targetBB; }
};

// =======================================================
// CLASS 2: CalorieCalculator
// Digunakan untuk semua perhitungan kalori (F-02 dan F-03)
// =======================================================

class CalorieCalculator {
private:
    const float KALORI_PER_KG = 7700.0;
    const float DEFISIT_HARIAN = 500.0; // Defisit/Surplus kalori standar

    // Sub-fungsi: Hitung BMR (Mifflin-St Jeor)
    float hitungBMR(float bb, float tb, int usia, char jenisKelamin) const {
        if (jenisKelamin == 'P') {
            // Pria: (10 * BB) + (6.25 * TB) - (5 * Usia) + 5
            return (10 * bb) + (6.25 * tb) - (5 * usia) + 5;
        } else if (jenisKelamin == 'W') {
            // Wanita: (10 * BB) + (6.25 * TB) - (5 * Usia) - 161
            return (10 * bb) + (6.25 * tb) - (5 * usia) - 161;
        }
        return 0.0;
    }

public:
    // F-02: Hitung TDEE
    float hitungTDEE(const UserProfile& user, float faktorAktivitas) const {
        float bmr = hitungBMR(user.getBB(), user.getTB(), user.getUsia(), user.getJK());
        return bmr * faktorAktivitas;
    }

    // F-03: Hitung My Goals
    void hitungMyGoals(const UserProfile& user, float tdee) const {
        float bbSaatIni = user.getBB();
        float targetBB = user.getTargetBB();

        if (targetBB <= 0 || user.getUsia() == 0) {
            cout << "Target Berat Badan atau Profil Pengguna belum diatur.\n";
            return;
        }

        float selisihBB = targetBB - bbSaatIni;
        float totalKaloriTarget = abs(selisihBB) * KALORI_PER_KG;

        float kaloriTarget;
        if (selisihBB < 0) { // Ingin Turun Berat Badan
            kaloriTarget = tdee - DEFISIT_HARIAN;
        } else { // Ingin Naik Berat Badan
            kaloriTarget = tdee + DEFISIT_HARIAN;
        }
        
        // Hitung Estimasi Waktu
        float estimasiHari = totalKaloriTarget / DEFISIT_HARIAN;
        float estimasiMinggu = estimasiHari / 7.0;

        cout << "\n--- Hasil Perhitungan My Goals ---\n";
        cout << fixed << setprecision(1);
        cout << "Target Berat Badan: " << targetBB << " kg" << endl;

        if (selisihBB < 0) {
            cout << "Target: Turun " << abs(selisihBB) << " kg" << endl;
            cout << "Kalori Harian yang Disarankan: " << kaloriTarget << " kalori (Defisit " << DEFISIT_HARIAN << ")" << endl;
        } else {
            cout << "Target: Naik " << selisihBB << " kg" << endl;
            cout << "Kalori Harian yang Disarankan: " << kaloriTarget << " kalori (Surplus " << DEFISIT_HARIAN << ")" << endl;
        }

        cout << fixed << setprecision(2);
        cout << "Estimasi Waktu: " << estimasiMinggu << " minggu" << endl;
    }
};

// =======================================================
// FUNGSI CONTROLLER & MAIN
// =======================================================

void displayMenu() {
    cout << "\n====================================\n";
    cout << "        KALORIKU      \n";
    cout << "====================================\n";
    cout << "Pilih menu:\n";
    cout << "1. Input Body Profile (F-01)\n";
    cout << "2. Hitung Kalori Harian (F-02)\n";
    cout << "3. Atur My Goals & Estimasi (F-03)\n";
    cout << "4. Tampilkan Profile\n";
    cout << "5. Reset Data (F-04)\n";
    cout << "0. Keluar\n";
    cout << "Pilihan Anda: ";
}

float getFaktorAktivitas() {
    int pilihan;
    cout << "\n--- Pilih Tingkat Aktivitas Harian ---\n";
    cout << "1. Sedikit/Tidak Berolahraga \n";
    cout << "2. Olahraga Ringan (1-3 kali/minggu)\n";
    cout << "3. Olahraga Sedang (3-5 kali/minggu) \n";
    cout << "4. Olahraga Berat (6-7 kali/minggu) \n";
    cout << "Pilihan: ";
    cin >> pilihan;

    switch (pilihan) {
        case 1: return 1.2;
        case 2: return 1.375;
        case 3: return 1.55;
        case 4: return 1.725;
        default: 
            cout << "Pilihan tidak valid. Menggunakan default: Sedikit Berolahraga (1.2)\n";
            return 1.2;
    }
}

int main() {
    UserProfile user;
    CalorieCalculator calculator;
    int choice;

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "\nInput tidak valid. Silakan masukkan angka.\n";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            choice = -1; 
            continue;
        }

        switch (choice) {
            case 1: // F-01 Input Body Profile
                user.inputData();
                break;
            case 2: { // F-02 Hitung Kalori Harian (TDEE)
                if (user.getUsia() == 0) {
                    cout << "\nSilakan isi Body Profile terlebih dahulu (Menu 1).\n";
                    break;
                }
                float faktorAktivitas = getFaktorAktivitas();
                float tdee = calculator.hitungTDEE(user, faktorAktivitas);
                cout << fixed << setprecision(2);
                cout << "\nKebutuhan Kalori Harian (TDEE) Anda untuk mempertahankan BB saat ini: " << tdee << " kalori.\n";
                break;
            }
            case 3: { // F-03 Atur My Goals & Estimasi
                if (user.getUsia() == 0) {
                    cout << "\nSilakan isi Body Profile terlebih dahulu (Menu 1).\n";
                    break;
                }
                float targetBB;
                cout << "Masukkan Target Berat Badan (kg): ";
                cin >> targetBB;
                user.setTargetBB(targetBB);

                float faktorAktivitas = getFaktorAktivitas();
                float tdee = calculator.hitungTDEE(user, faktorAktivitas);
                
                calculator.hitungMyGoals(user, tdee);
                break;
            }
            case 4: // Tampilkan Profile
                user.displayProfile();
                break;
            case 5: // F-04 Reset Data
                user.resetData();
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Aplikasi Kaloriku. Sampai jumpa!\n";
                break;
            default:
                cout << "\nPilihan tidak dikenal. Silakan coba lagi.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}