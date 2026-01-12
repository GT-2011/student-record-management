#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Subject{
    char name[20];
    int marks;
    struct Subject *next;
};
struct Student{
    int roll;
    char name[20];
    struct Subject *subjects;
    struct Student *left, *right;
};
struct Student* createStudent(int roll, char name[]){
    struct Student *s =malloc(sizeof(struct Student));
    s->roll = roll;
    strcpy(s->name, name);
    s->subjects = NULL;
    s->left = s->right = NULL;
    return s;
}
struct Subject* addSubject(struct Subject *head, char name[], int marks){
    struct Subject *n =malloc(sizeof(struct Subject));
    strcpy(n->name, name);
    n->marks = marks;
    n->next = head;
    return n;
}
struct Student* insertStudent(struct Student *root, int roll, char name[]){
    if (root == NULL){ 
        return createStudent(roll, name);
    }
    if (roll < root->roll){
        root->left = insertStudent(root->left, roll, name);
    }
    else if (roll > root->roll){
        root->right = insertStudent(root->right, roll, name);
    }
    return root;
}
struct Student* searchStudent(struct Student *root, int roll){
    if (!root || root->roll == roll) return root;
    if (roll < root->roll) return searchStudent(root->left, roll);
    return searchStudent(root->right, roll);
}
void inorder(struct Student *root){
    if (!root) return;
    inorder(root->left);
    printf("Roll: %d Name: %s\n", root->roll, root->name);
    inorder(root->right);
}
int main() {
    struct Student *root = NULL;
    int choice;
    while (1){
        printf("\nSTUDENT SYSTEM\n");
        printf("1. Add Student\n");
        printf("2. Add Subject to Student\n");
        printf("3. Search Student\n");
        printf("4. Display All Students\n");
        printf("5. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        if (choice == 1){
            int roll;
            char name[20];
            printf("Roll: "); 
            scanf("%d", &roll);
            printf("Name: "); 
            scanf("%s", name);
            root = insertStudent(root, roll, name);
        }
        else if (choice == 2){
            int roll, marks;
            char sub[20];
            printf("Roll: "); 
            scanf("%d", &roll);
            struct Student *s = searchStudent(root, roll);
            if (!s){
                printf("Student not found!\n");
                continue;
            }
            printf("Subject: "); scanf("%s", sub);
            printf("Marks: "); scanf("%d", &marks);
            s->subjects = addSubject(s->subjects, sub, marks);
        }
        else if(choice ==3){
            int roll;
            printf("Roll: "); scanf("%d", &roll);
            struct Student *s = searchStudent(root, roll);
            if (!s){
                printf("Not found!\n");
            } 
            else{
                printf("Name: %s\n", s->name);
                struct Subject *p = s->subjects;
                while (p){
                    printf("  %s : %d\n", p->name, p->marks);
                    p = p->next;
                }
            }
        }
        else if (choice == 4) {
            inorder(root);
        }
        else if (choice == 5) {
            exit(0);
        }
    }
}
