SC_MODULE(Printer), public light_if {
	void set() {
		std::cout << "Current simulation time: " << SC_TIME() 
							<< " || Module name: " << name() 
							<< " || Color: " << c << std::endl;
	}
};

// How another module would hold a port to that service

(...)
	Printer.set(Green);
(...)