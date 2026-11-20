

// Structural Pattern that lets you treat individual objects and composition of objects uniformly.
// Allows you to build tree like structures (like file systems, hierarchies, organizational charts) where clients can work both 
// with single elements and group of elements using the same interface.

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem: Modeling a file Explorer. Build a File Explorer for Windows, system needs to represent files and folders.
Supports operations like :
1.getSize() : gives size of files and folders.
2. printStructure() : prints the name of item with indentation to show heirarchy.
3. delete(): deletes files or a folder and everythign inside it.
*/

// Naive Approach: File and Folder Class

class File{

    string name;
    int size;
    public:
        File(string name, int size):name(name), size(size){}
        int getSize(){
            return size;
        }
        void printStructure(string indent){
            cout<< indent << name << endl;
        }
        void delete(){
            cout << "Deleting File: " << name << endl;
        }
};

class Folder{
    string name;
    vector<bool> isFile;
    vector<void*> contents;

    public:
        Folder(string name): name(name){}
        void addFile(File * file){
            contents.push_back(file);
            isFile.push_back(true);
        } 

        void addFolder(Folder* folder){
            contents.push_back(folder);
            isFile.push_back(false);
        }
        int getSize(){
            int total = 0;
            for (int i = 0; i<contents.size(); i++){
                if (isFile[i]) total+=static_cast<File*>(contents[i])->getSize();
                else total+=static_cast<Folder*>(contents[i])->getSize();
            }
            return total;
        }

        void printStructure(string indent){
            cout << indent << name<< "/" << endl;
            for (int i = 0; i<contents.size(); i++){
                if (isFile[i]) total+=static_cast<File*>(contents[i])->printStructure(indent+"  ");
                else total+=static_cast<Folder*>(contents[i])->printStructure(indent + "  ");
            }
        }

        void deleteFolder(){
            for (int i = 0; i<contents.size(); i++){
                if (isFile[i]) total+=static_cast<File*>(contents[i])->delete();
                else total+=static_cast<Folder*>(contents[i])->deleteFolder();
            }
            cout << "Deleting folder: " << name << endl;
        }

};

/* Problem with above apporach: 
1. No shared interface.
2. Repetitive cod eof printStructure() and deleteFolder()
3. VIolates OCP
4. fragile Recursive logic

*/

//  Use Composite Pattern: allows you treat individual objects and composition of objects uniformly.

// Component Interface
class FileSystemItem{
    public:
        virtual int getSize() =0 ;
        virtual void printStructure(string indent)=0 ;
        virtual void deleteItem()=0 ;
        virtual ~FileSystemItem() = default; 
};

// Leaf Class
class File: public FileSystemItem{
    string name ;
    int size;
    public:
        File(string name, int size):name(name), size(size){}
        int getSize() override{
            return size;
        }
        void printStructure(string indent) override{
            cout << indent << "- " << name << " (" << size << " KB)" << endl;
        }
        void deleteItem() override{
            cout << "Deleting File: " << name << endl;
        }

};

// Composite Class

class Folder: public FileSystemItem{
    string name;
    vector<FileSystemItem*> children;
    public:
        Folder(string name):name(name){}
        void addItem(FileSystemItem* item){
            children.push_back(item);
        }

        void removeItem(FileSystemItem* item){
           children.erase(
            remove(children.begin(), children.end(), item),
            children.end()
        );
        }
        int getSize() override{
            int total = 0;
            for (FileSystemItem* item : children) {
                total += item->getSize();
            }
            return total;
        }
        void printStructure(string indent) override{
            cout << indent << "+ " << name << "/" << endl;
            for (FileSystemItem* item : children) {
                item->printStructure(indent + "  ");
            }
        }
        void deleteItem() override{
            for (FileSystemItem* item : children) {
              item->deleteItem();
            }
            cout << "Deleting folder: " << name << endl;
        }

};
int main(){

    FileSystemItem* file1 = new File("readme.txt" , 10);
    FileSystemItem* file2 = new File("photo.png" , 1000);
    FileSystemItem* file3 = new File("data.csv" , 300);

    Folder* document = new Folder("Documents");
    document->addItem(file1);
    document->addItem(file3);

    Folder* pictures = new Folder("Pictures");
    pictures->addItem(file2);

    Folder* home = new Folder("Home");
    home->addItem(document);
    home->addItem(pictures);


    cout<<"---FILE STRUCTURE----"<< endl;

    home->printStructure("");

    cout<<"TOTAL SIZE: "<< home->getSize() << "KB" << endl;;

    cout<<"------DELETING ALL-----"<< endl;
    home->deleteItem();

    delete file1;
    delete file2;
    delete file3;
    delete document;
    delete pictures;
    delete home;

    return 0;
}