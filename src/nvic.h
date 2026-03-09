#include <systemc.h>
#include <iostream>
using namespace std;
using namespace sc_core;

class Nvic: public sc_module
{
public:

    uint32_t interruptWidth;

    sc_in<bool> clkIn_;
    sc_in<bool> rstIn_;
    vector<sc_in<uint32_t>> irqIn_;
    sc_out<uint32_t> irqOut_;
    sc_in<bool> ackIn_;

    // methods
    SC_HAS_PROCESS(Nvic);

    Nvic(sc_module_name name, int width):
        sc_module(name),
        interruptWidth(width)
    {
        cout << "\nInterrupt controller initialized with width " << width << std::endl;

        SC_METHOD(Reset);
        // sensitive << rstIn_.posedge();

        SC_METHOD(Behavior);
        for (auto &x: irqIn_)
            sensitive << x;

    }

    void Reset(void);
    void Behavior(void);
};