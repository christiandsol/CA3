#include "procsim.hpp"
#include <list>
#include <algorithm>

Sim::Sim(int r, int k0, int k1, int k2, int fetch) {
    rav = r; k0av = k0; k1av = k1; k2av = k2; f= fetch;
    fetch_l = 0; fetch_r = 0; rs_cap = 2*(k0 + k1 + k2);
}

int Sim::get_cycle_num() { return cycle_num; }
int Sim::get_instr_num() { return instr_num; }
int Sim::get_max_disp() { return max_disp; }
int Sim::get_sum_disp() { return sum_disp; }
int Sim::get_rav() { return rav; }
int Sim::get_k0av() { return k0av; }
int Sim::get_k1av() { return k1av; }
int Sim::get_k2av() { return k2av; }

void Sim::set_cycle_num(int value) { cycle_num = value; }
void Sim::set_instr_num(int value) { instr_num = value; }
void Sim::set_max_disp(int value) { max_disp = value; }
void Sim::set_sum_disp(int value) { sum_disp = value; }
void Sim::set_rav(int value) { rav = value; }
void Sim::set_k0av(int value) { k0av = value; }
void Sim::set_k1av(int value) { k1av = value; }
void Sim::set_k2av(int value) { k2av = value; }

// Increment functions
void Sim::inc_cycle_num() { ++cycle_num; }
void Sim::inc_instr_num() { ++instr_num; }
void Sim::inc_max_disp()  { ++max_disp; }
void Sim::inc_sum_disp()  { ++sum_disp; }
void Sim::inc_rav()       { ++rav; }
void Sim::inc_k0av()      { ++k0av; }
void Sim::inc_k1av()      { ++k1av; }
void Sim::inc_k2av()      { ++k2av; }

// Decrement functions
void Sim::dec_cycle_num() { --cycle_num; }
void Sim::dec_instr_num() { --instr_num; }
void Sim::dec_max_disp()  { --max_disp; }
void Sim::dec_sum_disp()  { --sum_disp; }
void Sim::dec_rav()       { --rav; }
void Sim::dec_k0av()      { --k0av; }
void Sim::dec_k1av()      { --k1av; }
void Sim::dec_k2av()      { --k2av; }




// <============= Instruction Processing==========>
//
// read_instruction
//
//  returns true if an instruction was read successfully
//

bool Sim::read_instruction(Instruction* inst)
{
    int ret;
    
    if (inst == NULL)
    {
        fprintf(stderr, "Fetch requires a valid pointer to populate\n");
        return false;
    }
    
    ret = fscanf(stdin, "%x %d %d %d %d\n", &inst->instruction_address,
                 &inst->FU, &inst->dest_reg, &inst->src_reg[0], &inst->src_reg[1]); 
    inst->completed = false; inst->in_use = false;
    if (ret != 5) {
        return false;
    }
    
    return true;
}



void Sim::read_instructions() {
    int i = 1;
    while (true) {
        Instruction tmp_instr;
        if (!read_instruction(&tmp_instr)) {
            break;
        }
        tmp_instr.instr_num = i;
        fetch_store.push_back(tmp_instr);
        i++;
    }
}



//========================== STAGE FUNCTIONS =======================
void Sim::fetch() {
    for (int i = 0; i < f; i++) {
        if (fetch_r < fetch_store.size()) {
            fetch_r++;
        }
    }
}


void Sim::dispatch() {
    while (fetch_l < fetch_r) {
        d_queue.push_front(fetch_store[fetch_l]);
        fetch_l++;
    }
}


void Sim::schedule() {
    int queue_size = d_queue.size();
    for (int i = 0; i < min(queue_size, rs_cap - static_cast<int>(rs.size())); i++) {
        Instruction popped = d_queue.back();
        d_queue.pop_back();
        rs.push_front(popped);
    }
}
/**
 * Subroutine for initializing the processor. You many add and initialize any
 * global or heap variables as needed.
 * XXX: You're responsible for completing this routine
 *
 * @r ROB size
 * @k0 Number of k0 FUs
 * @k1 Number of k1 FUs
 * @k2 Number of k2 FUs
 * @f Number of instructions to fetch
 */
void setup_proc(uint64_t r, uint64_t k0, uint64_t k1, uint64_t k2, uint64_t f) {

}

/**
 * Subroutine that simulates the processor.
 *   The processor should fetch instructions as appropriate, until all
 * instructions have executed
 * XXX: You're responsible for completing this routine
 *
 * @p_stats Pointer to the statistics structure
 */
void run_proc(proc_stats_t *p_stats, Sim *sim) {
    for (int i = 0; i < 100000; i++){
        sim->dispatch();
        sim->fetch();
        sim->schedule();
        printf("Fetch left and right: %d, %d\n", sim->fetch_l, sim->fetch_r);
    }
}

/**
 * Subroutine for cleaning up any outstanding instructions and calculating
 * overall statistics such as average IPC, average fire rate etc.
 * XXX: You're responsible for completing this routine
 *
 * @p_stats Pointer to the statistics structure
 */
void complete_proc(proc_stats_t *p_stats) {}
