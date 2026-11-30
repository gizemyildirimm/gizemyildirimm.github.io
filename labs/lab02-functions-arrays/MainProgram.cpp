#include "functions.hpp"
#include <stdexcept>

// Implement each function. Keep unfinished stubs so the project still compiles.
// Do not add main(); Catch2 supplies it.
int sumArray(const int arr[], int n) {
    int sum = 0 ;
    for ( int i = 0 ; i < n ; i++ ) {
        sum+=arr[i];
    }
    return sum ;
}
int findMax(const int arr[], int n) {
    int MaxValue = arr[0];
    for ( int i = 1 ; i < n ; i++ ) {
        if(arr[i] > MaxValue ) {
            MaxValue = arr[i];
        }
    }
    return MaxValue;
    
}
void reverseArray(int arr[], int n) {
    int left = 0;
    int right = n-1;
    while ( left < right ) {
        int temp = arr [left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
        
    }
   
    
}
bool isSorted(const int arr[], int n) {
    for ( int i = 1; i <  n ; i++) {
        if (arr[i] < arr [ i - 1 ] ) {
            return false;
        }
    }
    return true;
   
}
int countGreaterThanAverage(const int arr[], int n) {
    int total = 0 ;
    for ( int i = 0 ; i < n ; i++) {
        if ( arr[i] * n > sumArray(arr,n)) {
            total++;
        }
    }
    return total;

    
    
}
