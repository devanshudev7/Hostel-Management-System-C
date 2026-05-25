/*
  hostel_simple.c
  Simplified Hostel Management System (no login).
  - Persistent binary storage: students.dat
  - ID format: DYYBBRRRR (9 chars): D ∈ {1,5}, YY year, BB ∈ {CS,AI,ME,EC}, RRRR roll
  - Branch codes: CS, AI, ME, EC
  - Contact: 10-digit string (no spaces)
  - Room: integer like 325 (floor 3, index 25). Floors 1..5, index 1..40
  - Wing A: index 1..20 => double (capacity 2)
  - Wing B: index 21..40 => triple (capacity 3)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define STUDENT_FILE "students.dat"
#define MAX_NAME 60
#define MAX_ADDR 120
#define ID_LEN 12        /* allow up to 9 chars + safety + '\0' */
#define CONTACT_LEN 12   /* 10 digits + '\0' */
#define BR_LEN 4         /* 2 chars + '\0' */

typedef struct {
    char id[ID_LEN];                 /* e.g., "125EC0037" (9 chars) */
    char name[MAX_NAME];
    char branch[BR_LEN];             /* "CS","AI","ME","EC" */
    char contact[CONTACT_LEN];       /* "9876543210" */
    char address[MAX_ADDR];
    int roomNumber;                  /* e.g., 325 */
} Student;

/* --- Prototypes --- */
void readLine(char *buf, int size);
void uppercase(char *s);
int validBranchCode(const char *b);
int validateIDFormat(const char *id, const char *branch);
int validateContact(const char *c);
int isRoomValid(int r);
int roomCapacity(int r);
int roomCount(int r);
void listAvailableRooms(void);
void printTableHeader(void);
void printStudentRow(const Student *s);
void showStudentDetailed(const Student *s);
FILE *safeOpen(const char *name, const char *mode);

/* CRUD */
void addStudent(void);
void deleteStudent(void);
void editStudent(void);
void searchStudent(void);
void roomStatus(void);
int idExists(const char *id);
int idExistsExclude(const char *id, const char *excludeId);

/* --- Helpers --- */
void readLine(char *buf, int size){
    if(fgets(buf, size, stdin) == NULL){ buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = 0;
}
void uppercase(char *s){
    for(; *s; ++s) *s = (char)toupper((unsigned char)*s);
}
int validBranchCode(const char *b){
    if(!b) return 0;
    char tmp[BR_LEN];
    strncpy(tmp, b, BR_LEN-1);
    tmp[BR_LEN-1] = 0;
    uppercase(tmp);
    return (strcmp(tmp, "CS") == 0 || strcmp(tmp,"AD")==0 || strcmp(tmp,"ME")==0 || strcmp(tmp,"EC")==0);
}
int validateIDFormat(const char *id, const char *branch){
    if(!id || !branch) return 0;
    int len = (int)strlen(id);
    if(len != 9) return 0;
    if(!(id[0] == '1' || id[0] == '5')) return 0;
    if(!isdigit((unsigned char)id[1]) || !isdigit((unsigned char)id[2])) return 0;
    if(!isalpha((unsigned char)id[3]) || !isalpha((unsigned char)id[4])) return 0;
    for(int i=5;i<=8;i++) if(!isdigit((unsigned char)id[i])) return 0;
    char idBranch[3] = { (char)toupper((unsigned char)id[3]), (char)toupper((unsigned char)id[4]), 0 };
    char brUpper[BR_LEN]; strncpy(brUpper, branch, BR_LEN-1); brUpper[BR_LEN-1]=0; uppercase(brUpper);
    if(strcmp(idBranch, brUpper) != 0) return 0;
    return 1;
}
int validateContact(const char *c){
    if(!c) return 0;
    if((int)strlen(c) != 10) return 0;
    for(int i=0;i<10;i++) if(!isdigit((unsigned char)c[i])) return 0;
    return 1;
}
int isRoomValid(int r){
    if(r < 100) return 0;
    int floor = r / 100;
    int idx = r % 100;
    if(floor < 1 || floor > 5) return 0;
    if(idx < 1 || idx > 40) return 0;
    return 1;
}
int roomCapacity(int r){
    int idx = r % 100;
    if(idx >=1 && idx <=20) return 2;
    if(idx >=21 && idx <=40) return 3;
    return 0;
}
FILE *safeOpen(const char *name, const char *mode){
    FILE *fp = fopen(name, mode);
    if(!fp && (strchr(mode,'r') || strchr(mode,'b'))){
        return NULL;
    }
    return fp;
}
int roomCount(int r){
    FILE *fp = safeOpen(STUDENT_FILE, "rb");
    if(!fp) return 0;
    Student s; int cnt = 0;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(s.roomNumber == r) cnt++;
    }
    fclose(fp);
    return cnt;
}
void listAvailableRooms(void){
    int any = 0;
    for(int f=1; f<=5; f++){
        for(int idx=1; idx<=40; idx++){
            int r = f*100 + idx;
            if(roomCount(r) < roomCapacity(r)){
                if(!any){ printf("Available rooms:\n"); any = 1; }
                printf("%d ", r);
            }
        }
    }
    if(!any) printf("No available rooms.\n");
    else printf("\n");
}
void printTableHeader(void){
    printf("+------------+--------------------------+------+------------+---------------------------+------+\n");
    printf("| %-10s | %-24s | %-4s | %-10s | %-25s | %-4s |\n",
           "StudentID","Name","Br","Contact","Address","Room");
    printf("+------------+--------------------------+------+------------+---------------------------+------+\n");
}
void printStudentRow(const Student *s){
    char namebuf[25]; strncpy(namebuf, s->name, 24); namebuf[24]=0;
    char addbuf[26]; strncpy(addbuf, s->address, 25); addbuf[25]=0;
    printf("| %-10s | %-24s | %-4s | %-10s | %-25s | %-4d |\n",
           s->id, namebuf, s->branch, s->contact, addbuf, s->roomNumber);
}
void showStudentDetailed(const Student *s){
    printf("\n---------- Student Details ----------\n");
    printf("Student ID : %s\n", s->id);
    printf("Name       : %s\n", s->name);
    printf("Branch     : %s\n", s->branch);
    printf("Contact    : %s\n", s->contact);
    printf("Address    : %s\n", s->address);
    printf("Room       : %d\n", s->roomNumber);
    printf("-------------------------------------\n");
}
int idExists(const char *id){
    FILE *fp = safeOpen(STUDENT_FILE, "rb");
    if(!fp) return 0;
    Student s;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(strcmp(s.id, id) == 0){ fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}
int idExistsExclude(const char *id, const char *excludeId){
    FILE *fp = safeOpen(STUDENT_FILE, "rb");
    if(!fp) return 0;
    Student s;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(strcmp(s.id, id) == 0 && strcmp(s.id, excludeId) != 0){ fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

/* --- CRUD implementations --- */

void addStudent(void){
    Student s;
    memset(&s, 0, sizeof(s));
    char buf[256];

    printf("\n--- Add New Student ---\n");

    while(1){
        printf("Enter Branch (CS / AD / ME / EC): ");
        readLine(buf, sizeof(buf));
        uppercase(buf);
        if(validBranchCode(buf)){ strncpy(s.branch, buf, BR_LEN-1); s.branch[BR_LEN-1]=0; break; }
        printf("Invalid branch. Allowed: CS, AD, ME, EC.\n");
    }

    while(1){
        printf("Enter Student ID (DYYBBRRRR e.g., 125EC0037): ");
        readLine(buf, sizeof(buf));
        uppercase(buf);
        if(!validateIDFormat(buf, s.branch)){ printf("incorrect ID kindly re-enter\n"); continue; }
        if(idExists(buf)){ printf("ID already exists. Enter a unique ID.\n"); continue; }
        strncpy(s.id, buf, ID_LEN-1); s.id[ID_LEN-1]=0; break;
    }

    printf("Enter Name: ");
    readLine(s.name, sizeof(s.name));

    while(1){
        printf("Enter Contact (10 digits, no spaces): ");
        readLine(s.contact, sizeof(s.contact));
        if(!validateContact(s.contact)){ printf("Invalid contact. Exactly 10 digits required.\n"); continue; }
        break;
    }

    printf("Enter Permanent Address: ");
    readLine(s.address, sizeof(s.address));

    while(1){
        printf("Enter Room number (e.g., 325): ");
        readLine(buf, sizeof(buf));
        int roomNum;
        if(sscanf(buf, "%d", &roomNum) != 1){ printf("Invalid input. Try again.\n"); continue; }
        if(!isRoomValid(roomNum)){ printf("Invalid room. Floors 1-5, index 1-40.\n"); continue; }
        int cap = roomCapacity(roomNum);
        int cnt = roomCount(roomNum);
        if(cnt >= cap){ printf("Room full. "); listAvailableRooms(); continue; }
        s.roomNumber = roomNum; break;
    }

    FILE *fp = safeOpen(STUDENT_FILE, "ab");
    if(!fp){
        fp = fopen(STUDENT_FILE, "wb");
        if(!fp){ printf("Error: cannot create data file. Student not saved.\n"); return; }
    }
    if(fwrite(&s, sizeof(Student), 1, fp) != 1) printf("Error writing record.\n");
    else printf("Student added.\n");
    fclose(fp);
}

void deleteStudent(void){
    char idbuf[ID_LEN];
    printf("\n--- Delete Student ---\n");
    printf("Enter Student ID to delete: ");
    readLine(idbuf, sizeof(idbuf));
    uppercase(idbuf);

    FILE *fp = safeOpen(STUDENT_FILE, "rb");
    if(!fp){ printf("No records found.\n"); return; }
    FILE *tmp = fopen("tmp.dat", "wb");
    if(!tmp){ fclose(fp); printf("Error: cannot create temp file.\n"); return; }
    Student s; int found = 0;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(strcmp(s.id, idbuf) == 0) found = 1;
        else fwrite(&s, sizeof(Student), 1, tmp);
    }
    fclose(fp); fclose(tmp);
    remove(STUDENT_FILE); rename("tmp.dat", STUDENT_FILE);
    if(found) printf("Record deleted.\n"); else printf("No record found with ID %s\n", idbuf);
}

void editStudent(void){
    char idbuf[ID_LEN], buf[256];
    printf("\\n--- Edit Student ---\n");
    printf("Enter Student ID to edit: ");
    readLine(idbuf, sizeof(idbuf));
    uppercase(idbuf);

    FILE *fp = safeOpen(STUDENT_FILE, "rb+");
    if(!fp){ printf("No records to edit.\n"); return; }
    Student s; int found = 0;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(strcmp(s.id, idbuf) == 0){
            found = 1;
            showStudentDetailed(&s);
            printf("Enter new values or press Enter to keep existing.\n");

            printf("Branch [%s]: ", s.branch);
            readLine(buf, sizeof(buf));
            if(strlen(buf)){
                uppercase(buf);
                if(validBranchCode(buf)) strncpy(s.branch, buf, BR_LEN-1);
                else printf("Invalid branch; keeping old.\n");
            }

            while(1){
                printf("Student ID [%s]: ", s.id);
                readLine(buf, sizeof(buf));
                if(strlen(buf) == 0) break;
                uppercase(buf);
                if(!validateIDFormat(buf, s.branch)){ printf("incorrect ID kindly re-enter\n"); continue; }
                if(idExistsExclude(buf, s.id)){ printf("ID exists for another record; enter unique ID.\n"); continue; }
                strncpy(s.id, buf, ID_LEN-1); s.id[ID_LEN-1]=0; break;
            }

            printf("Name [%s]: ", s.name);
            readLine(buf, sizeof(buf));
            if(strlen(buf)) strncpy(s.name, buf, MAX_NAME-1);

            while(1){
                printf("Contact [%s]: ", s.contact);
                readLine(buf, sizeof(buf));
                if(strlen(buf)==0) break;
                if(!validateContact(buf)){ printf("Invalid contact. 10 digits required.\n"); continue; }
                strncpy(s.contact, buf, CONTACT_LEN-1); break;
            }

            printf("Address [%s]: ", s.address);
            readLine(buf, sizeof(buf));
            if(strlen(buf)) strncpy(s.address, buf, MAX_ADDR-1);

            while(1){
                printf("Room [%d]: ", s.roomNumber);
                readLine(buf, sizeof(buf));
                if(strlen(buf) == 0) break;
                int newRoom;
                if(sscanf(buf, "%d", &newRoom) != 1){ printf("Invalid input.\n"); continue; }
                if(!isRoomValid(newRoom)){ printf("Invalid room. Floors 1-5, index 1-40.\n"); continue; }
                if(newRoom == s.roomNumber){ s.roomNumber = newRoom; break; }
                int cap = roomCapacity(newRoom);
                int cnt = roomCount(newRoom);
                if(cnt >= cap){ printf("Room full. "); listAvailableRooms(); continue; }
                s.roomNumber = newRoom; break;
            }

            fseek(fp, - (long)sizeof(Student), SEEK_CUR);
            if(fwrite(&s, sizeof(Student), 1, fp) != 1) printf("Error updating record.\n");
            else printf("Record updated.\n");
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    if(!found) printf("No record found with ID %s\n", idbuf);
}

void searchStudent(void){
    printf("\n--- Search ---\n1. By Student ID\n2. By Room number\nChoose: ");
    int opt;
    if(scanf("%d", &opt) != 1){ while(getchar()!='\n'); printf("Invalid input.\n"); return; }
    while(getchar()!='\n');
    if(opt == 1){
        char idbuf[ID_LEN];
        printf("Enter Student ID: ");
        readLine(idbuf, sizeof(idbuf));
        uppercase(idbuf);
        FILE *fp = safeOpen(STUDENT_FILE, "rb");
        if(!fp){ printf("No data file.\n"); return; }
        Student s; int found = 0;
        printTableHeader();
        while(fread(&s, sizeof(Student), 1, fp) == 1){
            if(strcmp(s.id, idbuf) == 0){ printStudentRow(&s); found = 1; break; }
        }
        printf("+------------+--------------------------+------+------------+---------------------------+------+\n");
        fclose(fp);
        if(!found) printf("No record found with ID %s\n", idbuf);
    } else if(opt == 2){
        char buf[32];
        printf("Enter Room number (e.g., 325): ");
        readLine(buf, sizeof(buf));
        int r;
        if(sscanf(buf, "%d", &r) != 1){ printf("Invalid input.\n"); return; }
        if(!isRoomValid(r)){ printf("Invalid room.\n"); return; }
        int cap = roomCapacity(r);
        Student arr[3]; int k = 0;
        FILE *fp = safeOpen(STUDENT_FILE, "rb");
        if(fp){
            Student s;
            while(fread(&s, sizeof(Student), 1, fp) == 1){
                if(s.roomNumber == r && k < 3) arr[k++] = s;
            }
            fclose(fp);
        }
        printf("\nRoom %d (Capacity %d):\n", r, cap);
        printTableHeader();
        for(int i=0;i<cap;i++){
            if(i < k) printStudentRow(&arr[i]);
            else printf("| %-10s | %-24s | %-4s | %-10s | %-25s | %-4s |\n",
                       "NA","NA","NA","NA","NA","NA");
        }
        printf("+------------+--------------------------+------+------------+---------------------------+------+\n");
    } else {
        printf("Invalid option.\n");
    }
}

void roomStatus(void){
    char buf[32];
    printf("\\nEnter Room number (e.g., 325): ");
    readLine(buf, sizeof(buf));
    int r;
    if(sscanf(buf, "%d", &r) != 1){ printf("Invalid input.\n"); return; }
    if(!isRoomValid(r)){ printf("Invalid room.\n"); return; }
    int cap = roomCapacity(r);
    int cnt = roomCount(r);
    printf("Room %d : capacity %d, occupied %d\n", r, cap, cnt);
    if(cnt < cap) printf("Vacant slots: %d\n", cap - cnt);
    else printf("Room full.\n");
    FILE *fp = safeOpen(STUDENT_FILE, "rb");
    if(!fp){ printf("No data file.\n"); return; }
    printTableHeader();
    Student s; int found = 0;
    while(fread(&s, sizeof(Student), 1, fp) == 1){
        if(s.roomNumber == r){ printStudentRow(&s); found = 1; }
    }
    if(!found) printf("| %-10s | %-24s | %-4s | %-10s | %-25s | %-4s |\\n",
                       "NA","NA","NA","NA","NA","NA");
    printf("+------------+--------------------------+------+------------+---------------------------+------+\n");
    fclose(fp);
}

int main(void){
    printf("Hostel Management System (simple mode)\\n");
    while(1){
        printf("\n+------------------------------------------------+\n");
        printf("| 1. Add New Student      | 2. Delete Student    |\n");
        printf("| 3. Edit Student         | 4. Search Records    |\n");
        printf("| 5. Room Status          | 6. Exit              |\n");
        printf("+------------------------------------------------+\n");
        printf("Enter choice: ");
        int ch;
        if(scanf("%d", &ch) != 1){ while(getchar()!='\n'); printf("Invalid input.\n"); continue; }
        while(getchar()!='\n');
        switch(ch){
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: editStudent(); break;
            case 4: searchStudent(); break;
            case 5: roomStatus(); break;
            case 6: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
