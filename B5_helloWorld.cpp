#include <systemc>
using namespace sc_core; 

SC_MODULE(Hello)
{
    void print_hello()
    {
        while(true)
        {
            std::cout<<"Hello ";
            std::cout<<"time:"<<sc_time_stamp()<<std::endl;
            wait(2,SC_NS);
        }
    }

    void print_world()
    {
        while(true)
        {
            std::cout<<"World ";
            std::cout<<"time:"<<sc_time_stamp()<<std::endl;
            wait(2,SC_NS);
        }
    }

    SC_CTOR(Hello)
    {
        SC_THREAD(print_hello);
        SC_THREAD(print_world);
    }
};

int sc_main(int argc, char* argv[])
{
    Hello h1("h1");

    sc_start(20,SC_NS);
    return 0;
}