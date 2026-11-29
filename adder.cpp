#include <systemc>          // the SystemC library 
using namespace sc_core;    // sc_module, sc_time, SC_THREAD ...   

SC_MODULE(HalfAdder)
{
    sc_in<bool> a,b;
    sc_out<bool> sum, carry;

    void compute()
    {
        sum.write(a.read() ^ b.read());
        carry.write(a.read() & b.read());
    }

    SC_CTOR(HalfAdder)
    {
        SC_METHOD(compute);
        sensitive<<a<<b;
    }
};

SC_MODULE(FullAdder)
{
    sc_in<bool> a,b,cin;
    sc_out<bool> sum, cout;

    HalfAdder h1;
    HalfAdder h2;

    sc_signal<bool> s1,c1,c2;

    void compute_or()
    {
        cout.write(c1.read() | c2.read());
    }

    SC_CTOR(FullAdder): h1{"h1"}, h2{"h2"}
    {
        h1.a(a); h1.b(b); h1.sum(s1); h1.carry(c1);
        h2.a(s1); h2.b(cin); h2.sum(sum); h2.carry(c2);
        SC_METHOD(compute_or);
        sensitive<<c1<<c2;
    }
};

int sc_main(int argc, char* argv[]) {
    
    sc_signal<bool> a, b, cin;
    sc_signal<bool> sum, cout;
    
    a.write(true);
    b.write(true);
    cin.write(true);

	FullAdder adr("adr");

    adr.a(a); adr.b(b); adr.cin(cin);
    adr.sum(sum); adr.cout(cout);

	sc_start();             // SIMULATION: run the kernel     
    std::cout<<"sum: "<<sum.read()<<" carry:"<<cout.read()<<std::endl;
	return 0;               // 0 = success 
} 