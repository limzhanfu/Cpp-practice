#include <iostream>

template <typename T>
class CustomVector{
    
    private:
        T *ptrData = nullptr;
        size_t capacity = 0;
        size_t size = 0;

        void resize(){
            if(capacity < size){
                if(capacity == 0) capacity = 1;
                capacity *= 2;
                T *ptrNewData = new T[capacity];
                
                if(ptrData != nullptr){
                    for(int i = 0; i < size; i++){
                        ptrNewData[i] = std::move(ptrData[i]);
                    }

                    delete[] ptrData;
                }

                ptrData = ptrNewData;
            }
        }
    
    public:
        ~CustomVector(){
            delete[] ptrData;
        }
        void PushBack(T arg){
            size += 1;
            resize();
            ptrData[size - 1] = arg; 
        }

        size_t GetSize(){
            return size;
        }
        size_t GetCapacity(){
            return capacity;
        }

        T operator[](int index) const{
            if(index < 0 || index > size){
                throw std::out_of_range("Index out of range");
            }
            return ptrData[index];
        }
};


int main(int argc, char const *argv[])
{
   CustomVector<int> vector;

   for(int i = 0; i < 17; i++){
        vector.PushBack(i);
    }

    for(int i = 0; i < vector.GetSize(); i++){
        std::cout << "#" << i << " " << vector[i] << "\n"; 
    }

    std::cout << "capcacity: " << vector.GetCapacity() << " " << "size: " << vector.GetSize();
}

