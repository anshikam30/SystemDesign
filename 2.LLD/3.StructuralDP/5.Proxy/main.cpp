
// Structural Design Pattern used when we do not want the client to directly call the object and we want client to have controlled access to class.
// Provides us a placeholder or surrogate for another object. ALso allows to delay creation or loading until is needed (lazy access).

#include<iostream>
#include<string>
#include<thread>
#include<chrono>
using namespace std;

/*
PROBLEM: EagerLoading in ImageGalleryApplication. Users scroll through a lost of thumbnails and when they click on one, teh full high resolution image
is displayed.The brute force approach would be to create all images upfront.
*/

class Image{
    public:
    virtual void display()=0;
    virtual string getFileName() = 0;
    virtual ~Image() = default;
};

class HighResolutionImage: public Image{

    string fileName ;
    char* imageData;
    void loadImageFromDisk(){
        cout<< "Loading Image " << fileName << " from Disk (Expensive Operation)..." << endl;
        this_thread::sleep_for(chrono::microseconds(200000));
        imageData =  new char[10*1024*1024];
        cout<< "Image " << fileName << "loaded successfully." << endl;
    }
    public:
        HighResolutionImage(string fileName) : fileName(fileName), imageData(nullptr) {
        loadImageFromDisk(); /* Loading when the object is created. */
    }

    ~HighResolutionImage() {
        delete[] imageData;
    }

    void display() override {
        cout << "Displaying image: " << fileName << endl;
    }

    string getFileName() override {
        return fileName;
    }
};


// int main(){

//     cout << "Application Started. Initializing images for gallery..." << endl;

//     Image* image1 = new HighResolutionImage("photo1.jpg");
//     Image* image2 = new HighResolutionImage("photo2.png");
//     Image* image3 = new HighResolutionImage("photo3.gif");

//     cout << "\nGallery initialized. User might view an image now." << endl;

//     cout << "User requests to display " << image1->getFileName() << endl;
//     image1->display();

//     cout << "\nUser requests to display " << image3->getFileName() << endl;
//     image3->display();

//     cout << "\nApplication finished." << endl;

//     delete image1;
//     delete image2;
//     delete image3;
//     return 0;

// }

// Every image gets loaded during construction even though user never displays some of the images. Leads to wastage of resources.

// No Control over access. Can't log when an image is displayed, can't cache previously loaded images, a=can't add permission checks before laoding a sesitive image.

// VIolates SRP. CLass is managin image creation and when the data is loaded.

// We want to add control access and extra behaviour like logging caching without changing the HighResolutionIamge class, defer expensive laoding.

// Use Proxy Pattern.


class ImageProxy : public Image{
    
    string fileName;
    HighResolutionImage* realImage;
    public:

    ImageProxy(string fileName): fileName(fileName), realImage(nullptr){
        cout<< "Image Proxy created for " << fileName << ". Real Image is not yet loaded. " << endl;
    }
    ~ImageProxy(){
        delete realImage;
    }
    void display() override{

        if (realImage == nullptr){
            cout<< "ImageProxy: display() requested for " << fileName << ". Loading High Resolution Image." << endl;
            realImage = new HighResolutionImage(fileName);
        }
        else{
            cout << "ImageProxy: Using cached High resolution Image of "<< fileName << endl;
        }
        realImage->display();
    }

    string getFileName() override{

        return fileName;
    }

};

int main(){

    cout<< "Application started - Initializing Image Proxies for Gallery. " << endl;

    Image *img1 = new ImageProxy("photo1.png");
    Image *img2 = new ImageProxy("photo2.jpg");
    Image *img3 = new ImageProxy("photo3.gif");

    cout << "\nGallery Initialized, No image is yet loaded." ;
    cout<< "Image 1 filename : " << img1->getFileName() << endl;
    cout << "\nUser requested to view file " << img1->getFileName() << endl;
    img1->display();
    cout << "\nUser requested to view file " << img1->getFileName() << " again."<< endl;
    img1->display();
    cout << "\nUser requested to view file " << img3->getFileName() << endl;
    img3->display();

    cout<< "\n Application finished. Note that Image 2 is never loaded to memory." << endl;

    delete img1;
    delete img2;
    delete img3;

    return 0;


}

// Can also add Logging Proxy and Secure Proxy separately.