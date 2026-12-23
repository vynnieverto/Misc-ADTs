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
    int size;
};

int double_remove_node(struct doubleLinkedList *list, struct doubleNode *target){
    // no target, give up.
    if (target == NULL){
        return 1;
    }

    if (target->last != NULL){
        // target could be tail or normal node
        target->last->next = target->next;
    } else {
        // target is head
        list->head = target->next;
    }

    if (target->next != NULL){
        // target could be head or normal node
        target->next->last = target->last;
    } else {
        // target is tail
        list->tail = target->last;
    }

    target->last = NULL;
    target->next = NULL;
    list->size -= 1;
    return 0;
}

struct doubleNode *double_remove_index(struct doubleLinkedList *list, int index){
    struct doubleNode *target = double_search_index(list, index);
    if (target == NULL){
        return NULL;
    }
    double_remove_node(list, target);
    return target;
}

int double_insert_index(struct doubleLinkedList *list, struct doubleNode *target, int index){
    struct doubleNode *curr = list->head;
    struct doubleNode *last = NULL;
    int curr_index = 0;
    if (index == 0){
        if (list->head == NULL){
            list->head = target;
            target->next = NULL;
            target->last = NULL;
            
        }
        else if (list->tail == list->head){
            curr->last = target;
            target->next = curr;
            target->last = NULL;
            list->head = target;
            list->tail = target->next;
        } else {
            curr->last = target;
            target->next = curr;
            target->last = NULL;
            list->head = target;
        }
    }

    while (curr != NULL){
        if (curr_index == index){
            last->next = target;
            target->next = curr;
            target->last = last;
            curr->last = target;
            return 0;
        }
        last = curr;
        curr = curr->next;
        curr_index += 1;
    }
    if (curr_index == index){
        last->next = target;
        target->next = NULL;
        target->last = last;
        list->tail = target;
    }
    return 1;
}

struct doubleNode *double_search_index(struct doubleLinkedList *list, int index){
    struct doubleNode *curr = list->head;
    int curr_index = 0;
    while (curr != NULL){
        if (curr_index == index){
            return curr;
        }
        curr = curr->next;
        curr_index += 1;
    }
    return NULL;
}

// This should be modified for whatever it's being adapted for. It returns an entry in the linkedList
struct doubleNode *double_search_value(struct doubleLinkedList *list, int data){
    struct doubleNode *curr = list->head;
    while (curr != NULL){
        if (curr->data == data){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

