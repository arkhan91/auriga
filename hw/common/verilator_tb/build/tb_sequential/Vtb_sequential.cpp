// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_sequential__pch.h"
#include "verilated_vcd_c.h"

//============================================================
// Constructors

Vtb_sequential::Vtb_sequential(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_sequential__Syms(contextp(), _vcname__, this)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
    contextp()->traceBaseModelCbAdd(
        [this](VerilatedTraceBaseC* tfp, int levels, int options) { traceBaseModel(tfp, levels, options); });
}

Vtb_sequential::Vtb_sequential(const char* _vcname__)
    : Vtb_sequential(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_sequential::~Vtb_sequential() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_sequential___024root___eval_debug_assertions(Vtb_sequential___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vtb_sequential___024root___eval_static(Vtb_sequential___024root* vlSelf);
void Vtb_sequential___024root___eval_initial(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD bool Vtb_sequential___024root___eval_stl(Vtb_sequential___024root* vlSelf, CData/*0:0*/ firstIteration);
void Vtb_sequential___024root___eval_sample(Vtb_sequential___024root* vlSelf);
bool Vtb_sequential___024root___eval_ico(Vtb_sequential___024root* vlSelf, CData/*0:0*/ firstIteration);
bool Vtb_sequential___024root___eval_act(Vtb_sequential___024root* vlSelf);
bool Vtb_sequential___024root___eval_inact(Vtb_sequential___024root* vlSelf);
bool Vtb_sequential___024root___eval_nba(Vtb_sequential___024root* vlSelf);
bool Vtb_sequential___024root___eval_obs(Vtb_sequential___024root* vlSelf);
bool Vtb_sequential___024root___eval_react(Vtb_sequential___024root* vlSelf);
void Vtb_sequential___024root___eval_postponed(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_final(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__stl(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__ico(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__act(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__nba(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__obs(Vtb_sequential___024root* vlSelf);
VL_ATTR_COLD void Vtb_sequential___024root___eval_dump_triggers__react(Vtb_sequential___024root* vlSelf);

void Vtb_sequential::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_sequential::eval_step\n"); );
    m_evalLoop.eval();
}

void Vtb_sequential::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_sequential___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vtb_sequential::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
    vlSymsp->TOP.__VdlySched.cleanupForevered();
}

void Vtb_sequential::evalStatic() {
    Vtb_sequential___024root___eval_static(&(vlSymsp->TOP));
}

void Vtb_sequential::evalInitial() {
    Vtb_sequential___024root___eval_initial(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalStl(bool firstIteration) {
    return Vtb_sequential___024root___eval_stl(&(vlSymsp->TOP), firstIteration);
}

void Vtb_sequential::evalSample() {
    Vtb_sequential___024root___eval_sample(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalIco(bool firstIteration) {
    return Vtb_sequential___024root___eval_ico(&(vlSymsp->TOP), firstIteration);
}

bool Vtb_sequential::evalAct() {
    return Vtb_sequential___024root___eval_act(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalInact() {
    return Vtb_sequential___024root___eval_inact(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalNba() {
    return Vtb_sequential___024root___eval_nba(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalObs() {
    return Vtb_sequential___024root___eval_obs(&(vlSymsp->TOP));
}

bool Vtb_sequential::evalReact() {
    return Vtb_sequential___024root___eval_react(&(vlSymsp->TOP));
}

void Vtb_sequential::evalPostponed() {
    Vtb_sequential___024root___eval_postponed(&(vlSymsp->TOP));
}

void Vtb_sequential::evalFinal() {
    Vtb_sequential___024root___eval_final(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersStl() {
    Vtb_sequential___024root___eval_dump_triggers__stl(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersIco() {
    Vtb_sequential___024root___eval_dump_triggers__ico(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersAct() {
    Vtb_sequential___024root___eval_dump_triggers__act(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersNba() {
    Vtb_sequential___024root___eval_dump_triggers__nba(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersObs() {
    Vtb_sequential___024root___eval_dump_triggers__obs(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vtb_sequential::dumpTriggersReact() {
    Vtb_sequential___024root___eval_dump_triggers__react(&(vlSymsp->TOP));
}

void Vtb_sequential::eval_end_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+eval_end_step Vtb_sequential::eval_end_step\n"); );
#ifdef VM_TRACE
    // Tracing
    if (VL_UNLIKELY(vlSymsp->__Vm_dumping)) vlSymsp->_traceDump();
#endif  // VM_TRACE
}

//============================================================
// Events and timing
bool Vtb_sequential::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vtb_sequential::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_sequential::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vtb_sequential::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_sequential::hierName() const { return vlSymsp->name(); }
const char* Vtb_sequential::modelName() const { return "Vtb_sequential"; }
unsigned Vtb_sequential::threads() const { return 1; }
void Vtb_sequential::prepareClone() const { contextp()->prepareClone(); }
void Vtb_sequential::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vtb_sequential::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false}};
};

//============================================================
// Trace configuration

void Vtb_sequential___024root__trace_decl_types(VerilatedVcd* tracep);

void Vtb_sequential___024root__trace_init_top(Vtb_sequential___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedVcd* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vtb_sequential___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_sequential___024root*>(voidSelf);
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(vlSymsp->name(), VerilatedTracePrefixType::SCOPE_MODULE);
    Vtb_sequential___024root__trace_decl_types(tracep);
    Vtb_sequential___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_sequential___024root__trace_register(Vtb_sequential___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD void Vtb_sequential::traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options) {
    (void)levels; (void)options;
    VerilatedVcdC* const stfp = dynamic_cast<VerilatedVcdC*>(tfp);
    if (VL_UNLIKELY(!stfp)) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vtb_sequential::trace()' called on non-VerilatedVcdC object;"
            " use --trace-fst with VerilatedFst object, and --trace-vcd with VerilatedVcd object");
    }
    stfp->spTrace()->addModel(this);
    stfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP), name(), false, 12);
    Vtb_sequential___024root__trace_register(&(vlSymsp->TOP), stfp->spTrace());
}
