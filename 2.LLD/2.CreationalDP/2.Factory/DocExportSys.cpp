
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <sstream>


// Build a document export system that generates reports in multiple formats: PDF, HTML and CSV, etc, new formats could be added in future.

using namespace std;

class Document{

    public:
    virtual string getHeader() = 0;
    virtual string formatRow(const vector<string>&data) = 0;
    virtual string getFooter() = 0;
    virtual string getFileExtension() = 0;
    virtual ~Document() = default;

};

class HTMLDoc: public Document{

    public:
    string getHeader() override{
        return "<html><body><table>";
    }

    string formatRow(const vector<string> &data) override{
        string result = "<tr>";
        for (const auto &cell : data){
            result += "<td>"+cell + "</td>";
        }
        result +="</tr>";
        return result;
    }

    string getFooter() override{
        return "</html></body></table>";
    }
    string getFileExtension() override{
        return ".html";
    }
};
class PDFDoc: public Document{

    public:
    string getHeader() override{
        return "-----PDF Document Start Here-----";
    }
    string formatRow(const vector<string> &data) override{

        string result = "| ";
        for (size_t i = 0; i<data.size();i++){
            result += data[i];
            if (i < data.size() - 1) result += " | ";
        }
        result += " |";
        return result;
    }
    
    string getFooter() override{
        return "-----PDF Document Ends Here-----";
    }
    string getFileExtension() override{
        return ".pdf";
    }
};
class CSVDoc: public Document{

    public:
    string getHeader() override{
        return "";
    }
    string formatRow(const vector<string> &data) override{
        string result ;
        for (size_t i =0; i< data.size(); i++){
            result += data[i];
            if (i<data.size()-1 ) result += ",";
        }
        return result;
    }
    
    string getFooter() override{
        return "";
    }
    string getFileExtension() override{
        return ".csv";
    }
};

class ExportCreator{

    public:
    virtual unique_ptr<Document> createDocument() = 0;
    void exportData(const vector<vector<string>> &data){
        unique_ptr<Document> doc = createDocument();
        cout<< "Exporting to " << doc->getFileExtension() << " format" << endl;
        string header = doc->getHeader();
        if (!header.empty()) cout<< header << endl;

        for (const auto & row: data){
            cout<<doc->formatRow(row) << endl;
        }

        string footer= doc->getFooter();
        if (!footer.empty()) cout<< footer << endl;

        cout<<"Export Complete." << endl;
        
    }
    virtual ~ExportCreator( ) = default;

};

class HTMLExportCreator:public ExportCreator{

    public:
    unique_ptr<Document> createDocument() override{

        return make_unique<HTMLDoc>();
    }
};
class PDFExportCreator:public ExportCreator{

    public:
    unique_ptr<Document> createDocument() override{

        return make_unique<PDFDoc>();
    }
};
class CSVExportCreator:public ExportCreator{

    public:
    unique_ptr<Document> createDocument() override{

        return make_unique<CSVDoc>();
    }
};

int main(){

    vector<vector<string>> reportData = {
        {"Name", "Department", "Salary"},
        {"Alice", "Engineering", "120000"},
        {"Bob", "Marketing", "95000"},
        {"Charlie", "Design", "105000"}
    };

    PDFExportCreator pdfExporter;
    pdfExporter.exportData(reportData);
    cout<< endl;
    HTMLExportCreator htmlExporter;
    htmlExporter.exportData(reportData);
    cout<< endl;
    CSVExportCreator csvExporter;
    csvExporter.exportData(reportData);

    return 0;
}