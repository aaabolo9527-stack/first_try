#include "student.h"


//动态创建一个空的学生顺序表
StudentList* create_student_list(int capacity) {
    StudentList* list = (StudentList*)malloc(sizeof(StudentList));
    if (!list) return NULL;
    list->data = (Student*)malloc(capacity * sizeof(Student));
    if (!list->data) {
        free(list);
        return NULL;
    }
    list->size = 0;
    list->capacity = capacity;
    return list;
}

//释放顺序表占用的所有内存
void destroy_student_list(StudentList* list) {
    if (list) {
        free(list->data);
        free(list);
    }
}

//将一个学生追加到列表末尾
void add_student(StudentList* list, const Student* student) {
    if (list->size >= list->capacity) {//判断是否已满
        printf("学生列表已满，无法添加新学生！\n");
        return;
    }
    if (is_student_id_exists(list, student->student_id)) {
        printf("学号 %s 已存在，不能重复添加！\n", student->student_id);
        return;
    }
    list->data[list->size] = *student;
    list->size++;
    printf("学生信息添加成功！\n");
}

// 检查学号是否已存在
int is_student_id_exists(StudentList* list, const char* student_id) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->data[i].student_id, student_id) == 0) {
            return 1; // 存在
        }
    }
    return 0; // 不存在
}

//遍历查找指定学号的学生并打印
void display_student_by_id(StudentList* list, const char* student_id) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->data[i].student_id, student_id) == 0) {
            printf("\n--- 学生信息 ---\n");
            printf("学号: %s\n", list->data[i].student_id);
            printf("姓名: %s\n", list->data[i].name);
            printf("班级: %s\n", list->data[i].class_id);
            printf("专业: %s\n", list->data[i].major);
            printf("电话: %s\n", list->data[i].phone);
            return;
        }
    }
    printf("未找到学号为 %s 的学生！\n", student_id);
}

//打印某班级所有学生
void display_students_by_class(StudentList* list, const char* class_id) {
    int found = 0;
    printf("\n--- 班级 %s 的学生列表 ---\n", class_id);
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->data[i].class_id, class_id) == 0) {
            printf("学号: %-15s 姓名: %-10s 专业: %-15s 电话: %s\n",
                list->data[i].student_id,
                list->data[i].name,
                list->data[i].major,
                list->data[i].phone);
            found = 1;
        }
    }
    if (!found) {
        printf("该班级暂无学生记录。\n");
    }
}

//用新数据覆盖旧学生记录
void update_student(StudentList* list, const char* student_id, const Student* new_student) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->data[i].student_id, student_id) == 0) {
            list->data[i] = *new_student;
            return;
        }
    }
}

//删除指定学号的学生
void delete_student(StudentList* list, const char* student_id) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->data[i].student_id, student_id) == 0) {
            // 将最后一个元素移到当前位置
            if (i != list->size - 1) {
                list->data[i] = list->data[list->size - 1];
            }
            list->size--;
            printf("学生信息删除成功！\n");
            return;
        }
    }
    printf("未找到学号为 %s 的学生！\n", student_id);
}

// 展示所有学生信息，并显示总人数
void display_all_students(StudentList* list) {
    if (list->size == 0) {
        printf("当前没有学生记录。\n");
        return;
    }

    printf("\n--- 全体学生信息（共 %d 人）---\n", list->size);
    printf("%-15s %-10s %-10s %-15s %s\n", "学号", "姓名", "班级", "专业", "电话");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < list->size; i++) {
        printf("%-15s %-10s %-10s %-15s %s\n",
            list->data[i].student_id,
            list->data[i].name,
            list->data[i].class_id,
            list->data[i].major,
            list->data[i].phone);
    }
}

//将内存中的 size 和所有 Student 数据以二进制形式写入文件
int save_to_file(StudentList* list, const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) return 0;
    fwrite(&list->size, sizeof(int), 1, fp);
    fwrite(list->data, sizeof(Student), list->size, fp);
    fclose(fp);
    return 1;
}

//从二进制文件读回数据
int load_from_file(StudentList* list, const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) return 0;
    int count;
    fread(&count, sizeof(int), 1, fp);
    if (count > list->capacity) count = list->capacity; // 防止越界
    for (int i = 0; i < count; i++) {
        fread(&list->data[i], sizeof(Student), 1, fp);
    }
    list->size = count;
    fclose(fp);
    return 1;
}

//打印操作指南
void display_menu() {
    printf("\n========== 学生证管理系统 ==========\n");
    printf("1. 添加学生信息\n");
    printf("2. 按学号查询学生\n");
    printf("3. 按班级查询所有学生\n");
    printf("4. 修改学生信息\n");
    printf("5. 删除学生信息\n");
    printf("6. 查看所有学生信息\n");
    printf("7. 退出系统\n");
    printf("请选择操作（1-7）：");
}

void handle_menu(StudentList* list) {
    int choice;
    while (1) {
        display_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // 清空非法输入
            printf("请输入数字！\n");
            continue;
        }

        switch (choice) {
        case 1: {
            Student s;
            printf("请输入学号（最多%d位）：", ID_LEN - 1);
            scanf("%19s", s.student_id);
            printf("请输入姓名（最多%d位）：", NAME_LEN - 1);
            scanf("%49s", s.name);
            printf("请输入班级（最多%d位）：", CLASS_LEN - 1);
            scanf("%19s", s.class_id);
            printf("请输入专业（最多%d位）：", MAJOR_LEN - 1);
            scanf("%49s", s.major);
            printf("请输入电话（最多%d位）：", PHONE_LEN - 1);
            scanf("%19s", s.phone);
            add_student(list, &s);
            break;
        }
        case 2: {
            char id[ID_LEN];
            printf("请输入学号：");
            scanf("%19s", id);
            display_student_by_id(list, id);
            break;
        }
        case 3: {
            char cls[CLASS_LEN];
            printf("请输入班级号：");
            scanf("%19s", cls);
            display_students_by_class(list, cls);
            break;
        }
        case 4: {
            char id[ID_LEN];
            printf("请输入要修改的学生学号：");
            scanf("%19s", id);

            int idx = -1;
            for (int i = 0; i < list->size; i++) {
                if (strcmp(list->data[i].student_id, id) == 0) {
                    idx = i;
                    break;
                }
            }
            if (idx == -1) {
                printf("未找到该学生！\n");
                break;
            }

            Student old = list->data[idx];
            printf("\n--- 当前信息 ---\n");
            printf("学号: %s\n", old.student_id);
            printf("姓名: %s\n", old.name);
            printf("班级: %s\n", old.class_id);
            printf("专业: %s\n", old.major);
            printf("电话: %s\n", old.phone);

            Student new_s = old; // 默认保留原值
            char input[60];

            printf("\n--- 修改信息（直接回车跳过）---\n");

            printf("新姓名（当前: %s）: ", old.name);
            if (scanf("%59s", input) == 1) strcpy(new_s.name, input);

            printf("新班级（当前: %s）: ", old.class_id);
            if (scanf("%59s", input) == 1) strcpy(new_s.class_id, input);

            printf("新专业（当前: %s）: ", old.major);
            if (scanf("%59s", input) == 1) strcpy(new_s.major, input);

            printf("新电话（当前: %s）: ", old.phone);
            if (scanf("%59s", input) == 1) strcpy(new_s.phone, input);

            list->data[idx] = new_s;
            printf("信息更新成功！\n");
            break;
        }
        case 5: {
            char id[ID_LEN];
            printf("请输入要删除的学生学号：");
            scanf("%19s", id);
            delete_student(list, id);
            break;
        }
        case 6: {
            display_all_students(list);
            break;
        }
        case 7:
            printf("\n感谢使用，再见！\n");
            return;
        default:
            printf("无效选项，请重新输入！\n");
        }
    }
}