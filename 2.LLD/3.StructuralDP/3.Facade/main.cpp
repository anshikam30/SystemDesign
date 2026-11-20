

// Provides single simplified interface to a complex subsystem. 

// Instead of client forcing to coordinate with a complex subsystem which has many moving parts, it deals with the facade interface.
// Exposes a clean , less complex and easy to use entry point to client.


// Problem: Deployment Automation Tool:

/*
Deployement involves  a series of tasks:
1. Pull Latest Code from a Git Repository
2. Build the project using a tool like Maven or Gradle.
3. Run the automated unit tests (unit, integration, maybe end-to-end)
4. Deploy the build artifacts to production environment.

ALl these are handled by a separate module or class.
*/


#include <iostream>
#include <chrono>
#include <string>
#include <thread>
using namespace std;

// 1. version control system
class VCS {

    void simultaneousDelay(){
        this_thread::sleep_for(chrono::milliseconds(1000));
    }

    public:     
        void pullLatestCode(string branch){
            cout << "VCS: Pulling Lates code from branch '" << branch << "'..." << endl;
            simultaneousDelay();
            cout<< "VCS: Pull Complete." << endl;
        }

};


//2. Build System: compiles codebase, creates an artifact (like .jar) and returns its location.

class BuildSystem{

    void simultaneousDelay(int ms){
        this_thread::sleep_for(chrono::milliseconds(ms));
    }

    public:
        bool compileProject(){
            cout<< "Building System: Compiling Project..."  <<endl;
            simultaneousDelay(1999);
            cout<< "Build Successful." << endl;
            return true;
        }

        string getArtifactPath(){
            string path = "output/myapp-1.jar";
            cout << "BuildSystem: Artifact located at " << path << endl;
            return path;

        }
};

// 3. Testing framework

class TestingFramework{

    void simulateDelay(int ms) {
       this_thread::sleep_for(chrono::milliseconds(ms));
   }
    public: 


    bool runUnitTests(){
        cout<< "Tetsing: Running Unit Tests..." << endl;
        simulateDelay(1000);
        cout<<"Testing: Unit Tests passed." <<endl;
        return true;
    }

    bool runIntegrationTests(){

        cout<< "Testing: Running Integration Tests..." << endl;
        simulateDelay(1000);
        cout<<"Testing: Integration tests Passed." << endl;
        return true;

    }
};

// 4.Deploy the artifact.

class Deployment{
    void simulateDelay(int ms) {
       this_thread::sleep_for(chrono::milliseconds(ms));
   }
    public:
        void transferArtifact(string artifactPath, string server){
            cout << "Deployment: Transferring " << artifactPath << " to " << server << "..." << endl;
            simulateDelay(1000);
            cout << "Deployment: Transfer complete." << endl;
        }

        void activateNewVersion(string server) {
            cout << "Deployment: Activating new version on " << server << "..." << endl;
            simulateDelay(500);
            cout << "Deployment: Now live on " << server << "!" << endl;
        }

};

// Client will be tightly coupled to evry subsystem without facade as shown below:

class DeploymentClient{

    public:
        static int main(){
            string branch = "main";
            string prodServer = "prod.server.example.com";

            VCS vcs;
            BuildSystem build;
            TestingFramework test ;
            Deployment deploy; 

            cout<< "[Client] Starting deployment for branch " << branch << "\n";

            vcs.pullLatestCode(branch);
            string artifact;
            if(build.compileProject())
            artifact = build.getArtifactPath();
            else {
                cout<< "[Client] Build failed. Deployment aborted." << endl;
                return 0;
            }

            if(!test.runUnitTests()) {
                cout<<"[Client] Unit Tests Failed. Deployment Aborted! \n";
                return 0;
            }
            if(!test.runIntegrationTests())  
            {
                cout<<"[Client] Unit Tests Failed. Deployment Aborted! \n";
                return 0;
            }

            deploy.transferArtifact(artifact, prodServer);
            deploy.activateNewVersion(prodServer);

            cout<<"[Client] Deployment Sucessful! \n";

            return 0;
        }

};

// Instead use the below Facade and client will interact just with facade.

class DeploymentFacade{

            VCS vcs;
            BuildSystem build;
            TestingFramework test ;
            Deployment deploy; 
    public:

        bool deployApp(string branch , string server ){

            cout << "\nFACADE: --- Initiating FULL DEPLOYMENT for branch: " << branch << " to " << server << " ---" << endl;
            bool success = true;
            vcs.pullLatestCode(branch);
            string artifact;
            if(build.compileProject())
            artifact = build.getArtifactPath();
            else {
                cout<< "[FACADE] Build failed. Deployment aborted." << endl;
                return 0;
            }

            if(!test.runUnitTests()) {
                cout<<"[FACADE] Unit Tests Failed. Deployment Aborted! \n";
                return 0;
            }
            if(!test.runIntegrationTests())  
            {
                cout<<"[FACADE] Unit Tests Failed. Deployment Aborted! \n";
                return 0;
            }

            deploy.transferArtifact(artifact, server);
            deploy.activateNewVersion(server);

            cout << "FACADE: APPLICATION DEPLOYED SUCCESSFULLY to " << server<< "!" << endl;
            return success;
        }
};


int main(){

    DeploymentFacade facade;
    facade.deployApp("main", "prod.server.example.com");

    cout<<"\n --- Deploying feature branch to staging ---"<<endl;
    facade.deployApp("feature/new-ui", "staging.server.example.com");
    return 0;
}