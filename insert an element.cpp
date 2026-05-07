#include<iostream>
using namespace std;
void search(int arr[],int n,int key){
    bool found = false;
   for(int i=0;i<n;i++){
           if (arr[i]== key){
        cout<<"Element found at index"<<i<<endl;
        found = true;
        break;
           }
   }
    if(!found){
        cout<<"Element not found"<<endl;
    }
}
     int main(){
     int arr[6] = {10, 20, 30, 40, 50, 60};
     int n=6;
     int key=40;
     search(arr,n,key);
     return(0);
    };
