// Set <Project5.cpp>
// ECE 312 Project 5 submission by
// <Your Name Here>
// <Your EID>
// Slip days used: <0>
// Fall 2023

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Set.h"

/*
 * Several of the required functions have been written already
 * You may use these functions as-is or you may modify them in any way.
 * Please NOTE, you are responsible for ensuring that the functions work correctly in
 * your project solution. Just because the function works correctly in my solution does
 * NOT mean that the function will work correctly in yours.
 */

/*
 * Design NOTES:
 *
 * The design provided in this starter kit assumes
 * (1) empty sets will be represented with length == 0 and elements == nullptr (i.e., address 0)
 * (2) amortized doubling is not used, and capacity is ignored/unused. Functions should assume that
 * the amount of storage available in the elements[] array is equal to length
 */



/* done for you already */
void destroySet(Set* self) {
    free(self->elements);
}

/* done for you already */
void createEmptySet(Set* self) {
    self->len = 0;
    self->elements = nullptr;
}

/* done for you already */
void createSingletonSet(Set* self, int x) {
    self->elements = (int*) malloc(sizeof(int));
    self->elements[0] = x;
    self->len = 1;
}

/* done for you already */
void createCopySet(Set* self, const Set* other) {
    self->elements = (int*) malloc(other->len * sizeof(int));
    for (int k = 0; k < other->len; k += 1) {
        self->elements[k] = other->elements[k];
    }
    self->len = other->len;
}

/* done for you already */
void assignSet(Set* self, const Set* other) {
    if (self == other) { return; }

    destroySet(self);
    createCopySet(self, other);
}

/* return true if x is an element of self */
bool isMemberSet(const Set* self, int x) {
    int low = 0;
    int high = self->len - 1;
    int mid;

    while (low <= high){
        mid = low + (high-low)/2;
        if (self->elements[mid] == x){
            return 1;
        } else if (self->elements[mid] < x){
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return 0;
}

/*
 * add x as a new member to this set.
 * If x is already a member, then self should not be changed
 * Be sure to restore the design invariant property that elemnts[] remains sorted
 * (yes, you can assume it is sorted when the function is called, that's what an invariant is all about)
 */
void insertSet(Set* self, int x) {
    if (isEmptySet(self)){
        self->len = 1;
        self->elements = (int*)realloc(self->elements, sizeof(int));
        self->elements[0] = x;
        return;
    }
    if (isMemberSet(self, x)){ return; }
    self->len++;
    self->elements = (int*)realloc(self->elements, self->len * sizeof(int));
    if (self->elements[0] > x){
        for (int j = self->len - 1; j > 0; j--){
            self->elements[j] = self->elements[j-1];
        }
        self->elements[0] = x;
        return;
    }
    for (int i = 1; i < self->len - 1; i++){
        if ((self->elements[i - 1] < x) && (self->elements[i] > x)){
            for (int j = self->len - 1; j > i; j--){
                self->elements[j] = self->elements[j-1];
            }
            self->elements[i] = x;
            return;
        }
    }
    self->elements[self->len - 1] = x;
    return;
    
}


/*
 * don't forget: it is OK to try to remove an element
 * that is NOT in the set.
 * If 'x' is not in the set 'self', then
 * removeSet should do nothing (it's not an error)
 * Otherwise, ('x' IS in the set), remove x. Be sure to update self->length
 * It is not necessary (nor recommended) to call malloc -- if removing an element means the
 * array on the heap is "too big", that's almost certainly OK, and reallocating a smaller array
 * is almost definitely NOT worth the trouble
 */
void removeSet(Set* self, int x) {
    int low = 0;
    int high = self->len - 1;
    int mid;

    while (low <= high){
        mid = low + (high-low)/2;
        if (self->elements[mid] == x){
            self->len--;
            for (int i = mid; i < self->len; i++){
                self->elements[i] = self->elements[i+1];
            }
            self->elements[self->len] = 0;
            return;
        } else if (self->elements[mid] < x){
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return;

}

/* done for you already */
void displaySet(const Set* self) {
    int k;

    printf("{");

    if (self->len == 0) {
        printf("}");
    }
    else {
        for (k = 0; k < self->len; k += 1) {
            if (k < self->len - 1) {
                printf("%d,", self->elements[k]);
            } else {
                printf("%d}", self->elements[k]);
            }
        }
    }
}

/* return true if self and other have exactly the same elements */
bool isEqualToSet(const Set* self, const Set* other) {
    if (self->len != other->len){return 0;}
    for(int i = 0; i < self->len; i++){
        if (self->elements[i] != other->elements[i]){
            return false;
        }
    }
    return true;
}

/* return true if every element of self is also an element of other */
bool isSubsetOf(const Set* self, const Set* other) {
    if (isEmptySet(self)){
        return true;
    } else if (isEmptySet(other)){
        return false;
    }
    int currEl = 0;
    for (int i = 0; i < other->len; i++){
        if (other->elements[i] == self->elements[currEl]){
            currEl++;
            if (currEl == self->len){
                return true;
            }
        } else if (self->elements[currEl] < other->elements[i]){
            return false;
        }
        
    }
    return 0;
}

/* done for you */
bool isEmptySet(const Set* self) {
    return self->len == 0;
}

/* remove all elements from self that are not also elements of other */
void intersectFromSet(Set* self, const Set* other) {
    int newlen = 0;
    int* newelem = (int*)malloc(newlen);
    int otherInd = 0;
    int selfInd = 0;
    if (isEmptySet(self) || isEmptySet(other)){
        free(self->elements);
        self->elements = newelem;
        self->len = newlen;
        return;
    }
    while (selfInd < self->len){
        if (self->elements[selfInd] == other->elements[otherInd]){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen-1] = self->elements[selfInd];
            selfInd++;
            otherInd++;
        } else if (self->elements[selfInd] < other->elements[otherInd]){
            selfInd++;
        } else if (self->elements[selfInd] > other->elements[otherInd]){
            otherInd++;
        }
        if (otherInd >= other->len){ 
            break; 
        }
    }
    free(self->elements);
    self->elements = newelem;
    self->len = newlen;
}

/* remove all elements from self that are also elements of other */
void subtractFromSet(Set* self, const Set* other) {
    if (isEmptySet(other)){
        return;
    }
    int newlen = 0;
    int* newelem = (int*)malloc(newlen);
    int otherInd = 0;
    int selfInd = 0;
    while(selfInd < self->len){
        if(!(otherInd < other->len)){
            while(selfInd < self->len){
                newlen++;
                newelem = (int*)realloc(newelem, newlen * sizeof(int));
                newelem[newlen-1] = self->elements[selfInd];
                selfInd++;
            }
            break;
        }
        if (self->elements[selfInd] < other->elements[otherInd]){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen-1] = self->elements[selfInd];
            selfInd++;
            if(!(selfInd < self->len)){
                break;
            }
        } 
        while (self->elements[selfInd] > other->elements[otherInd]){
            otherInd++;
            if (otherInd >= other->len){ 
                while(selfInd < self->len){
                    newlen++;
                    newelem = (int*)realloc(newelem, newlen * sizeof(int));
                    newelem[newlen-1] = self->elements[selfInd];
                    selfInd++;
                }
                break; 
            }
        }
        if(!(otherInd < other->len)){
            while(selfInd < self->len){
                newlen++;
                newelem = (int*)realloc(newelem, newlen * sizeof(int));
                newelem[newlen-1] = self->elements[selfInd];
                selfInd++;
            }
            break;
        }
        if (self->elements[selfInd] == other->elements[otherInd]){
            selfInd++;
            otherInd++;
        }
    }
    free(self->elements);
    self->elements = newelem;
    self->len = newlen;
}

/* add all elements of other to self (obviously, without creating duplicate elements) */
void unionInSet(Set* self, const Set* other) {
    if (isEmptySet(other)){ 
        return;
    } else if (isEmptySet(self)){
        free(self->elements);
        createCopySet(self, other);
        return;
    }
    int newlen = 0;
    int* newelem = (int*)malloc(newlen);
    int otherInd = 0;
    int selfInd = 0;
    while ((selfInd < self->len) && (otherInd < other->len)){
        if (self->elements[selfInd] == other->elements[otherInd]){
            selfInd++;
        } else if (self->elements[selfInd] < other->elements[otherInd]){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen-1] = self->elements[selfInd];
            selfInd++;
        } else if (self->elements[selfInd] > other->elements[otherInd]){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen-1] = other->elements[otherInd];
            otherInd++;
        }
        if (selfInd >= self->len){ 
            break; 
        } else if (otherInd >= other->len){ 
            break; 
        }
    }
    if (selfInd >= self->len){ 
        while(otherInd < other->len){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen - 1] = other->elements[otherInd];
            otherInd++;
        }
    } else if (otherInd >= other->len){ 
        while(selfInd < self->len){
            newlen++;
            newelem = (int*)realloc(newelem, newlen * sizeof(int));
            newelem[newlen-1] = self->elements[selfInd];
            selfInd++;
        } 
    }
    free(self->elements);
    self->elements = newelem;
    self->len = newlen;
}
