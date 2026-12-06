
#include <string>
#include <iostream>
#include <map>
using namespace std;
// Lets you create complex objects step by step. Separates constructor logic from final representation.

// Without this pattern, we hav to define multiple overloaded constructors or large number of setters.

// This pattern introduces a dedicated builder that owns creation logic. Clients configure builder step by step and then build the final object. 


/*
Building a system that needs to configure and create HTTP requests.

HTTP req contains necessary and optional fields like: URL (req) , HTTP METHOD (req), HEADERS (opt), QUERY PARAMS (opt), REQUESTBODY (opt), TIMEOUT (opt)

these number of field seems manageable but as the number of fields grow, the complexity of object creation increases. 

*/

// Naive Approach: Telescoping constructors.

class HTTPRequestTelescoping{

    string url;
    string method;
    map<string, string> header;
    map<string, string> query_params;
    string body;
    int timeout;
    public:
        HTTPRequestTelescoping(const string &url)
            :HTTPRequestTelescoping(url, "GET"){}
        HTTPRequestTelescoping(const string &url, const string &method)
            :HTTPRequestTelescoping(url, method ,{}){}
        HTTPRequestTelescoping(const string &url, const string &method, const map<string,string> &header)
            :HTTPRequestTelescoping(url, method ,header ,{}){}
        HTTPRequestTelescoping(const string &url, const string &method,const map<string,string> &header,const map<string,string> &query_params)
            :HTTPRequestTelescoping(url, method ,header, query_params, ""){}
        HTTPRequestTelescoping(const string &url, const string &method,const map<string,string> &header,const map<string,string> &query_params, const string &body)
            :HTTPRequestTelescoping(url, method ,header, query_params, body, 30000){}
        HTTPRequestTelescoping(const string &url,const string &method,const map<string,string> &header,const map<string,string> &query_params, const string &body, int timeout ):
            url(url), method(method), header(header), query_params(query_params), body(body), timeout(timeout){}
};

// int main(){
//    HttpRequestTelescoping req1("https://api.example.com/data");

//     HttpRequestTelescoping req2(
//         "https://api.example.com/submit",
//         "POST",
//         {},
//         {},
//         "{\"key\":\"value\"}"
//     );

//     HttpRequestTelescoping req3(
//         "https://api.example.com/config",
//         "PUT",
//         {{"X-API-Key", "secret"}},
//         {},
//         "config_data",
//         5000
//     );

//     return 0;


// }

// The above approach works functionally correct. It is more error prone when the object becomes more complex. Becomes hard to read and write.

// So, use builder pattern. Separates complex object creation logic from its representation, allows same constructor to create different representations.


// Instead of passing everythign to a constructor at once, you set each field through individual method calls. And while creating object, you just call the method you need.


/*
Process:

1. client creates a builder, passing any required params to its constructor.
2. client calls setter methods on the builder for each optional field it needs. Each methpd returns the builder itself, enabling chainign.
3. client calls build() method, builder passes itslef to the product's private constructor, which copies configured state to immutable fields.
4. client recieves a fully constructed immutable product. 
*/

class HTTPRequest{

    string url;
    string method;
    map<string, string> headers;
    map<string, string> queryParams;
    string body;
    int timeout;

    // Private constructor

    HTTPRequest(const string &url,const string &method, const map<string,string> &headers,const map<string,string> &query_params, const string &body, int timeout ):
            url(url), method(method), headers(headers), queryParams(queryParams), body(body), timeout(timeout){}

    public:

    string get_url() const{
        return url;
    }
    string get_method() const{
        return method;
    }

    void print() const{
        cout<<"HTTPRequest{url='}" <<url << "', method='" << method << "',headers=" << headers.size() << ", queryParams=" << queryParams.size()
             << ", body='" << body << "', timeout=" << timeout << "}" << endl;
    }

    class Builder{

        string url;
        string method = "GET";
        map<string, string> headers;
        map<string, string> queryParams;
        string body;
        int timeout = 30000;

        public:
            explicit Builder(const string &url): url(url){}

            Builder& setMethod(const string &m){
                method = m;
                return *this;
            }

            Builder& addHeader(const string&key, const string &value){
                headers[key] = value;
                return *this;
            }
            Builder& addQueryParams(const string&key, const string &value){
                queryParams[key] = value;
                return *this;
            }

            Builder& setBody(const string &b){
                body= b;
                return *this;
            }
            Builder& setTimeout(int t){
                timeout =  t;
                return *this;
            }

            HTTPRequest build() const{

                return HTTPRequest(url,method,headers,queryParams,body, timeout);
            }

    };

};


int main(){

    HTTPRequest  get = HTTPRequest::Builder("https://api.example.com/data").build();
    HTTPRequest  post = HTTPRequest::Builder("https://api.example.com/data")
                        .setMethod("POST")
                        .setBody("{\"name\":\"Alice\",\"email\":\"alice@example.com\"}")
                        .setTimeout(40000)
                        .build();
    HTTPRequest put = HTTPRequest::Builder("https://api.example.com/config")
        .setMethod("PUT")
        .addHeader("Authorization", "Bearer token123")
        .addHeader("Content-Type", "application/json")
        .addQueryParams("env", "production")
        .addQueryParams("version", "2")
        .setBody("{\"feature_flag\":true}")
        .setTimeout(10000)
        .build();
        
    get.print();
    post.print();
    put.print();

    return 0;
}



