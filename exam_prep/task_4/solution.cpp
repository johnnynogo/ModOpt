SC_MODULE(User) {
  sc_port<light_if> light;            // client: holds a port, does NOT inherit light_if

  SC_CTOR(User) {
    SC_THREAD(user_thread);
  }

  void user_thread() {
    light->set(GREEN);                // goes to whatever is bound to the port
    wait(10, SC_SEC);
    light->set(RED);
  }
};

int sc_main(int argc, char* argv[]) {
  Printer p("Printer");
  User    u("User");
  u.light(p);                         // bind: User's port -> Printer channel
  sc_start();
  return 0;
}