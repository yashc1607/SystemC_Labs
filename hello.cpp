#include <systemc>          // the SystemC library 
using namespace sc_core;    // sc_module, sc_time, SC_THREAD ...   
SC_MODULE(Hello) {          // a module IS a C++ class     
	SC_CTOR(Hello) {        // the constructor         
		SC_THREAD(say_hello);   // register a process     
	}     
	void say_hello() {      // the process body         
		std::cout << "Hello, SystemC world!" << std::endl;         
		std::cout << "time is " << sc_time_stamp() << std::endl;     
	} 
};   

int sc_main(int argc, char* argv[]) {   // NOT main()     
	Hello h("h");           // ELABORATION: build the design     
	sc_start();             // SIMULATION: run the kernel     
	return 0;               // 0 = success 
} 
