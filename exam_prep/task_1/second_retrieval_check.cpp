// Doing only case 4 and thread.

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
				// TODO:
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
		// TODO:
	}
}