#include "Package.h"
#include <iostream>
using namespace std;

class MinHeapScheduler {
    private:
    Package* heapArr;
    int capacity;
    int sizeCount;

    bool comesBefore(const Package& a, const Package& b) {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.pkgID < b.pkgID;
    }

    int parent(int i){
        return (i - 1) / 2;
    }

    int leftChild(int i){
        return 2 * i + 1;
    }

    int rightChild(int i){
        return 2 * i + 2;
    }


   void shiftUp(int i){
       while(i>0){
         int p = parent(i);
         if(comesBefore(heapArr[i], heapArr[p])){
           Package temp = heapArr[i];
           heapArr[i] = heapArr[p];
           heapArr[p] = temp;
           i = p;
         }else{
           break;
         } 
   }
}

 void shiftDown(int i){
    while(true){
        int l = leftChild(i);
        int r = rightChild(i);
        int smallest = i;

        if(l<sizeCount && comesBefore(heapArr[l], heapArr[smallest])){
            smallest = l;
        }
        if(r<sizeCount && comesBefore(heapArr[r], heapArr[smallest])){
            smallest = r;
        }
        if(smallest != i){
            Package temp = heapArr[i];
            heapArr[i] = heapArr[smallest];
            heapArr[smallest] = temp;
            i = smallest;
        }else{
            break;
        }
    }

  }

  void growHeap(){
      int newCapacity = (capacity > 0) ? capacity * 2 : 1000;
      Package* newArr = new Package[newCapacity];
      for(int i=0; i<sizeCount; i++){
          newArr[i] = heapArr[i];
      }
      delete[] heapArr;
      heapArr = newArr;
      capacity = newCapacity;
  }

 public:
   MinHeapScheduler(int initialCapacity = 1000){
       capacity = (initialCapacity > 0) ? initialCapacity : 1000;
       heapArr = new Package[capacity];
       sizeCount = 0;
   }

   ~MinHeapScheduler(){
       delete[] heapArr;
   }


  void insertPackage(Package p){
      if(sizeCount == capacity){
          growHeap();
      }
      heapArr[sizeCount] = p;
      shiftUp(sizeCount);
      sizeCount++;
  }

Package* findByID(int id){
    for(int i = 0; i<sizeCount; i++){
        if(heapArr[i].pkgID == id){
            return &heapArr[i];
        }
    }
    return nullptr;
}

bool updatePriority(int id, int newPriority){
    for(int i = 0; i<sizeCount; i++){
        if(heapArr[i].pkgID == id){
            heapArr[i].priority = newPriority;
            shiftUp(i);
            shiftDown(i);
            return true;
        }
    }
    return false;
}

bool popNextBuild(Package& pkg){
    if(sizeCount == 0){
        return false;
    }
    
    pkg = heapArr[0];
    pkg.built = true;
   
    sizeCount--;
    if(sizeCount>0){
        heapArr[0] = heapArr[sizeCount];
        shiftDown(0);
    }

    return true;
}

  void clear(){
    sizeCount = 0;
  }

  int size() const{
      return sizeCount;
  }

  bool isEmpty() const{
      return sizeCount == 0;
  }
};