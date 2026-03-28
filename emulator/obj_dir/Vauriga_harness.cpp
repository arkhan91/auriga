// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vauriga_harness__pch.h"
#include "verilated_fst_c.h"

//============================================================
// Constructors

Vauriga_harness::Vauriga_harness(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vauriga_harness__Syms(contextp(), _vcname__, this)}
    , clk_i{vlSymsp->TOP.clk_i}
    , arst_ni{vlSymsp->TOP.arst_ni}
    , inst_req_o{vlSymsp->TOP.inst_req_o}
    , inst_grnt_i{vlSymsp->TOP.inst_grnt_i}
    , inst_valid_i{vlSymsp->TOP.inst_valid_i}
    , data_mem_req_o{vlSymsp->TOP.data_mem_req_o}
    , data_mem_grnt_i{vlSymsp->TOP.data_mem_grnt_i}
    , data_mem_valid_o{vlSymsp->TOP.data_mem_valid_o}
    , data_mem_ren_o{vlSymsp->TOP.data_mem_ren_o}
    , data_mem_wen_o{vlSymsp->TOP.data_mem_wen_o}
    , inst_addr_o{vlSymsp->TOP.inst_addr_o}
    , inst_data_i{vlSymsp->TOP.inst_data_i}
    , data_mem_addr_o{vlSymsp->TOP.data_mem_addr_o}
    , data_mem_rdata_i{vlSymsp->TOP.data_mem_rdata_i}
    , data_mem_wdata_o{vlSymsp->TOP.data_mem_wdata_o}
    , __PVT____024unit{vlSymsp->TOP.__PVT____024unit}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vauriga_harness::Vauriga_harness(const char* _vcname__)
    : Vauriga_harness(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vauriga_harness::~Vauriga_harness() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vauriga_harness___024root___eval_debug_assertions(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG
void Vauriga_harness___024root___eval_static(Vauriga_harness___024root* vlSelf);
void Vauriga_harness___024root___eval_initial(Vauriga_harness___024root* vlSelf);
void Vauriga_harness___024root___eval_settle(Vauriga_harness___024root* vlSelf);
void Vauriga_harness___024root___eval(Vauriga_harness___024root* vlSelf);

void Vauriga_harness::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vauriga_harness::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vauriga_harness___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vauriga_harness___024root___eval_static(&(vlSymsp->TOP));
        Vauriga_harness___024root___eval_initial(&(vlSymsp->TOP));
        Vauriga_harness___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vauriga_harness___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vauriga_harness::eventsPending() { return false; }

uint64_t Vauriga_harness::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vauriga_harness::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vauriga_harness___024root___eval_final(Vauriga_harness___024root* vlSelf);

VL_ATTR_COLD void Vauriga_harness::final() {
    Vauriga_harness___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vauriga_harness::hierName() const { return vlSymsp->name(); }
const char* Vauriga_harness::modelName() const { return "Vauriga_harness"; }
unsigned Vauriga_harness::threads() const { return 1; }
void Vauriga_harness::prepareClone() const { contextp()->prepareClone(); }
void Vauriga_harness::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vauriga_harness::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false, false, false}};
};

//============================================================
// Trace configuration

void Vauriga_harness___024root__trace_decl_types(VerilatedFst* tracep);

void Vauriga_harness___024root__trace_init_top(Vauriga_harness___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedFst* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vauriga_harness___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vauriga_harness___024root*>(voidSelf);
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(std::string{vlSymsp->name()}, VerilatedTracePrefixType::SCOPE_MODULE);
    Vauriga_harness___024root__trace_decl_types(tracep);
    Vauriga_harness___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_register(Vauriga_harness___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD void Vauriga_harness::trace(VerilatedFstC* tfp, int levels, int options) {
    if (tfp->isOpen()) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vauriga_harness::trace()' shall not be called after 'VerilatedFstC::open()'.");
    }
    if (false && levels && options) {}  // Prevent unused
    tfp->spTrace()->addModel(this);
    tfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP));
    Vauriga_harness___024root__trace_register(&(vlSymsp->TOP), tfp->spTrace());
}
