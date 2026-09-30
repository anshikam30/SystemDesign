// Provides a way to write type safe and reusable code by allowing classes, interfaces 
// and methods to operate on types defined during runtime.

import java.util.*;


// Generic Class
class ExampleGenerics<T> {
     private List<T> list = new ArrayList<>();

   
     public void add (T val){
        list.add(val);
     }
     public void removeLast(){
        if(list.isEmpty()){
            System.out.println("List is Empty");
        }
        list.remove(list.size()-1);
     }

     public void print(){
        for(T val: list){
            System.out.println(val);
        }
     }
}
public class Main {

    // Generic Method
    public static<T> void printArray(T[] arr){
        for (T val: arr){
            System.out.print(val+" ");
        } 
    } 
    public static void main(String[] args){

        // List<Integer> list = new ArrayList<>();
        // List<String> lst = new ArrayList<>(); /*Type Safe */

        ExampleGenerics<String> obj = new ExampleGenerics<String>();
        obj.add("Anshika");
        obj.print();
        obj.add("Ayush");
        obj.print();
        obj.removeLast();
        obj.print();


    }
}
