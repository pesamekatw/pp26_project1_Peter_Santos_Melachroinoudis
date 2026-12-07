#include "library.h"

void readStudents(darr_t* array); // done
void printfStudent(student_t *student); // done
int initArrayStudent(darr_t *array); // done
int initArrayCourses(darr_t *array); // done 
void readCourses(darr_t *array); // done
void printfCourse(course_t *course); // done
int compareStudentId(const void* a, const void* b);// done
int pivotedBinarySearch(int arr[], int n, int key);

darr_t* constructDarr();

darr_t *studentArray = 0;
((student_t *)studentArray) = constructDarr();
darr_t *courseArray = 0;

// Done

int main(){
    darr_t *studentArray= constructDarr();
    initArrayStudent(studentArray);
    readStudents(studentArray);

    student_t *students = (student_t *)studentArray->array;

    qsort(studentArray->array, studentArray->size, sizeof(student_t), compareStudentId);

    printf("After sorting\n");

    for(int i = 0; i <studentArray->size; i++){
        printfStudent(&students[i]);
    }

    free(studentArray->array);
    free(studentArray);
    
    // darr_t *courseArray = constructDarr();
    // initArrayCourses(courseArray);
    // // readCourses(courseArray);
    return 0;
}

int initArrayStudent(darr_t *array){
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
    return 1;
}

darr_t* constructDarr(){
    darr_t *array = malloc(sizeof(darr_t));
    if (array == NULL) exit(1);
    return array;
}

void readStudents(darr_t *array){ // am , name , surname, year, 
    FILE *fp = fopen("./students.txt", "r");
    char buffer[BUFFER_SIZE];

    while(fgets(buffer, sizeof(buffer), fp)){
        buffer[strcspn(buffer, "\n")] = '\0';
        if(buffer[0] == '\0') continue;

        if(array->size == (size_t)array->capacity){
            int newCapacity = array->capacity*INIT_CAP;
            void *tmp = realloc(array->array, sizeof(student_t) * newCapacity);
            array->array = tmp;
            array->capacity = newCapacity;
        }

        student_t *students = (student_t *)array->array;
        student_t *current = &students[array->size];

        char *token = strtok(buffer, ",");
        current->studentId = atoi(token);

        token = strtok(NULL, ",");
        snprintf(current->name, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        snprintf(current->surname, BUFFER_SIZE, "%s", token);

        token = strtok(NULL, ",");
        current->year = atoi(token);

        // array->size++; 

        printfStudent(&students[array->size++]);
        
    
    }
    fclose(fp);
}

int compareStudentId(const void *a, const void *b){
    const student_t *studentA = (const student_t* )a;
    const student_t *studentB = (const student_t* )b;

    if(studentA->studentId < studentB->studentId){
        return -1;
    }else if(studentA->studentId > studentB->studentId){
        return 1;
    }else{
        return 0;
    }
}

void readCourses(darr_t *array){
    FILE *fp = fopen("./courses.txt", "r");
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

        token = strtok(NULL, ",");
        current->counterOfStudents = (unsigned int)atoi(token); 

        // array->size++; 

        printfCourse(&courses[array->size++]);

    }
}

void printfStudent(student_t *student){
    printf("%d, %s, %s, %d\n", student->studentId, student->name, student->surname, student->year);
}

void printfCourse(course_t *course){
    printf("%d, %s, %u, %s, %d\n", course->courseId, course->title, course->semester, course->description, course->counterOfStudents);
}

// In progrress

int authorizeUser(const student_t *student){

    student_t *students = (student_t *)studentArray->array;
    int index = pivotedBinarySearch(studentArray->array, studentArray->size, student->studentId);

    if(strcmp(&students[index], student->studentId) == 0){
        return 1;
    }else{
        return 0;
    }
}

student_t getStudentInfo(const student_t *student){

}

int findPivot(int arr[], int low, int high){
    // base cases
    if (high < low)
        return -1;
    if (high == low)
        return low;

    int mid = (low + high) / 2; /*low + (high - low)/2;*/
    if (mid < high && arr[mid] > arr[mid + 1])
        return mid;
    if (mid > low && arr[mid] < arr[mid - 1])
        return (mid - 1);
    if (arr[low] >= arr[mid])
        return findPivot(arr, low, mid - 1);
    return findPivot(arr, mid + 1, high);
}

int binarySearch(int arr[], int low, int high, int key){
    if (high < low)
        return -1;
    int mid = (low + high) / 2; /*low + (high - low)/2;*/
    if (key == arr[mid])
        return mid;
    if (key > arr[mid])
        return binarySearch(arr, (mid + 1), high, key);
    return binarySearch(arr, low, (mid - 1), key);
}

int pivotedBinarySearch(int arr[], int n, int key){
    int pivot = findPivot(arr, 0, n - 1);

    // If we didn't find a pivot, 
// then array is not rotated at all
    if (pivot == -1)
        return binarySearch(arr, 0, n - 1, key);

    // If we found a pivot, then first 
// compare with pivot and then
    // search in two subarrays around pivot
    if (arr[pivot] == key)
        return pivot;
    if (arr[0] <= key)
        return binarySearch(arr, 0, pivot - 1, key);
    return binarySearch(arr, pivot + 1, n - 1, key);
}