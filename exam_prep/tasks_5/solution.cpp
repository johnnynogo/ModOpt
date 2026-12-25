SC_MODULE(timer), public bus_intfc {
  sc_out<bool> irq;                         // the only real port

  SC_CTOR(timer) {
    count = 0; running = false;
    SC_THREAD(count_thread);                // thread: it must wait 10 ns per tick
  }

  virtual void write(sc_uint<32> data, sc_uint<32> address) {
    switch (address) {
      case 0: count = data; break;
      case 4:
        if (data[0] == 1) { running = true; start.notify(SC_ZERO_TIME); }
        else              { running = false; irq.write(false); }
        break;
      default: SC_REPORT_ERROR(name(), "write address not valid");
    }
  }

  virtual sc_uint<32> read(sc_uint<32> address) {
    if (address == 8) return count;
    SC_REPORT_ERROR(name(), "read address not valid");
    return 0;
  }

private:
  sc_uint<32> count;                        // internal state: plain members
  bool running;
  sc_event start;

  void count_thread() {
    while (true) {
      wait(start);                          // back to waiting after every run
      while (running && count > 0) {        // stop is noticed every tick
        wait(10, SC_NS);                    // first tick after 10 ns
        if (running) count--;               // don't decrement if stopped meanwhile
      }
      if (running && count == 0) {
        running = false;
        irq.write(true);
      }
    }
  }
};