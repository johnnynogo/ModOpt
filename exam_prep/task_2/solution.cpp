SC_MODULE(Counter) {
private:
  sc_uint<18> counter;
public:
  sc_in<bool> clock, up, down, reset;
  sc_out<sc_uint<16> > count_o;

  SC_CTOR(Counter) {
    SC_THREAD(counter_thread);
    sensitive << clock.pos();
  }

  void counter_thread() {
    counter = 0;
    while (true) {
      wait();                                   // one iteration = one clock edge
      if (!reset.read())                  counter = 0;
      else if (up.read() && !down.read()) counter++;
      else if (down.read() && !up.read()) counter--;
      count_o.write(counter.range(17, 2));
    }
  }
};