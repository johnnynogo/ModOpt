SC_MODULE(timer), public bus_intfc {
	sc_port<sc_uint<32> > counter;
	sc_event start_countdown;
	sc_out<bool> irq;
	bool running;
	
	SC_CTOR(timer) { SC_THREAD(timer_thread); } // thread because we use wait().
	
	virtual void write(sc_uint<32> data, sc_uint<32> address) {
		switch(address) {
			case 0:
				coutner = data;
				break;
				
			case 4:
				if (address[4] == 1) {
					running = true;
					start_countdown.notify(SC_ZERO_TIME);
				}
				else {
					running = false;
					irq = false;
				}
				break;
				
			default:
				sc_error_message(name(), "error.");
				break;
			
		};
	};
	
	virtual sc_uint<32> read(sc_uint<32> address) {
		switch(address) {
			case 8:
				return counter;
				break;
		}
	};
	
	void timer_thread() {
		wait(start_countdown);
		
		while (1) {
			while (counter > 0) {
				counter--;
				wait(10, SC_NS);
			}
			
			if (running == true) {
				irq = true;
				running false;
				break;
			}
		}
	}
};