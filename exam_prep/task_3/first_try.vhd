SC_MODULE(User), public light_if {
	SC_CTOR(User) {
		SC_THREAD(user_thread);
	}
	
	void user_thread() {
		set(GREEN);
		wait(10, SC_NS);
		set(RED);
	}
};

sc_main(argc *r, virt t) {
	Printer_inst("Printer");
	User_inst("User");
	
	sc_start();
}