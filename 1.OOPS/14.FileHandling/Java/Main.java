
import java.io.*;
public class Main {

    
    public static void main (String[] args) throws IOException{

        // File file = new File("D:/System Design/1.OOPS/14.FileHandling/test.txt");
        // System.out.println(file.exists());
        // file.createNewFile();
        // System.out.println(file.exists());
        BufferedWriter bw = null;
        try{
            bw = new BufferedWriter(new FileWriter( "D:/System Design/1.OOPS/14.FileHandling/test.txt"));
            bw.write("Hey!");
            bw.close();
        }
        catch (Exception e){
            System.err.println((e.getMessage()));
        }
        }

        

}
