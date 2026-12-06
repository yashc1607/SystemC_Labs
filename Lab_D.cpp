#include <systemc>
using namespace sc_core; 

SC_MODULE(Adder)
{
    sc_in<int> a,b;
    sc_out<int> sum;

    SC_CTOR(Adder)
    {
        SC_METHOD(compute_sum);
        sensitive<<a<<b;
    }

    void compute_sum()
    {
        sum.write(a.read()+b.read());
    }
};

SC_MODULE(Scalar)
{
    sc_in<int> in;
    sc_out<int> result;
    int factor;

    SC_HAS_PROCESS(Scalar);

    Scalar(sc_module_name nm, int f = 1): sc_module(nm), factor(f)
    {
        SC_METHOD(compute);
        sensitive<<in;
    }

    void compute()
    {
        result.write(in.read() * factor);
    }
};

SC_MODULE(Top)
{
    sc_signal<int> sum_in, scalar_out;
    sc_signal<int> a,b;
    
    Adder adr;
    Scalar s;
    
    int factor = 10;
    
    SC_CTOR(Top): adr("adr"), s("s", factor)
    {
        adr.a(a), adr.b(b), adr.sum(sum_in);
        s.in(sum_in); s.result(scalar_out);

        SC_THREAD(drive);
        // dont_initialize();
    }

    void log()
    {
        std::cout << "[" << sc_time_stamp() << "] "
                      << "a = " << a.read()
                      << " b = " << b.read()
                      << " factor = " << factor
                      << " -> sum = " << sum_in.read()
                      << " scalar = " << scalar_out.read() << std::endl;
    }

    void drive()
    {
        while(true)
        {
            a.write(3);
            b.write(4);
            wait(2, SC_NS);
            log();

            a.write(10);
            b.write(5);
            wait(2, SC_NS);
            log();
        }
    }
};

int sc_main(int argc, char* argv[])
{
    Top t("t");

    sc_start(11,SC_NS);
    return 0;
}