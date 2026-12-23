#include <stddef.h>
// a simple doubly linked list implementation 
// assuming that both the tail and head are saved
struct doubleNode {
    struct doubleNode *next;
    struct doubleNode *last;
    int data;
};

struct doubleLinkedList{
    struct doubleNode *head;
    struct doubleNode *tail;
};

int double_remove_node(struct doubleNode **head, struct doubleNode **tail, struct doubleNode *target){
    // no target, give up.
    if (target == NULL){
        return 1;
    }

    if (target->last != NULL){
        // target could be tail or normal node
        target->last->next = target->next;
    } else {
        // target is head
        *head = target->next;
    }

    if (target->next != NULL){
        // target could be head or normal node
        target->next->last = target->last;
    } else {
        // target is tail
        *tail = target->last;
    }

    target->last = NULL;
    target->next = NULL;
    return 0;
}

struct doubleNode * double_remove_index(struct doubleNode **head, struct doubleNode **tail, int index){

    if (*head == NULL){
        return 1;
    } else if (index == 0){
        *head = (*head)->next;
        (*head)->last = NULL;
    }
    struct doubleNode *curr = *head;
    int curr_index = 0;
    while (curr != NULL){
        if (curr_index == index){
            if (curr == NULL){
                return NULL;
            } else {
                curr->last->next = curr->next;
                curr->next->last = curr->last;
                return curr;
            }
        }
    }
    return NULL;

}

int double_insert_index(struct doubleNode **head, struct doubleNode **tail, struct doubleNode *target, int index){
    struct doubleNode *curr = *head;
    struct doubleNode *last = NULL;
    int curr_index = 0;

    if (index == 0){
        target->next = *head;
        target->last = NULL;
        target = *head;
        return 0;
    }
    
    while (curr != NULL){
        if (curr_index == index){
            if (curr == NULL){
                last->next = target;
                *tail = target;
                return 0;
            }else {
                target->next = curr;
                target->last = last;
                last->next = target;
                curr->last = target;
                return 0;
            }
        }
        last = curr;
        curr = curr->next;
    }
    return 1;
}

struct doubleNode *double_search_index(struct doubleNode **head, int index){
    struct doubleNode *curr = *head;
    int curr_index = 0;
    while (curr != NULL){
        if (curr_index == index){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

// This should be modified for whatever it's being adapted for. It returns an entry in the linkedList
struct doubleNode *double_search_value(struct doubleNode **head, int data){
    struct doubleNode *curr = *head;
    while (curr != NULL){
        if (curr->data == data){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

