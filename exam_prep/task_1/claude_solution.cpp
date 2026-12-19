SC_MODULE(TIMER), public bus_intfc {
    sc_out<bool> irq;
    sc_uint<32> count;
    bool running;
    sc_event start;

    SC_CTOR(TIMER) {
        SC_THREAD(countdown);
    }

    virtual void write(sc_uint<32> data, sc_uint<32> address) {
        switch (address) {
        case 0:
            count = data;
            break;
        case 4:
            if (data[0]) {
                running = true;
                start.notify(SC_ZERO_TIME);
            } else {
                running = false;
                irq = false;
            }
            break;
        default:
            SC_REPORT_ERROR(name(), "write address not correct");
            break;
        }
    }

    virtual sc_uint<32> read(sc_uint<32> address) {
        sc_uint<32> result = 0;
        switch (address) {
        case 8:
            result = count;
            break;
        default:
            SC_REPORT_ERROR(name(), "read address not correct");
            break;
        }
        return result;
    }

    void countdown() {
        running = false;
        while (1) {
            wait(start);                 // wait for start command
            while (running && count > 0) {
                wait(10, SC_NS);
                if (!running)            // stopped during the tick
                    break;
                count--;
            }
            if (running) {               // reached zero
                irq = true;
                running = false;
            }
        }
    }
};