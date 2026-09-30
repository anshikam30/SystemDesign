
class SelfMadeException extends Exception{

    SelfMadeException(String message){
        super(message);
        System.out.println("I was created");
    }
}
public class Main {

    public static void readFile() throws SelfMadeException{
        throw new SelfMadeException("No lines of COde");
    }
    public static void main (String[] args) throws Exception{

        try{
            readFile();
        }
        catch(Exception e){
            System.out.println(e.getMessage());
        }
        int x = 0;
        try{
            x  = 2/0;
        }
        catch (ArithmeticException e){
            System.out.println(e.getMessage());
        }
        catch (IndexOutOfBoundsException e){
            System.out.println(e.getMessage());
        }
        catch (Exception e){
            System.out.println(e.getMessage());
        }
        finally{
            System.out.println("I am executed at last");
        }

    }
}
