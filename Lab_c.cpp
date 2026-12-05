#include <systemc>
using namespace sc_core; 

SC_MODULE(Talker)
{
    void talk()
    {
        while(true)
        {
            std::cout<<"[" << sc_time_stamp() << "] " << name() <<"\n";
            wait(2, SC_NS);
        }
    }
    SC_CTOR(Talker)
    {
        SC_THREAD(talk);
    }
};

int sc_main(int argc, char* argv[])
{
    Talker t("talker");

    sc_start(10, SC_NS);
    return 0;
}