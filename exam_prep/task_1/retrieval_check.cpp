SC_MODULE(COUNTER), public sc_interface, public busintfc {
private:
	sc_out<bool> irq;
	sc_uint<32> counter;
	bool running;
	sc_event counter_start;
	
public:
	SC_CTOR(COUNTER) {
		SC_THREAD(counter_thread) : irq("irq"), counter("counter"), running("running"), counter_start("counter_start");
	};
	
	virtual void write(sc_uint<32> data, sc_uint<32> address) {
		switch(address)
			case 0:
				counter = data;
				break;
				
			case 4:
				if (data[0] == '1') { 
					notify(counter_start); // dont remember how event worked
					running = true;
					break;
				}
				else if (data[0] = '0') {
					stop(counter_start); // dont remember how event worked
					running = false;
					irq = false;
					break;
				}
				else {
					break;
				}
				
			default:
				SC_ERROR("Error occured"); // dont remember the error part
				break;
	}
	
	virtual sc_uint<32> read(sc_uint<32> address) {
		sc_uint<32> current_count;
	
		switch(address)
			case 8:
				current_count = counter;
				break;
				
			default:
				SC_ERROR("Error occured"); // dont remember the error part
		
		return current_count;
	}
	
	void counter_thread() {
		wait(counter_start);
		
		while(counter != 0 && running == true) {
			counter--;
			wait(10, SC_NS);
			
			if (counter == 0 && running == true) {
				irq = true;
				notify(counter_start);
				running = false;
			}
		}
	}
}