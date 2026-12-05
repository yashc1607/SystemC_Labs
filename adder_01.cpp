#include <systemc>
using namespace sc_core;

SC_MODULE(HalfAdder)
{
    sc_in<bool> a, b;
    sc_out<bool> sum, carry;
    bool verbose;

    void compute_half_adder()
    {
        sum.write(a.read() ^ b.read());
        carry.write(a.read() & b.read());
        
    }

    SC_HAS_PROCESS(HalfAdder);

    HalfAdder(sc_module_name nm, bool vbs = false) : sc_module(nm), verbose(vbs)
    {
        SC_METHOD(compute_half_adder);
        sensitive<<a<<b;
    }
};

SC_MODULE(FullAdder)
{
    sc_in<bool> a, b, cin;
    sc_out<bool> sum, cout;
    sc_signal<bool> s1, c1, c2;

    bool verbose;

    HalfAdder h1, h2;

    SC_HAS_PROCESS(FullAdder);

    FullAdder(sc_module_name nm, bool vbs = false) : 
        sc_module(nm), verbose(vbs), h1("h1", vbs), h2("h2", vbs)
        {
            //half adder-1
            h1.a(a); h1.b(b); h1.sum(s1); h1.carry(c1);

            //half adder-2
            h2.a(s1); h2.b(cin); h2.sum(sum); h2.carry(c2);

            SC_METHOD(compute_carry);
            sensitive<<c1<<c2; //static sensitivity
        }

    void compute_carry()
    {
        cout.write(c1.read() | c2.read());
    }
};

SC_MODULE(Driver)
{
    sc_out<bool> a,b, cin;
    sc_in<bool> sum, cout;

    bool verbose = false;

    void log()
    {
        if (verbose)
        {
            std::cout << "[" << sc_time_stamp() << "] "
                      << "a=" << a.read()
                      << " b=" << b.read()
                      << " cin=" << cin.read()
                      << " -> sum=" << sum.read()
                      << " cout=" << cout.read() << std::endl;
        }
    }

    void run()
    {
        a.write(false); b.write(true); cin.write(true);
        wait(SC_ZERO_TIME);
        wait(10, SC_NS);
        
        a.write(false); b.write(true); cin.write(false);
        wait(10, SC_NS);

        a.write(true); b.write(true); cin.write(true);
        wait(10, SC_NS);

        sc_stop();
    }

    SC_CTOR(Driver)
    {
        SC_THREAD(run);
        SC_METHOD(log);
        sensitive<<a<<b<<sum<<cout;
        dont_initialize();
    }
};

int sc_main(int argc, char* argv[])
{
    sc_signal<bool> a, b, cin;
    sc_signal<bool> sum, cout;

    Driver d1("d1");
    d1.a(a); d1.b(b); d1.cin(cin); 
    d1.sum(sum); d1.cout(cout);

    FullAdder adr("adr", true);
    adr.a(a); adr.b(b); adr.cin(cin); 
    adr.sum(sum); adr.cout(cout);

    d1.verbose = adr.verbose;

    sc_start();
    std::cout << "Final -> sum: " << sum.read() << " carry: " << cout.read() << std::endl;
    return 1;
}