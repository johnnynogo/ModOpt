SC_MODULE(User) {
	sc_port<light_if> light;
	
	SC_THREAD(User) {
		set(GREEN);
		wait(10, SC_SEC);
		set(RED);
	}
};

void sc_main(int argc, char* argv[]) {
	Printer printer_inst("Printer");
	User user_inst("User");
	
	user_inst.light(printer_inst);

	sc_start();

	return 0;
}