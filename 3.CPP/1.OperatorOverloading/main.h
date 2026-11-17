

class Integer{

    int *ptr;

    public:

        Integer();
        Integer(int value);
        Integer(const Integer &p);
        int get_value();
        void set_value(int value);
        ~Integer();
        Integer operator+(const Integer &a) const;
        // Integer operator ++(const int *num);
        // Integer operator ++(const int *num);
        Integer operator -(const Integer &a) const;
        Integer operator *(const Integer &a) const;
        Integer operator /(const Integer &a) const;
        // Integer operator =(const int *num);
        
};
