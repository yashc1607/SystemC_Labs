#define SC_INCLUDE_FX
#include <systemc>
#include <iostream>
using namespace sc_core; 
using namespace sc_dt;
#define LOG(x) std::cout<<x<<std::endl;

int sc_main(int argc, char* argv[])
{
    std::cout<<"************sc_uint<8>************\n";
    sc_uint<8> a = 20;
    LOG(a);
    a += 250;
    LOG(a);

    std::cout<<"\n************sc_int<8>************\n";
    sc_int<8> b = 8;
    LOG(b);
    b += 120;
    LOG(b);

    std::cout<<"************sc_logic************\n";
    sc_lv<4> states = "01XZ";
    LOG("X     Y    X|Y   X&Y");
    LOG("----------------------")
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            std::cout<<states[i]<<"     "<<states[j]<<"     "
                    <<(states[i] | states[j])<<"     "<<(states[i] & states[j])<<"\n";
        }
    }

    std::cout<<"************Range************\n";
    sc_uint<32> instr = 0x3251ABC4;
    sc_uint<7> x1 = instr.range(6,0);
    sc_uint<5> x2 = instr.range(11,7);
    sc_uint<5> x3 = instr.range(19,15);
    LOG(x1);
    LOG(x2);
    LOG(x3);
    instr.range(19,15) = 0x32;
    LOG(instr.range(19,15));

    std::cout<<"************Fixed************\n";
    sc_fixed<8,4> f1 = 3.777;
    LOG(f1);
    f1 = 0.1;
    LOG(f1);
    f1 = 1/3;
    LOG(f1);

    sc_fixed<16,4> f2 = 3.777;
    LOG(f2);
    f2 = 0.1;
    LOG(f2);
    f2 = 1/3;
    LOG(f2);

    std::cout<<"************Overflow************\n";
    sc_fixed<4,3,SC_TRN, SC_WRAP> wrap = 5;
    LOG(wrap);
    sc_fixed<4,3,SC_TRN, SC_SAT> sat = 5; 
    LOG(sat);

    return 0;
}