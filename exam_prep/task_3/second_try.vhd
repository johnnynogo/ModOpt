SC_MODULE(User) {
	SC_CTOR(User) {
		SC_THREAD(user_thread) { };
	}
	
	void user_thread() {
		set(GREEN);
		wait(10, SC_SEC);
		set(RED);
	}
};

sc_main(int t, argv char[]) {
	Printer printer("Printer");
	User user("user");
	
	user.light(printer);

	return 0;
}