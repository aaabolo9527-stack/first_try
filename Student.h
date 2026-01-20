#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义字段最大长度
#define ID_LEN    11
#define NAME_LEN  51
#define CLASS_LEN 21
#define MAJOR_LEN 31
#define PHONE_LEN 12

// 学生信息结构体
typedef struct {
    char student_id[ID_LEN];  //学号
    char name[NAME_LEN];     //姓名
    char class_id[CLASS_LEN];   //班级
    char major[MAJOR_LEN];   //专业
    char phone[PHONE_LEN];  //电话
} Student;

// 顺序表结构体
typedef struct {
    Student* data;
    int size;
    int capacity;
} StudentList;

// 函数声明
StudentList* create_student_list(int capacity);
void destroy_student_list(StudentList* list);

void add_student(StudentList* list, const Student* student);   //添加学生证信息
int is_student_id_exists(StudentList* list, const char* student_id);// 检查学号是否已存在
void display_student_by_id(StudentList* list, const char* student_id);  //给定学号，显示某位同学的学生证信息
void display_students_by_class(StudentList* list, const char* class_id);  //给定班级班号，展示该班所有学生的学生证信息
void update_student(StudentList* list, const char* student_id, const Student* new_student); //修改学生信息
void delete_student(StudentList* list, const char* student_id); //删除学生信息
void display_all_students(StudentList* list); // 展示所有学生信息

void display_menu();
void handle_menu(StudentList* list);

// 文件操作
int save_to_file(StudentList* list, const char* filename);
int load_from_file(StudentList* list, const char* filename);

