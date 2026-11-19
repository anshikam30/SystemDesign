#include <iostream>
#include <string>
#include <memory>
#include <vector>

using namespace std;

class RecipientList{

    public:
        vector<string> to ;
        vector<string> cc;
        RecipientList(vector<string> to , vector<string>cc): to(move(to)), cc(move(cc)){}
        RecipientList deepCopy() const{
            return RecipientList(to, cc);
        }

        void addTo(const string &rec){
            to.push_back(rec);
        }
        void addCC(const string &rec){
            cc.push_back(rec);
        }
};
class EmailTemplate{
    string subject;
    string body;
    RecipientList recipients;
    public:

    EmailTemplate(string subject, string body, RecipientList recipients): subject(move(subject)), body(move(body)), recipients(move(recipients)){}
    EmailTemplate *clone() const{

        return new EmailTemplate(subject, body, recipients.deepCopy());
    }
    void setSubject(const string &sub){
        subject = sub;
    }
    RecipientList &getRecipients(){
        return recipients;
    }

    void print() const {

        cout << "Email:" << subject << " | Recipients: {to=[";
        for (size_t i = 0; i < recipients.to.size(); i++) {
            if (i > 0) cout << ", ";
            cout << recipients.to[i];
        }
        cout << "], cc=[";
        for (size_t i = 0; i < recipients.cc.size(); i++) {
            if (i > 0) cout << ", ";
            cout << recipients.cc[i];
        }
        cout << "]}" << endl;
    }

};



int main(){

    RecipientList baserecipients({"anshikamodi3001@gmail.com"}, {"anshikamodi042@gmail.com"});
    EmailTemplate baseTemplate("Company Newsletter", "Monthly update NewsLetter", baserecipients);

    auto marketingEmail = unique_ptr<EmailTemplate>(baseTemplate.clone());
    marketingEmail->setSubject("MArketing NewsLetter");
    marketingEmail->getRecipients().addTo("marketingteam@gmail.com");

    auto engineeringEmail = unique_ptr<EmailTemplate>(baseTemplate.clone());
    engineeringEmail->setSubject("Engineering NewsLetter");
    engineeringEmail->getRecipients().addTo("eng-team@gmail.com");
    
    marketingEmail->print();
    engineeringEmail->print();

    cout<<" Base Template " << endl;
    baseTemplate.print();
    return 0;
}