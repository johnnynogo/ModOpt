SC_MODULE(TIMER) : public bus_intfc {
	private:
		bool running; // i suppose this is the flag for synch between write and thread.
		sc_uint<32> count;
		sc_out<bool> interrupt_request;
		sc_event start_countdown;
	
	public:
	
	SC_CTOR(TIMER) {
		SC_THREAD(TIMER_THREAD);
	};
	
	void write(sc_uint<32> data, sc_uint<32> address) {
		if (address == 0) {
			counter = data;
		}
		
		else if (address == 4 && data == 0) { // dont know how to write bit 0 part, would do if 'data==xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx1' = bit 0 set.
			running = true;  // know that it may should instead be a channel, but i dont remember how to do it, so i chose this way instead.
		} 
		
		else if (address == 4 && data !=0) {
			running = false; // i suppose this flag is valid
			interrupt_request = false; // same here, shoudl maybe be channel or signal or something else.
		}
	}
	
	sc_uint<32> read(sc_uint<32> address) {
		if (address == 8) {
			return count;
		}
	}
	
	void TIMER_THREAD() {
		while (true) {
			wait(rising_edge(running)); // i dont know how to do the start countdown part wrt. event and the bool running, 
																// i suppose they have to talk to each other, but i cannot see how.
																
			while (true) {
				wait(10, SC_NS);
				counter--;
			
				if (counter == 0) {
					interrupt_request = true;
					break;
				}
			}	
		}
	}
}
