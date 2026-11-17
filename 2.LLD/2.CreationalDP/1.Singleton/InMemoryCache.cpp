

/*
Application has multiple components like HTTPHandler, DBLayer, BGJobs, which caches expensive data like userprofiles, configs, etc.
Implement a shared cache for all the components such that any component's writes are immediately available to others, without duplicate maps, 
stale reads or wasted memory.

Components

HTTPHandler ---|
DBLayer -------|--> CacheManagerSingleton ------> InMemoryHashMap
BGJobs --------|

*/

#include<mutex>
#include<iostream>
#include<string>
#include<chrono>
#include<optional>
#include<unordered_map>

using namespace std;

class CacheManager{

    struct CacheEntry{

        string value;
        chrono::stead_clock::time_point expiry;
        bool has_ttl;
    };
    unordered_map<string, CacheEntry> cache_map;
    mutex lock;
    CacheManager(){}
    public:

    


};

