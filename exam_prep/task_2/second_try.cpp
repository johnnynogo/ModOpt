SC_MODULE(Counter) {
private:
	sc_uint<18> counter;
public:
	sc_in<bool> clock, up, down, reset;
	sc_out<sc_uint<16> > count_o;
	
	SC_CTOR(Counter) {
		SC_THREAD(counter_thread) {};
		sensitivity << clock.pos_edge();
	}
	
	sc_uint<16> counter_thread() {
		wait(clock.pos();
	
		while (true) {
			if (!reset) { counter=0; } // reset has highest priority, assume negative edged reset like in 'Digital Electronics'
			else if (up && !down) { counter++; }
			else if (down && !up) { counter--; }
			count_o = counter.range(2, 17);
		}
		
		return count_o;
	}
};

