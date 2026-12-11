#include<iostream>


#include<string>


#include<algorithm>


#include<vector>


using namespace std;


/*


Provides a way to access elements of a collection sequentially without exposing its internal structure.


Useful when: 


        1. traversing a collection (tree, list , graph) in a consistent way.


        2. Need multiple ways of iterating (fwd, bwd, skippin elements, etc).


        3. Decouple traversal logic from collection structure (i.e linked list)


Example: Traversing a Playlist:


Users can create playlists, add songs, play them in various ways, 


*/



// naively, music player will iterate on a playlist as it is stored in storage component.


// (here one by one over a vector)


class PlaylistNaive{


    vector<string> songs;


    public:


        void addSong(const string &song){


            songs.push_back(song);


        }


        vector<string> getSongs() const{


            return songs;


        }


};


class MusicPlayer{


    public:


            void playAll(const PlaylistNaive &playlist){


                vector<string> songs = playlist.getSongs();


                for (const string&song : songs){


                    cout<< "Playing: " << song << endl;


                }


            }


};



// The problem with above approach is that iterating is tightly coupled with the underlying 


// storage structure, and supports limited traversal options.


// Use Iterator Pattern!



// Iterator interface: declares options required to traverse a collection. (hasNext() and next())


template<typename T>


class Iterator{


public:


    virtual ~Iterator() {}


    virtual bool hasNext() = 0;


    virtual T next() = 0;


};


// Iterable Collection Interface: Declares method for creating an iterator. Whichever class


// Implements this interface guarantees that it is iterable.


template<typename T> 


class IterableCollection{


    public:


        virtual ~IterableCollection(){}


        virtual Iterator<T>* createIterator() = 0;


};


// ConcreteCollection: Stores collection and returns iterator when asked.


class Playlist : public IterableCollection<string>{


    vector<string> songs;


    public:


    void addSong(const string &song){


        songs.push_back(song);


    }


    string getSongAt(int index) const{


        return songs[index];


    }


    int getSize() const{


        return songs.size();


    }


    Iterator<string>* createIterator() override;


};


// ConcreteIterator: Implements Iterator interface for a specific collection.


class PlaylistIterator : public Iterator<string>{


    Playlist* playlist;


    int index;


    public:


    PlaylistIterator(Playlist* p): playlist(p), index(0){}


    bool hasNext() override{


        return index< playlist->getSize();


    }


    string next() override{


        string song = playlist->getSongAt(index);


        index++;


        return song;


    }



};



// Extending the design to support reverse iteration and shuffle iteration:


class ReversePlayer : public Iterator<string>{


    Playlist* playlist;


    int index;


    public:


        ReversePlayer(Playlist* p) : playlist(p), index(p->getSize()-1){}


        bool hasNext() override{


            return index>=0;


        }


        string next() override{


            string song = playlist->getSongAt(index);


            index--;


            return song;


        }


};



Iterator<string>* Playlist::createIterator(){


    return new ReversePlayer(this);


}


int main(){


    Playlist playlist;


    playlist.addSong("Tum Hi Ho");


    playlist.addSong("Jab tak Hai Jaan");


    playlist.addSong("Shape Of You");


    Iterator<string>* iterator = playlist.createIterator();


    cout<< "Now Playing: " << endl;


    while (iterator->hasNext()){


        cout << iterator->next() <<endl;


    }


    delete iterator;


    return 0;


}

