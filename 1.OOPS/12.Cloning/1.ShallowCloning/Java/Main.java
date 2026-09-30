import java.util.*;

class Passport {
    String passportNumber;

    Passport (String passportNumber){
        this.passportNumber = passportNumber;
    }

}

class Student implements Cloneable{

    String name;
    Passport passport;
    Student (String name, Passport passport){
        this.name = name;
        this.passport = passport;
    }
    @Override 
    protected Object clone() throws CloneNotSupportedException{
        return super.clone();
    }
}


public class Main {
    
    public static void main(String[] args) throws CloneNotSupportedException{

        Passport passport = new Passport("1233567");
        Student student = new Student("Anshika", passport);
        Student cloned_Student =(Student) student.clone();
        
        System.out.println(student.name);
        System.out.println(student.passport.passportNumber);
        System.out.println(cloned_Student.name);
        System.out.println(cloned_Student.passport.passportNumber);

        cloned_Student.name = "Ayush";
        cloned_Student.passport.passportNumber= "543223";
        System.out.println(student.name);
        System.out.println(student.passport.passportNumber);
        System.out.println(cloned_Student.name);
        System.out.println(cloned_Student.passport.passportNumber);


    }
}
