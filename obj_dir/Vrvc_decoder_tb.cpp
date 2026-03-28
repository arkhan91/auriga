// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vrvc_decoder_tb__pch.h"
#include "verilated_fst_c.h"

//============================================================
// Constructors

Vrvc_decoder_tb::Vrvc_decoder_tb(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vrvc_decoder_tb__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vrvc_decoder_tb::Vrvc_decoder_tb(const char* _vcname__)
    : Vrvc_decoder_tb(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vrvc_decoder_tb::~Vrvc_decoder_tb() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vrvc_decoder_tb___024root___eval_debug_assertions(Vrvc_decoder_tb___024root* vlSelf);
#endif  // VL_DEBUG
void Vrvc_decoder_tb___024root___eval_static(Vrvc_decoder_tb___024root* vlSelf);
void Vrvc_decoder_tb___024root___eval_initial(Vrvc_decoder_tb___024root* vlSelf);
void Vrvc_decoder_tb___024root___eval_settle(Vrvc_decoder_tb___024root* vlSelf);
void Vrvc_decoder_tb___024root___eval(Vrvc_decoder_tb___024root* vlSelf);

void Vrvc_decoder_tb::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vrvc_decoder_tb::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vrvc_decoder_tb___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vrvc_decoder_tb___024root___eval_static(&(vlSymsp->TOP));
        Vrvc_decoder_tb___024root___eval_initial(&(vlSymsp->TOP));
        Vrvc_decoder_tb___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vrvc_decoder_tb___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vrvc_decoder_tb::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vrvc_decoder_tb::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vrvc_decoder_tb::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vrvc_decoder_tb___024root___eval_final(Vrvc_decoder_tb___024root* vlSelf);

VL_ATTR_COLD void Vrvc_decoder_tb::final() {
    Vrvc_decoder_tb___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vrvc_decoder_tb::hierName() const { return vlSymsp->name(); }
const char* Vrvc_decoder_tb::modelName() const { return "Vrvc_decoder_tb"; }
unsigned Vrvc_decoder_tb::threads() const { return 1; }
void Vrvc_decoder_tb::prepareClone() const { contextp()->prepareClone(); }
void Vrvc_decoder_tb::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vrvc_decoder_tb::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false, false, false}};
};

//============================================================
// Trace configuration

void Vrvc_decoder_tb___024root__trace_decl_types(VerilatedFst* tracep);

void Vrvc_decoder_tb___024root__trace_init_top(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedFst* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vrvc_decoder_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vrvc_decoder_tb___024root*>(voidSelf);
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(std::string{vlSymsp->name()}, VerilatedTracePrefixType::SCOPE_MODULE);
    Vrvc_decoder_tb___024root__trace_decl_types(tracep);
    Vrvc_decoder_tb___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_register(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD void Vrvc_decoder_tb::trace(VerilatedFstC* tfp, int levels, int options) {
    if (tfp->isOpen()) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vrvc_decoder_tb::trace()' shall not be called after 'VerilatedFstC::open()'.");
    }
    if (false && levels && options) {}  // Prevent unused
    tfp->spTrace()->addModel(this);
    tfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP));
    Vrvc_decoder_tb___024root__trace_register(&(vlSymsp->TOP), tfp->spTrace());
}
