#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm đọc danh sách sinh viên từ file students.txt
int readFromFile(struct Student students[], int maxSize, const char* filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }
    
    int count = 0;
    char line[200];
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        // Bỏ qua dòng trống
        if (line[0] == '\n' || line[0] == '\0') {
            continue;
        }
        
        // Parse dòng: id name age gpa
        // Tên có thể có khoảng trắng, nên cần parse cẩn thận
        int id, age;
        float gpa;
        char name[50] = "";
        
        // Đọc id đầu tiên
        int pos = 0;
        if (sscanf(line + pos, "%d", &id) != 1) {
            continue; // Bỏ qua dòng không hợp lệ
        }
        
        // Tìm vị trí sau id (bỏ qua khoảng trắng)
        while (line[pos] != '\0' && line[pos] != ' ') pos++;
        while (line[pos] == ' ') pos++;
        
        // Đọc tên (tất cả ký tự cho đến khi gặp số tiếp theo)
        int nameStart = pos;
        int nameEnd = pos;
        int foundDigit = 0;
        
        // Tìm vị trí kết thúc của tên (khi gặp số)
        for (int i = pos; line[i] != '\0'; i++) {
            if (line[i] >= '0' && line[i] <= '9') {
                // Kiểm tra xem có phải số đứng độc lập không (có khoảng trắng trước đó)
                if (i > pos && line[i-1] == ' ') {
                    nameEnd = i - 1;
                    foundDigit = 1;
                    break;
                }
            }
        }
        
        if (!foundDigit) {
            continue; // Không tìm thấy số tiếp theo
        }
        
        // Copy tên
        int nameLen = nameEnd - nameStart;
        if (nameLen > 0 && nameLen < 50) {
            strncpy(name, line + nameStart, nameLen);
            name[nameLen] = '\0';
            // Xóa khoảng trắng ở cuối tên
            while (nameLen > 0 && name[nameLen-1] == ' ') {
                name[nameLen-1] = '\0';
                nameLen--;
            }
        }
        
        // Đọc age và gpa từ vị trí sau tên
        if (sscanf(line + nameEnd, "%d %f", &age, &gpa) == 2) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }
    
    fclose(file);
    return count;
}

// Hàm in danh sách sinh viên ra màn hình
void printStudents(struct Student students[], int n) {
    printf("Danh sach doc tu file:\n");
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

int main() {
    struct Student students[10]; // Mảng chứa tối đa 10 sinh viên
    int n;
    
    // Đọc danh sách sinh viên từ file
    n = readFromFile(students, 10, "students.txt");
    
    if (n > 0) {
        // In danh sách ra màn hình
        printStudents(students, n);
    } else {
        printf("Khong co du lieu trong file hoac khong the doc duoc!\n");
    }
    
    return 0;
}

