#include "library.h"

int init_arr(darr_t *array){
    array->array = malloc(sizeof(int)*INIT_CAP);
    if (array->array == NULL) return 0; 
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

darr_t* constructDarr(){
    darr_t *array;
    array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    if (init_arr(array)) return array;
}

void printfStudent(const student_t *student){
    printf("%d, %s, %s, %d\n", student->studentId, student->name, student->surname, student->semester);
}

void printfCourse(course_t *course){
    printf("%d, %s, %d, %s\n", course->courseId, course->title, course->semester, course->description);
}

int initArrayStudents(darr_t *array){
    array->array = malloc(sizeof(student_t)*INIT_CAP);
    if (array->array == NULL) return 0; 
    array->capacity = INIT_CAP;
    array->size = 0;
    return 1;
}

int initArrayCourses(darr_t *array){
    array->array = malloc(sizeof(course_t)*INIT_CAP);
    if(array->array == NULL) return 0;
    array->capacity = INIT_CAP;
    array->size = 0;
}

// void readStudents(darr_t *array){ // am , name , surname, semester, 
//     FILE *fp = fopen("./data/students.txt", "r");
//     char buffer[BUFFER_SIZE];

//     while(fgets(buffer, sizeof(buffer), fp)){
//         buffer[strcspn(buffer, "\n")] = '\0';
//         if(buffer[0] == '\0') continue;

//         if(array->size == (size_t)array->capacity){
//             int newCapacity = array->capacity*INIT_CAP;
//             void *tmp = realloc(array->array, sizeof(student_t) * newCapacity);
//             array->array = tmp;
//             array->capacity = newCapacity;
//         }

//         student_t *students = (student_t *)array->array;
//         student_t *current = &students[array->size];

//         char *token = strtok(buffer, ",");
//         current->studentId = atoi(token);

//         token = strtok(NULL, ",");
//         snprintf(current->name, BUFFER_SIZE, "%s", token);

//         token = strtok(NULL, ",");
//         snprintf(current->surname, BUFFER_SIZE, "%s", token);

//         token = strtok(NULL, ",");
//         current->semester = atoi(token);

//         array->size++;
//         qsort(array->array, array->size, sizeof(student_t), compareStudentId);
//     }
//     fclose(fp);
// }

// int compareStudentId(const void *a, const void *b){
//     const student_t *studentA = (const student_t* )a;
//     const student_t *studentB = (const student_t* )b;

//     if(studentA->studentId < studentB->studentId){
//         return -1;
//     }else if(studentA->studentId > studentB->studentId){
//         return 1;
//     }else{
//         return 0;
//     }
// }

// void getStudentInfo(const student_t *student){ // check if it should be void
//     checkStudentExist(student);
//     printfStudent(student);
// }

// void checkStudentExist(const student_t *student){
//     if(authorizeStudent(student) == -1){
//         printf("We couldn't find you in the database");
//     }
// }

// int authorizeStudent(const student_t *student){

//     student_t *students = (student_t *)studentArray->array;
//     int index = binarySearchStudents(students, studentArray->size, student->studentId);

//     if(index != -1){
//         return 1; // the student exists!
//     }
// }

// int binarySearchStudents(student_t *array, int size, int key){
//     int low = 0;
//     int high = size-1;
    
//     while(low <= high){
//         int mid = low +(high-low) / 2;
        
//         if(array[mid].studentId == key){
//             return mid;
//         }else if(array[mid].studentId < key){
//             low = mid + 1;
//         }else{
//             high = mid - 1;
//         }
//     }
//     return -1;
// }

void readCourses(darr_t *array){
    FILE *fp = fopen("./data/courses.txt", "r");
    char buffer[BUFFER_SIZE];

    while(fgets(buffer, sizeof(buffer), fp)){
        buffer[strcspn(buffer, "\n")] = '\0';
        if(buffer[0] == '\0') continue;

        if(array->size == (size_t)array->capacity){
            int newCapacity = array->capacity*INIT_CAP;
            void *tmp = realloc(array->array, sizeof(course_t) * newCapacity);
            array->array = tmp;
            array->capacity = newCapacity;
        }

        course_t *courses = (course_t *)array->array;
        course_t *current = &courses[array->size];

        char *token = strtok(buffer, ",");
        current->courseId = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->title, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->semester = (unsigned int)atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->description, BUFFER_SIZE, "%s", token);

        qsort(array->array, array->size, sizeof(course_t), compareCourseId);
        printfCourse(&courses[array->size++]);
    }
}


int compareCourseId(const void* a, const void* b){
    const course_t *courseA = (const course_t* )a;
    const course_t *courseB = (const course_t* )b;

    if(courseA->courseId < courseB->courseId){
        return -1;
    }else if(courseA->courseId > courseB->courseId){
        return 1;
    }else{
        return 0;
    }
}

// Functios we need 

// void addStudent(darr_t *array, student_t *student){
//     int newCapacity = array->capacity*INIT_CAP;
//     void *tmp = realloc(array->array, sizeof(student_t) * newCapacity);
//     array->array = tmp;
//     array->capacity = newCapacity;

    

//     array->array[array->size+1] = student;
//     array->size++;
// }

