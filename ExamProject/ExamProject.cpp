#include <iostream>
#include <conio.h>
#include <fstream>

using namespace std;

#define KEY_UP 72
#define KEY_DOWN 80
#define ENTER 13

enum Speciality {
    CARDIOLOGIST, SURGEON, OPHTHALMOLOGIST, NEUROLOGIST,
    ORTHOPEDIST, PEDIATRICIAN, DERMATOLOGIST, ENDOCRINOLOGIST,
    UROLOGIST, PSYCHIATRIST
};

struct Doctor {
    int id;
    char name[30];
    char surname[30];
    Speciality field;
    int experience;
    char phone[20];
    char email[50];
};

Doctor* doctors = nullptr;
int doctorCount = 0;


int getLength(const char* text) {
    int length = 0;
    while (text[length] != '\0') length++;
    return length;
}

void copyString(char* destination, const char* source) {
    int i = 0;
    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

bool containsString(const char* mainText, const char* searchText) {
    int mainLen = getLength(mainText);
    int searchLen = getLength(searchText);
    if (searchLen > mainLen) return false;
    for (int i = 0; i <= mainLen - searchLen; i++) {
        int j;
        for (j = 0; j < searchLen; j++) {
            char char1 = mainText[i + j];
            char char2 = searchText[j];
            if (char1 >= 'A' && char1 <= 'Z') char1 += 32;
            if (char2 >= 'A' && char2 <= 'Z') char2 += 32;
            if (char1 != char2) break;
        }
        if (j == searchLen) return true;
    }
    return false;
}

const char* getFieldText(Speciality spec) {
    switch (spec) {
    case CARDIOLOGIST:    return "Cardiologist";
    case SURGEON:         return "Surgeon";
    case OPHTHALMOLOGIST: return "Ophthalmologist";
    case NEUROLOGIST:      return "Neurologist";
    case ORTHOPEDIST:      return "Orthopedist";
    case PEDIATRICIAN:    return "Pediatrician";
    case DERMATOLOGIST:   return "Dermatologist";
    case ENDOCRINOLOGIST: return "Endocrinologist";
    case UROLOGIST:       return "Urologist";
    case PSYCHIATRIST:    return "Psychiatrist";
    default:              return "General";
    }
}

void addDoctor(int id, const char* name, const char* surname, Speciality field, int exp, const char* phone, const char* email) {
    Doctor* tempArray = new Doctor[doctorCount + 1];
    for (int i = 0; i < doctorCount; i++) {
        tempArray[i] = doctors[i];
    }
    tempArray[doctorCount].id = id;
    copyString(tempArray[doctorCount].name, name);
    copyString(tempArray[doctorCount].surname, surname);
    tempArray[doctorCount].field = field;
    tempArray[doctorCount].experience = exp;
    copyString(tempArray[doctorCount].phone, phone);
    copyString(tempArray[doctorCount].email, email);

    if (doctors != nullptr) delete[] doctors;
    doctors = tempArray;
    doctorCount++;
}

void saveToJSON() {
    ofstream outFile("database.json");
    outFile << "{" << endl;
    for (int i = 0; i < doctorCount; i++) {
        outFile << "  \"Doctor_" << doctors[i].id << "\": {" << endl;
        outFile << "    \"name\": \"" << doctors[i].name << "\"," << endl;
        outFile << "    \"surname\": \"" << doctors[i].surname << "\"," << endl;
        outFile << "    \"field\": \"" << getFieldText(doctors[i].field) << "\"," << endl;
        outFile << "    \"exp\": " << doctors[i].experience << "," << endl;
        outFile << "    \"phone\": \"" << doctors[i].phone << "\"," << endl;
        outFile << "    \"email\": \"" << doctors[i].email << "\"" << endl;
        outFile << "  }" << (i == doctorCount - 1 ? "" : ",") << endl;
    }
    outFile << "}" << endl;
    outFile.close();
}

void printDoctorBox(Doctor doc) {
    cout << " _____________________________________" << endl;
    cout << "| ID: " << doc.id << " | " << doc.name << " " << doc.surname << endl;
    cout << "| Specialty: " << getFieldText(doc.field) << endl;
    cout << "| Exp: " << doc.experience << " years | Phone: " << doc.phone << endl;
    cout << "|_____________________________________" << endl;
}

void drawMenu(int currentChoice) {
    system("cls");
    cout << "    ==============================" << endl;
    cout << "        DOCTOR ADMIN SYSTEM" << endl;
    cout << "    ==============================" << endl << endl;
    const char* labels[] = { "Add New Doctor", "UPDATE Existing Doctor", "Get All Doctors / Search", "Get Doctor By Id", "EXIT & SAVE" };
    for (int i = 0; i < 5; i++) {
        if (i == currentChoice) cout << "  ==> [ " << labels[i] << " ] <==" << endl;
        else cout << "      [ " << labels[i] << " ]" << endl;
        cout << "  ------------------------------" << endl;
    }
}

void loadInitialData() {
    addDoctor(1, "Rauf", "Aliyev", CARDIOLOGIST, 15, "+994501234567", "rauf@klinik.com");
    addDoctor(2, "Nigar", "Mammadova", CARDIOLOGIST, 9, "+994511234568", "nigar@klinik.com");
    addDoctor(3, "Elnur", "Hasanov", SURGEON, 20, "+994551234569", "elnur@klinik.com");
    addDoctor(4, "Leyla", "Quliyeva", SURGEON, 12, "+994701234570", "leyla@klinik.com");
    addDoctor(5, "Vusal", "Ibrahimov", OPHTHALMOLOGIST, 7, "+994501234571", "vusal@klinik.com");
    addDoctor(6, "Aydan", "Rzayeva", OPHTHALMOLOGIST, 11, "+994451234572", "aydan@klinik.com");
    addDoctor(7, "Orxan", "Huseynov", NEUROLOGIST, 18, "+994501234573", "orxan@klinik.com");
    addDoctor(8, "Selcan", "Babayeva", NEUROLOGIST, 6, "+994701234574", "selcan@klinik.com");
    addDoctor(9, "Kamran", "Nasirov", ORTHOPEDIST, 22, "+994501234575", "kamran@klinik.com");
    addDoctor(10, "Gunay", "Cafarova", ORTHOPEDIST, 5, "+994451234576", "gunay@klinik.com");
    addDoctor(11, "Tural", "Ahmadov", PEDIATRICIAN, 14, "+994501234577", "tural@klinik.com");
    addDoctor(12, "Zulfiyye", "Musayeva", PEDIATRICIAN, 8, "+994771234578", "zulfiyye@klinik.com");
    addDoctor(13, "Babek", "Suleymanov", DERMATOLOGIST, 10, "+994501234579", "babek@klinik.com");
    addDoctor(14, "Ulviyye", "Haciyeva", DERMATOLOGIST, 4, "+994451234580", "ulviyye@klinik.com");
    addDoctor(15, "Namiq", "Rustamov", ENDOCRINOLOGIST, 16, "+994501234581", "namiq@klinik.com");
    addDoctor(16, "Aytaj", "Karimova", ENDOCRINOLOGIST, 3, "+994771234582", "aytaj@klinik.com");
    addDoctor(17, "Samir", "Tagiyev", UROLOGIST, 13, "+994551234583", "samir@klinik.com");
    addDoctor(18, "Konul", "Fataliyeva", UROLOGIST, 9, "+994451234584", "konul@klinik.com");
    addDoctor(19, "Elchin", "Valiyev", PSYCHIATRIST, 11, "+994501234585", "elchin@klinik.com");
    addDoctor(20, "Narmin", "Agayeva", PSYCHIATRIST, 7, "+994501234586", "narmin@klinik.com");
}

int main() {
    loadInitialData();
    int choice = 0;

    while (true) {
        drawMenu(choice);
        int key = _getch();

        if (key == 224) {
            key = _getch();
            if (key == KEY_UP) choice = (choice == 0) ? 4 : choice - 1;
            else if (key == KEY_DOWN) choice = (choice == 4) ? 0 : choice + 1;
        }
        else if (key == ENTER) {
            system("cls");

            if (choice == 0) { 
                int exp, fieldInput;
                char name[30], surname[30], phone[20], email[50];

                
                int nextId = (doctorCount > 0) ? doctors[doctorCount - 1].id + 1 : 1;

                cout << "--- Yeni Hekim Elave Et (ID: " << nextId << ") ---\n";
                cout << "Ad: "; cin >> name;
                cout << "Soyad: "; cin >> surname;
                cout << "Ixtisas (0-9): "; cin >> fieldInput;
                cout << "Tecrube: "; cin >> exp;
                cout << "Telefon: "; cin >> phone;
                cout << "Email: "; cin >> email;

                addDoctor(nextId, name, surname, (Speciality)fieldInput, exp, phone, email);
                cout << "\nUgurlu! Yeni hekim siyahinin sonuna elave edildi.";
                _getch();
            }
            else if (choice == 1) { 
                int searchId;
                cout << "Yenilemek istediyiniz hekimin ID-sini daxil edin: "; cin >> searchId;
                bool found = false;

                for (int i = 0; i < doctorCount; i++) {
                    if (doctors[i].id == searchId) {
                        found = true;
                        cout << "\n--- Hekim Tapildi: " << doctors[i].name << " ---\n";
                        cout << "Yeni Ad: "; cin >> doctors[i].name;
                        cout << "Yeni Soyad: "; cin >> doctors[i].surname;
                        int fieldInput;
                        cout << "Yeni Ixtisas (0-9): "; cin >> fieldInput;
                        doctors[i].field = (Speciality)fieldInput;
                        cout << "Yeni Tecrube: "; cin >> doctors[i].experience;
                        cout << "Yeni Telefon: "; cin >> doctors[i].phone;
                        cout << "Yeni Email: "; cin >> doctors[i].email;
                        cout << "\nMelumatlar ugurla yenilendi!";
                        break;
                    }
                }
                if (!found) cout << "Bele ID-li hekim tapilmadi!";
                _getch();
            }
            else if (choice == 2) {
                cout << "1. Butun Hekimler\n2. Ada/Ixtisasa gore axtaris\nSecim: ";
                int subMenu; cin >> subMenu;
                system("cls");
                if (subMenu == 1) {
                    for (int i = 0; i < doctorCount; i++) printDoctorBox(doctors[i]);
                }
                else if (subMenu == 2) {
                    char query[30];
                    cout << "Axtaris sozu: "; cin >> query;
                    bool found = false;
                    for (int i = 0; i < doctorCount; i++) {
                        if (containsString(doctors[i].name, query) || containsString(getFieldText(doctors[i].field), query)) {
                            printDoctorBox(doctors[i]);
                            found = true;
                        }
                    }
                    if (!found) cout << "Hec bir netice tapilmadi.";
                }
                _getch();
            }
            else if (choice == 3) {
                int searchId;
                cout << "ID daxil edin: "; cin >> searchId;
                bool found = false;
                for (int i = 0; i < doctorCount; i++) {
                    if (doctors[i].id == searchId) {
                        printDoctorBox(doctors[i]);
                        found = true;
                    }
                }
                if (!found) cout << "Bele ID movcud deyil!";
                _getch();
            }
            else if (choice == 4) {
                saveToJSON();
                cout << "Melumatlar 'database.json' faylina yazildi. Cixilir...";
                _getch();
                break;
            }
        }
    }

    delete[] doctors;
    return 0;
}