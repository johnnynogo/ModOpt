SC_MODULE(TIMER) : public sc_interface {
	private:
		sc_in<sc_uint<32>> address;
		sc_in<bool> countdown_start;
		sc_out<sc_uint<32>> counter;
		sc_out<bool> interrupt_request;
	
	SC_CTOR(TIMER) {
		SC_THREAD(TIMER_THREAD);
	};
	
	void write(sc_uint<32> data, sc_uint<32> address) {
		if (address == 0) {
			counter = data;
		}
		
		else if (address == 4 && data == 0) {
			countdown_start = true;  // know that it may should instead be a channel, but i dont remember how to do it, so i chose this way instead.
		} 
		
		else if (address == 4 && data !=0) {
			countdown_start = false;
			interrupt_request = false; // same here, shoudl maybe be channel or signal or something else.
		}
	}
	
	sc_uint<32> read(sc_uint<32> address) {
		if (address == 8) {
			// send signal to sc_thread that it should return current count
		}
	}
	
	bool TIMER_THREAD() {
		// wait for signal from write to start countdown
		
		while (1) {
			counter--;
			wait(SC_TIME(10, SC_NS));
			
			if (counter == 0) {
				interrupt_request = true;
				break;
			}
		}
	}
}